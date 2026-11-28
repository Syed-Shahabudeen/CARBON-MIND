# CarbonMind — submission brief

**One page for reviewers.** Everything below is verifiable from this repository.

| | |
| --- | --- |
| **Project** | CarbonMind — urban air-quality decision intelligence |
| **Applicant** | Syed Shahabudeen (B.Tech CSE, SRM IST) · co-developer Siddarth Vel |
| **Category** | Smart and sustainable cities; public health data |
| **Stage** | Working prototype: operator console complete, one physical node built |
| **Funding sought** | Rs 1,00,000 for a 12-node calibrated pilot |
| **Spent to date** | About Rs 2,000, self-funded |

## The problem, with sources

| Finding | Figure | Source |
| --- | --- | --- |
| Air-pollution deaths in India, 2023 | > 2 million; 186 per 100,000; +43% since 2000 | State of Global Air 2025 (HEI) |
| Economic cost | US$36.8 bn, 1.36% of GDP | *Lancet Planetary Health* 2021, doi:10.1016/S2542-5196(20)30298-9 |
| Monitoring coverage | 562 monitors / 294 cities; > 64% of 742 districts uncovered | CSE, *State of India's Environment 2026* |

Chennai's gap is not analysis — it is the distance between a monitor and a
decision. A ward officer cannot act on a city-average AQI.

## What exists today

| Component | State |
| --- | --- |
| Operator console (dashboard, map, simulator, assistant, PDF brief) | **Built**, running on a simulated feed |
| One ESP32 node: MQ-135, DHT11, OLED, LEDs, buzzer | **Built**, photographed, firmware included |
| Firmware reference + wiring table + diagram + BOM | **Built**, open source |
| Documentation set (8 documents) + CI + licence | **Built** |
| Node → dashboard ingestion | **Designed** (schema published), not implemented |
| Calibration against a reference monitor | **Planned** (method published) |
| PM2.5 sensing | **Planned** — requires funded sensors |
| Multi-node field network | **Planned** — the funding ask |

## What is simulated — stated plainly

- **All seven zones on the dashboard are simulated.** One physical node exists; the
  city view is a modelled scenario used to design the decision logic.
- **The intervention model is arithmetic on placeholder coefficients**, not a
  calibrated cost-benefit model.
- **The node reports an uncalibrated gas index**, not a concentration, and has **no
  particulate sensor**.
- The app says both of these on screen, on every page, in a persistent strip.

A reviewer should treat this as a working interface plus a validated engineering
plan — not as a deployed monitoring network. That distinction is the point of the
submission: it is what a pilot is for.

## Why fund it

Rs 1,00,000 turns one breadboard node into a **12-node calibrated network in one or
two wards, with a written evaluation**. The budget, line by line, is in
[FUNDING_AND_SUSTAINABILITY.md](FUNDING_AND_SUSTAINABILITY.md) — every figure marked
projected, no salary line, no equipment the team already owns.

The risk being retired is specific: *does a low-cost node track a reference monitor
closely enough to be worth deploying?* Phase A of
[VALIDATION_PLAN.md](VALIDATION_PLAN.md) answers that for almost no money, before any
capital is committed.

## Deliverables if funded

1. 12 calibrated nodes, 8-12 weeks, one to two wards, with uptime reported.
2. Published calibration curve with residuals — including a negative result if that
   is the outcome.
3. A written evaluation of the decision layer with a municipal user (small-n,
   qualitative, reported as such).
4. Open firmware, open console, open method — MIT, as now.

## Evaluate it in five minutes

1. [README](../README.md) — problem, architecture, built-vs-planned table, limitations.
2. [Screenshots](../docs/screenshots/) — real captures from a local run at 1440 px.
3. [Hardware](../hardware/) — firmware, wiring, BOM with prices actually paid.
4. [SIMULATOR_METHOD.md](SIMULATOR_METHOD.md) — the exact formulas, so the
   intervention model can be checked rather than believed.
5. [ROADMAP.md](ROADMAP.md) — ordered milestones, each with an exit criterion.

## Governance and ethics

- **No personal data anywhere.** The system handles environmental readings only; no
  names, no images, no location traces. See
  [PRIVACY_AND_SAFETY.md](PRIVACY_AND_SAFETY.md).
- **Open licence.** MIT, so a municipal partner can reuse and modify it without
  procurement friction.
- **No unsourced claims.** Every statistic in this repository carries a citation and
  a date; figures that are placeholders are labelled in the interface, not just in
  the documentation.
- **No vendor lock-in.** No paid service is required to run the console; the only
  external call is the optional assistant, and its key is server-side.

## Known gaps, stated up front

| Gap | Mitigation planned |
| --- | --- |
| No particulate sensor | PM2.5/PM10 in the funded node specification |
| No calibration | Phase B co-location with a CPCB monitor |
| No measured accuracy for the assistant | Grounding restricted to supplied zone data; not presented as advice |
| Chat API is unauthenticated and open-CORS | Rate limiting and same-origin policy before any public host |
| Firmware not yet compiled in CI | Arduino build in CI once the toolchain is pinned |

## Contact

- Syed Shahabudeen — syedshahabudeen133@gmail.com
- [LinkedIn](https://www.linkedin.com/in/syed-shahabudeen-436786285/)
- Repository: https://github.com/Syed-Shahabudeen/CARBON-MIND
