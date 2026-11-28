# Wiring

These are the connections used by the reference firmware in
[`carbonmind_node/carbonmind_node.ino`](carbonmind_node/carbonmind_node.ino).
**Verify them against your own board before powering it** — ESP32 pin numbering
varies between "GPIO number" and "physical pin number" on different breakout
boards, and a mismatch here is how boards die.

## Connections

| Component | Component pin | ESP32 pin | Note |
| --- | --- | --- | --- |
| MQ-135 | VCC | VIN (5 V) | Heater draws ~150 mA |
| MQ-135 | GND | GND | Common ground |
| MQ-135 | AO | GPIO 34 | ADC1, input-only pin |
| DHT11 | VCC | 3V3 | |
| DHT11 | DATA | GPIO 4 | 10 kΩ pull-up to 3V3 if the module lacks one |
| DHT11 | GND | GND | |
| OLED SSD1306 | VCC | 3V3 | |
| OLED SSD1306 | GND | GND | |
| OLED SSD1306 | SDA | GPIO 21 | Default I²C SDA |
| OLED SSD1306 | SCL | GPIO 22 | Default I²C SCL |
| LED green | Anode (via 220 Ω) | GPIO 25 | Good band |
| LED yellow | Anode (via 220 Ω) | GPIO 26 | Fair band |
| LED red | Anode (via 220 Ω) | GPIO 27 | Poor band |
| All LEDs | Cathode | GND | |
| Buzzer | + | GPIO 33 | Active buzzer |
| Buzzer | − | GND | |

## Three things that will bite you

1. **ADC range.** The ESP32 ADC reads 0-3.3 V and is not linear near the rails.
   GPIO 34 is on ADC1, which is the bank that still works while Wi-Fi is on
   (ADC2 is shared with the radio). This is why the sensor is not on GPIO 35/36 or
   an ADC2 pin.
2. **Sensor output voltage.** Many MQ-135 modules swing to the full 5 V supply.
   Feeding 5 V into a 3.3 V ADC damages the pin. Measure AO with a multimeter
   first; if it can exceed 3.3 V, add a two-resistor divider (e.g. 10 kΩ / 20 kΩ)
   and scale the reading in firmware.
3. **Warm-up.** The heater needs burn-in. The firmware enforces a 60 s warm-up and
   reports `warmup_complete: false` until then. A cold sensor reads high and drifts.

## Diagram

[`wiring-diagram.svg`](wiring-diagram.svg) shows the same table graphically. It is
drawn from the table above, not traced from a photograph — if the two ever
disagree, the photograph of the real board wins and the table should be corrected.

![Breadboard prototype](../docs/screenshots/hardware-breadboard-prototype.webp)
