# Hardware

The hardware documentation lives in [`../hardware/`](../hardware/):

| File | Contents |
| --- | --- |
| [../hardware/README.md](../hardware/README.md) | What the node measures, what it does not, warm-up and power notes |
| [../hardware/BOM.md](../hardware/BOM.md) | Parts as bought, with actual prices, plus projected Phase 2 items |
| [../hardware/wiring.md](../hardware/wiring.md) | Pin table and the three failure modes to check first |
| [../hardware/wiring-diagram.svg](../hardware/wiring-diagram.svg) | Diagram of the same connections |
| [../hardware/carbonmind_node/carbonmind_node.ino](../hardware/carbonmind_node/carbonmind_node.ino) | Reference firmware |

## The one-paragraph summary

One ESP32 reads an MQ-135 gas sensor and a DHT11, drives three status LEDs and a
buzzer, and shows the result on a 128×64 OLED. It cost about Rs 2,000. It has no
particulate sensor and no calibration against a reference instrument, so its output
is a gas-based proxy index and nothing else. The seven zones on the dashboard are a
modelled scenario, not seven of these.
