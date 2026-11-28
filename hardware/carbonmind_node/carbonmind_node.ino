/*
 * CarbonMind node firmware — reference implementation
 * ---------------------------------------------------
 * One ESP32, one MQ-135 gas sensor, one DHT11, one SSD1306 OLED, three status
 * LEDs and a buzzer. This is the firmware for the breadboard node that was
 * actually built; it is not a validated instrument driver.
 *
 * WHAT THIS DOES NOT DO
 *   - It does not measure PM2.5 or PM10.
 *   - It does not produce a calibrated concentration. `gasProxyIndex` is a
 *     monotone mapping of the ADC reading, and it is named a proxy on purpose.
 *   - It does not upload anything yet. The telemetry JSON is printed to serial so
 *     the Phase 2 ingestion contract can be developed against real output.
 *
 * HARDWARE
 *   MQ-135 AO -> GPIO 34 (ADC1, input only), VCC -> VIN (5 V)
 *   DHT11 DATA -> GPIO 4, VCC -> 3V3
 *   OLED SDA -> GPIO 21, SCL -> GPIO 22
 *   LED green GPIO 25, yellow GPIO 26, red GPIO 27 (220R each)
 *   Buzzer -> GPIO 33
 *   Verify these against your own board before powering it. See ../wiring.md.
 *
 * LIBRARIES (Arduino Library Manager)
 *   "DHT sensor library" (Adafruit), "Adafruit Unified Sensor",
 *   "Adafruit SSD1306", "Adafruit GFX Library"
 *
 * WiFi credentials live in secrets.h, which is git-ignored. Copy
 * secrets.example.h to secrets.h and fill it in. Never commit credentials.
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "secrets.h"

// ---- Configuration --------------------------------------------------------

#define NODE_ID        "CM-CHE-001"
#define FIRMWARE_VER   "0.1.0"

#define MQ135_PIN      34
#define DHT_PIN         4
#define DHT_TYPE       DHT11
#define LED_GREEN      25
#define LED_YELLOW     26
#define LED_RED        27
#define BUZZER_PIN     33

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1
#define OLED_ADDR    0x3C

// Band thresholds on the proxy index. Deliberately identical to the dashboard
// thresholds in src/store.ts so the node and the UI agree on what "fair" means.
#define BAND_GOOD      80
#define BAND_FAIR     130
#define BAND_MODERATE 200

// The heater needs burn-in; drop readings until it has had time.
#define WARMUP_MS     60000UL
#define SAMPLE_MS      5000UL
#define SAMPLES_PER_REPORT 30

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHT_PIN, DHT_TYPE);

unsigned long bootMs = 0;
unsigned long lastSampleMs = 0;
unsigned long sampleCount = 0;
int lastIndex = 0;
bool warmupComplete = false;

// ---- Mapping --------------------------------------------------------------
// Raw ADC (0-4095) to a 0-1000 proxy index. This is a linear readout of the
// sensor's analog output, NOT a concentration and NOT temperature-corrected.
// Replace it with a proper calibration curve once reference data exists.
int toProxyIndex(int raw) {
  int index = map(raw, 0, 4095, 0, 1000);
  return constrain(index, 0, 1000);
}

const char* bandName(int index) {
  if (index > BAND_MODERATE) return "POOR";
  if (index > BAND_FAIR)     return "MODERATE";
  if (index > BAND_GOOD)     return "FAIR";
  return "GOOD";
}

void setLeds(int index) {
  bool good     = index <= BAND_GOOD;
  bool fair     = index > BAND_GOOD && index <= BAND_FAIR;
  bool moderate = index > BAND_FAIR;

  digitalWrite(LED_GREEN,  good     ? HIGH : LOW);
  digitalWrite(LED_YELLOW, fair     ? HIGH : LOW);
  digitalWrite(LED_RED,    moderate ? HIGH : LOW);

  // Audible only when the reading leaves the fair band, and only after warm-up.
  if (moderate && warmupComplete) {
    tone(BUZZER_PIN, 2200, 120);
  }
}

void renderOled(int index, float tempC, float humidity) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("CARBONMIND " NODE_ID);

  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print(index);

  display.setTextSize(1);
  display.setCursor(0, 40);
  display.print("AIR QUALITY / ");
  display.println(bandName(index));

  display.setCursor(0, 52);
  display.print(tempC, 1);
  display.print(" C  ");
  display.print(humidity, 0);
  display.print("%");

  display.setCursor(96, 52);
  display.print(warmupComplete ? "RDY" : "WARM");
  display.display();
}

void printTelemetry(int index, int raw, float tempC, float humidity) {
  // Shape matches the schema documented in the repository README.
  Serial.print("{\"node_id\":\"" NODE_ID "\",");
  Serial.print("\"firmware\":\"" FIRMWARE_VER "\",");
  Serial.print("\"readings\":{\"gas_proxy_ppm\":");
  Serial.print(index);
  Serial.print(",\"adc_raw\":");
  Serial.print(raw);
  Serial.print(",\"temperature_c\":");
  Serial.print(tempC, 1);
  Serial.print(",\"humidity_pct\":");
  Serial.print(humidity, 1);
  Serial.print("},\"calibration\":{\"status\":\"uncalibrated\",\"method\":\"none\"},");
  Serial.print("\"quality\":{\"warmup_complete\":");
  Serial.print(warmupComplete ? "true" : "false");
  Serial.print(",\"samples\":");
  Serial.print(sampleCount);
  Serial.println("}}");
}

// ---- Lifecycle ------------------------------------------------------------

void setup() {
  Serial.begin(115200);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("{\"error\":\"SSD1306 not found at 0x3C\"}");
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("CARBONMIND booting");
  display.println("warming sensor...");
  display.display();

  bootMs = millis();
  Serial.print("{\"boot\":\"" NODE_ID "\",\"firmware\":\"" FIRMWARE_VER "\"}\n");
}

void loop() {
  if (!warmupComplete && millis() - bootMs >= WARMUP_MS) {
    warmupComplete = true;
    Serial.println("{\"event\":\"warmup_complete\"}");
  }

  if (millis() - lastSampleMs < SAMPLE_MS) return;
  lastSampleMs = millis();

  int raw = analogRead(MQ135_PIN);
  int index = toProxyIndex(raw);

  float tempC = dht.readTemperature();
  float humidity = dht.readHumidity();
  if (isnan(tempC)) tempC = -1;
  if (isnan(humidity)) humidity = -1;

  if (warmupComplete) {
    lastIndex = index;
    sampleCount++;
    printTelemetry(index, raw, tempC, humidity);
  }

  setLeds(warmupComplete ? index : 0);
  renderOled(warmupComplete ? index : lastIndex, tempC, humidity);
}
