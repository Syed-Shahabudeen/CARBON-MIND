# Hardware

One node was built. This folder documents exactly that node — not a fleet.

| File | Contents |
| --- | --- |
| [BOM.md](BOM.md) | Every part on the breadboard, with what was actually paid |
| [wiring.md](wiring.md) | Pin-by-pin connection table and power notes |
| [wiring-diagram.svg](wiring-diagram.svg) | Schematic-style diagram of the same connections |
| [carbonmind_node/carbonmind_node.ino](carbonmind_node/carbonmind_node.ino) | Reference firmware |

Photograph of the assembled prototype:
[../docs/screenshots/hardware-breadboard-prototype.webp](../docs/screenshots/hardware-breadboard-prototype.webp)

## What it measures

- **MQ-135** — a broad-spectrum gas sensor. It responds to CO₂, NH₃, NOₓ, alcohol,
  benzene and smoke together, so its output is a **gas-based air-quality proxy
  index**, not a concentration. The firmware maps the ADC reading to a 0-1000
  index and labels it `gas_proxy_ppm` to keep that distinction visible in the data.
- **DHT11** — temperature and humidity, used to sanity-check the gas reading
  (response drifts with humidity) and shown on the OLED.

## What it does not measure

- **PM2.5 / PM10.** There is no particulate sensor. This is the single biggest gap
  and it is a funded Phase 2 item.
- **Calibrated concentration.** No co-location with a reference monitor has been
  done, so the index cannot be converted to µg/m³ or compared with CPCB values.

Any claim that this node "monitors air quality across seven zones" would be false.
It is one uncalibrated node on a breadboard, plus a modelled city view.

## Warm-up

The MQ-135 heater needs a burn-in. The firmware waits 60 s after boot and ignores
readings until then; a freshly powered sensor also needs several hours of
continuous operation before its baseline is stable. Plan for this in any field
deployment — log it rather than silently reporting the first sample.

## Power

The MQ-135 heater draws roughly 150 mA at 5 V, which is more than the ESP32's
3.3 V regulator branch should carry. Power the module from the board's 5 V (VIN)
pin and make sure the analog output cannot exceed 3.3 V before it reaches the
ESP32 ADC — use a divider if your module's output swings higher. This matters for
node lifetime, not just for the demo.
