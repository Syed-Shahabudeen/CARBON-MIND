# Bill of materials — one node as built

Prices are what was actually paid in Chennai in 2026, in Indian rupees. They are
not distributor quotes.

## Core node

| # | Part | Spec | Qty | Unit (Rs) | Total (Rs) | Notes |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | ESP32 dev board | ESP32-WROOM-32, 30-pin | 1 | 420 | 420 | Wi-Fi + ADC |
| 2 | MQ-135 module | Analog gas sensor, 5 V heater | 1 | 130 | 130 | Gas proxy only |
| 3 | DHT11 module | Temperature + humidity | 1 | 90 | 90 | ±2 °C, ±5% RH |
| 4 | OLED display | SSD1306 128×64, I²C | 1 | 180 | 180 | Local readout |
| 5 | LEDs | Red, yellow, green, 5 mm | 3 | 3 | 9 | Status bands |
| 6 | Resistors | 220 Ω | 3 | 1 | 3 | LED current limiting |
| 7 | Buzzer | Active, 5 V | 1 | 20 | 20 | Threshold alarm |
| 8 | Breadboard | 830-point | 1 | 90 | 90 | Prototype only |
| 9 | Jumper wires | M-M, assorted | 20 | 2 | 40 | |
| 10 | USB cable | Micro-USB, data | 1 | 60 | 60 | Power + flashing |
| | | | | | **~1,042** | |

Actual outlay including shipping and a spare MQ-135 came to **about Rs 2,000**, all
self-funded. The frequently quoted "core node under Rs 700" refers to items 1-3 and
7 only.

## Not purchased (Phase 2, projected)

Listed so the gap between "what exists" and "what a field node needs" is explicit.
Every price here is a **projection**, not a quote.

| Item | Projected unit cost (Rs) | Why it is needed |
| --- | --- | --- |
| PM2.5/PM10 optical sensor (e.g. PMS5003 class) | 1,200-2,500 | The measurement this project is actually about |
| Reference co-location / calibration run | 3,000-6,000 per node, one-off | Converts a proxy index into a defensible number |
| Weatherproof enclosure + cable glands | 400-700 | Monsoon exposure |
| Mounting bracket and pole hardware | 300-500 | Rooftop or lamp-post installation |
| 5 V 2 A supply or solar + battery | 500-1,500 | Continuous duty |
| SIM / connectivity allowance | 100-200 per month | Backhaul where Wi-Fi is absent |
| **Projected field-node cost** | **~3,500-6,000** | Excludes calibration |

## Consumables and tooling (not per node)

Soldering iron, multimeter, heat-shrink, spare jumpers — already owned, excluded
from the budget. A multimeter is not optional: verifying the MQ-135 output voltage
before it reaches the ESP32 ADC is a wiring-safety step, not a nicety.
