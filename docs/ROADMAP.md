# Roadmap

Ordered by dependency, with a testable exit condition per milestone. Anything not
listed as done in the README is not done.

## M0 — Console (done)

Dashboard, simulator, map, assistant, PDF brief, single node on a breadboard.

**Exit:** `npm run build` and `npm run lint` pass; all six routes render; the
breadboard node runs the reference firmware.

## M1 — Honest data labels (done in this branch)

A persistent notice in the header states that readings are simulated and financial
figures illustrative, so a screenshot cannot be mistaken for a deployment.

**Exit:** the notice is visible on every route, including the map iframe's parent.

## M2 — Ingestion path

Replace the random walk with a real source.

- `POST /api/telemetry` accepting the schema in the README, with a per-node token.
- Validation: reject readings whose `calibration.status` is missing.
- Storage: SQLite or a hosted Postgres, one row per reading.
- The dashboard subscribes to the last N readings per zone and falls back to the
  simulator only when a zone has no live data — and shows which mode it is in.

**Exit:** a node posting to the endpoint makes a zone's number change on screen,
labelled `LIVE`, with the simulator off for that zone.

## M3 — Sensor validation

Phase A and B of [VALIDATION_PLAN.md](VALIDATION_PLAN.md).

**Exit:** a published calibration curve with residuals, and either a defensible
concentration estimate or a documented negative result.

## M4 — Particulate sensing

Add PM2.5/PM10 hardware and a second calibration. The project's premise is
particulate health burden, so this is not optional for a real deployment.

**Exit:** a node reporting PM2.5 with a stated uncertainty against a reference.

## M5 — Field deployment

20-25 nodes, 8-12 weeks, one municipal partner. Requires the funding plan to be
met.

**Exit:** uptime above 90%, calibration maintained, a written evaluation including
what did not work.

## Deliberately not planned

- Multi-city support, accounts, or a public API — no user has asked for them and
  they add surface area without answering the core question.
- An "AI forecast" trained on simulated data — that would manufacture credibility
  the project has not earned.
