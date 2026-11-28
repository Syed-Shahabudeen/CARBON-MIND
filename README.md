# CarbonMind

**Urban air-quality decision intelligence for Chennai:** ESP32 sensor nodes → a
live operations dashboard → an intervention simulator → a retrieval-grounded
assistant.

A working demonstration build with one physical sensor node, a full operator
interface and an honest account of what is measured, what is simulated and what
still needs funding.

[![CI](https://github.com/Syed-Shahabudeen/CARBON-MIND/actions/workflows/ci.yml/badge.svg)](https://github.com/Syed-Shahabudeen/CARBON-MIND/actions/workflows/ci.yml)
[![Licence: MIT](https://img.shields.io/badge/licence-MIT-0a7d4f.svg)](LICENSE)

**Reviewing this for a funding or government event?** Start with the one-page
[submission brief](docs/SUBMISSION.md) — problem with cited sources, what exists
today, what is simulated, and the Rs 1,00,000 plan.

> **Read this first:** the dashboard runs on a simulated feed. **All seven zones are
> simulated — none of them is a real monitoring station.** One breadboard node
> exists and has been photographed; the seven-zone city view is a modelled
> scenario used to design the interface and the decision logic. Every financial
> figure in the UI is an illustrative placeholder, not a measured saving. **There is
> no PM2.5 sensor on the prototype.** See [Built vs planned](#built-vs-planned) and
> [Limitations](#limitations).

---

## The problem

Chennai's air-quality problem is a monitoring problem before it is an
intervention problem: you cannot manage what you do not measure, and the
measurement network is thin.

| Finding | Figure | Source |
| --- | --- | --- |
| Air-pollution deaths in India, 2023 | > 2 million; 186 per 100,000 people; +43% since 2000 | [State of Global Air 2025](https://www.stateofglobalair.org/), Health Effects Institute |
| Economic cost of air pollution in India | US$36.8 bn, 1.36% of GDP (2019) | Pandey et al., *Lancet Planetary Health* 2021, [doi:10.1016/S2542-5196(20)30298-9](https://doi.org/10.1016/S2542-5196(20)30298-9) |
| Continuous monitors in India | 562 monitors across 294 cities; more than 64% of 742 districts have no continuous monitor | CSE, *State of India's Environment 2026*, reported by [Down To Earth](https://www.downtoearth.org.in/) |
| Effect of a decision-support system | 20-22% AQI improvement attributed to Delhi's air-quality decision-support system | Delhi winter action plan reporting; treated here as a design target, not a result of this project |

The gap is not data science talent. It is a cheap, honest pipeline from a
rupee-scale sensor to a decision a municipal officer can actually act on.

## What this repository contains

- **A dashboard** for seven Chennai zones: current gas-proxy index, status bands,
  trend, cause breakdown, an illustrative 30-minute projection and a one-click PDF brief.
- **An intervention simulator** with three levers (green belt, traffic
  restriction, industrial scrub) and a transparent, inspectable formula.
- **VayuBot**, a chat assistant that answers using the current zone numbers as
  context, backed by a server-side model call.
- **A map** with six overlays (CO₂, AQI, heat, drift, plume, risk) over real
  Chennai geography.
- **A hardware reference design**: firmware, wiring table, diagram and bill of
  materials for the one node that was actually built.

## Architecture

```mermaid
flowchart LR
    subgraph Field
        N1["ESP32 node<br/>MQ-135 + DHT11<br/>(1 built)"]
        N2["Planned nodes<br/>12 (Phase 2)"]
    end

    subgraph Browser["Operator console (React + Vite)"]
        D["Dashboard<br/>7 zones, bands, projection"]
        S["Simulator<br/>3 levers + cost model"]
        M["Map<br/>Leaflet, 6 overlays"]
        B["VayuBot<br/>chat + voice"]
        P["PDF brief<br/>jsPDF"]
    end

    subgraph Server["Express service"]
        API["POST /api/chat<br/>system prompt built from live zone state"]
    end

    LLM["NVIDIA inference endpoint<br/>meta/llama-3.1-8b-instruct"]

    N1 -.->|"telemetry schema (designed,<br/>not yet wired to the UI)"| D
    N2 -.-> D
    SIM["In-browser simulator<br/>random walk every 3.5 s"] --> D
    D --> S
    D --> P
    S --> M
    B --> API --> LLM
    API --> B
```

Two deliberately separate loops: the **simulation loop** (what the interface shows
today) and the **field loop** (the node → telemetry schema → dashboard path that
Phase 2 funding completes). They are drawn with different arrows because they are
not the same thing, and the README should not pretend they are.

## Screenshots

Captured from this build at 1440 px.

| Dashboard | Map |
| --- | --- |
| ![Dashboard](docs/screenshots/dashboard.png) | ![Map](docs/screenshots/map.png) |

| Simulator | VayuBot |
| --- | --- |
| ![Simulator](docs/screenshots/simulator.png) | ![VayuBot](docs/screenshots/chatbot.png) |

![About and reports](docs/screenshots/about.png)

## The physical node

One node was assembled and photographed; everything below is what is actually on
the breadboard.

![Breadboard prototype](docs/screenshots/hardware-breadboard-prototype.webp)

| Part | Role | Cost (Rs, actual) |
| --- | --- | --- |
| ESP32 dev board | Controller, Wi-Fi | 420 |
| MQ-135 module | Gas-based air-quality proxy | 130 |
| DHT11 | Temperature and humidity | 90 |
| SSD1306 128×64 OLED (I²C) | Local readout | 180 |
| 3 × LED + resistors | Good / fair / poor indication | 30 |
| Buzzer | Threshold alarm | 20 |
| Breadboard, jumpers, USB cable | Assembly | 130 |
| **Total** | | **~680 core; ~2,000 including spares and shipping** |

Full parts list: [hardware/BOM.md](hardware/BOM.md). Wiring table and diagram:
[hardware/wiring.md](hardware/wiring.md), [hardware/wiring-diagram.svg](hardware/wiring-diagram.svg).
Firmware: [hardware/carbonmind_node/carbonmind_node.ino](hardware/carbonmind_node/carbonmind_node.ino).

> **Metric: gas index (uncalibrated).** The MQ-135 responds to a broad family of
> gases and cannot report PM2.5 — **there is no particulate sensor on the
> prototype.** The node reports an **uncalibrated gas index**: a unitless number
> mapped from the sensor's analog output. It is not µg/m³, it is not a
> concentration, and it is not comparable with CPCB readings until calibration
> against a reference instrument is done. The interface labels it "gas index" for
> that reason; any older text that called it a concentration was wrong.
>
> **Unit label history:** earlier builds labelled the readout "ppm"; the current
> firmware and interface show a unitless, uncalibrated gas index.

## Built vs planned

Nothing in the right-hand column is claimed as done.

| Capability | Status |
| --- | --- |
| Operator dashboard, 7 zones, status bands, ticker | **Built** — simulated feed |
| Intervention simulator with cost and timeline output | **Built** — placeholder coefficients |
| VayuBot chat with live zone context, speech I/O | **Built** — needs `NVIDIA_API_KEY` |
| PDF decision brief export | **Built** |
| Leaflet map with six overlays | **Built** — real geography, simulated values |
| One ESP32 node on a breadboard | **Built** — photographed, uncalibrated |
| Firmware reference (sensor read, OLED, LEDs, buzzer) | **Built** — pin map must be checked against your wiring |
| Node → dashboard telemetry ingestion | **Planned** — schema defined, endpoint not implemented |
| Calibration against a reference PM monitor | **Planned** — Phase 2 |
| PM2.5 / PM10 sensing | **Planned** — requires funded sensors |
| 12 field nodes, weatherproof enclosures, mounting | **Planned** — see [funding plan](docs/FUNDING_AND_SUSTAINABILITY.md) |
| Multi-city deployment, accounts, database persistence | **Not started** |

## Run it locally

```bash
npm install
cp .env.example .env      # add NVIDIA_API_KEY if you want VayuBot to answer
npm run dev
```

Front end on <http://127.0.0.1:3000>, API on <http://127.0.0.1:3001>. Full detail,
including troubleshooting: [docs/SETUP.md](docs/SETUP.md).

Other commands:

```bash
npm run build     # production bundle into dist/
npm run lint      # tsc --noEmit
```

## Telemetry schema

The payload a node is designed to send. This is the contract the ingestion layer
must honour; it is documented here because the field loop is the next milestone.

```json
{
  "node_id": "CM-CHE-001",
  "firmware": "0.1.0",
  "ts": "2026-11-28T10:00:00+05:30",
  "location": { "name": "Ramapuram", "lat": 13.0328, "lon": 80.1565 },
  "readings": {
    "gas_index": 46,
    "temperature_c": 29.4,
    "humidity_pct": 61.2
  },
  "calibration": {
    "status": "uncalibrated",
    "method": "none",
    "reference": null,
    "last_calibrated": null
  },
  "quality": { "warmup_complete": true, "samples": 30 }
}
```

Field notes: `gas_index` is the raw mapped ADC value, never a mass
concentration. `calibration.status` is mandatory precisely so a downstream reader
cannot mistake an uncalibrated node for a reference-grade one.

## Documentation

| Document | What it covers |
| --- | --- |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Components, data flow, why the simulation and field loops are separate |
| [docs/FUNCTIONALITY.md](docs/FUNCTIONALITY.md) | What each screen does, and which numbers are placeholders |
| [docs/TECH_STACK.md](docs/TECH_STACK.md) | Libraries and how the pieces fit |
| [docs/SIMULATOR_METHOD.md](docs/SIMULATOR_METHOD.md) | The exact formulas behind the projection and the intervention model |
| [docs/VALIDATION_PLAN.md](docs/VALIDATION_PLAN.md) | How the node will be calibrated and the dashboard evaluated |
| [docs/ROADMAP.md](docs/ROADMAP.md) | Ordered milestones with exit criteria |
| [docs/PRIVACY_AND_SAFETY.md](docs/PRIVACY_AND_SAFETY.md) | What data is collected, what is public, what is never collected |
| [docs/FUNDING_AND_SUSTAINABILITY.md](docs/FUNDING_AND_SUSTAINABILITY.md) | The Rs 1,00,000 plan, every line marked projected |
| [docs/HARDWARE.md](docs/HARDWARE.md) | Pointer to the hardware folder and the calibration caveat |
| [docs/SUBMISSION.md](docs/SUBMISSION.md) | One-page brief for reviewers: problem, state, funding ask, governance |
| [CONTRIBUTING.md](CONTRIBUTING.md) | Conventions, honesty rules, how to run checks |
| [CHANGELOG.md](CHANGELOG.md) | Release history |

## Limitations

1. **Simulated data.** Seven-zone values come from a random walk in `src/store.ts`
   and `Dashboard.tsx`, not from instruments. The 30-minute view is an illustrative
   what-if projection (not a trained forecast): it extrapolates the current trend,
   no model is fitted and no forecast error is measured.
2. **Uncalibrated sensor.** One node, gas proxy only, no reference calibration, no
   PM2.5. Treat its output as a relative signal.
3. **Placeholder economics.** The cost coefficients in the simulator, the
   "inaction risk" figure and the report's cost table are illustrative values
   used to exercise the workflow. They are not estimates for Chennai.
4. **No persistence or accounts.** A reload resets state; nothing is stored.
5. **Model answers are not policy advice.** VayuBot summarises the numbers it is
   given; it can be wrong, and it is not a regulatory tool.
6. **Single-city, single-user.** Built for a desktop operator console, not for
   mobile field use or multi-tenant deployment.

## Roadmap

Phase 1 (this repository) is the console and one node. Phase 2 is calibration and
field deployment; Phase 3 is evaluation with a municipal partner. The ordered,
testable version lives in [docs/ROADMAP.md](docs/ROADMAP.md).

## Funding

A Rs 1,00,000 plan for a **12-node** calibrated pilot and a written evaluation.
Every line is a projection. The budgeted field node is about **Rs 3,500 including
a PM2.5 sensor** — an estimate, to be confirmed by supplier quotes. Details and
assumptions: [docs/FUNDING_AND_SUSTAINABILITY.md](docs/FUNDING_AND_SUSTAINABILITY.md).

Total spent to date on hardware: **about Rs 2,000, self-funded**.

## Authors

- **Syed Shahabudeen** — data pipeline, analytics, dashboard, documentation.
  [LinkedIn](https://www.linkedin.com/in/syed-shahabudeen-436786285/) ·
  syedshahabudeen133@gmail.com
- **Siddarth Vel** — co-developer on the hardware and application build.

## Licence

MIT — see [LICENSE](LICENSE).
