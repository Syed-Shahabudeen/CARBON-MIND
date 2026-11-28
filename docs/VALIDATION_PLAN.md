# Validation plan

This is a plan. No result in this repository comes from it yet.

## Why it exists

The node reports a gas-proxy index. Nothing here converts that index into a
concentration, and no number in the dashboard has been checked against a reference
instrument. Until that happens the project has a well-built interface and an
unvalidated sensor, which is exactly what the README says.

## Phase A — sensor characterisation (single node, indoor)

**Goal:** know what the sensor actually does before spending money on a fleet.

| Test | Method | Pass criterion |
| --- | --- | --- |
| Burn-in | Log the index for 24 h at constant conditions after power-up | Drift < 5% of full scale over the last 12 h |
| Repeatability | Same conditions, 30 readings 1 min apart | Coefficient of variation < 10% |
| Humidity sensitivity | Paired DHT11 readings across a humidity change | Quantify the slope; do not "correct" it yet |
| Rail check | Multimeter on the analog output at max exposure | Output never exceeds 3.3 V at the ADC |

Exit: a short write-up with the four numbers above, including the failures.

## Phase B — co-location with a reference monitor

**Goal:** the only way to say "this index means something".

1. Place the node within roughly 100 m of a continuous CPCB monitor, at similar
   height, for at least two weeks.
2. Pull the monitor's PM2.5, PM10, NO₂ and CO series for the same window from the
   CPCB/data.gov.in API.
3. Fit a calibration curve per pollutant; report R² and residual plots, not just
   R².
4. Keep the raw ADC value alongside the corrected number in every stored record.

Honest caveat to state in the write-up: an MQ-135 correlates best with total
reducing gases, and a PM2.5 fit is a proxy fit, not a measurement. If R² is poor,
the correct outcome is to report that and add a particulate sensor, not to tune
until the number looks plausible.

## Phase C — decision-layer evaluation

**Goal:** evaluate the console, not just the sensor.

| Question | Method |
| --- | --- |
| Can an officer read the screen in under a minute? | Task-based check with 3-5 people unfamiliar with the tool; time to answer "which zone is worst and why" |
| Does the simulator change a decision? | Same scenario presented with and without the projection; record the choice |
| Is the PDF brief usable? | One-page constraint test with a municipal reviewer |
| Does VayuBot stay grounded? | Prompt set with questions the data cannot answer; count fabricated specifics |

These are small-n qualitative checks and should be presented that way. A "user
study" of five people is not evidence of impact, and the README will not describe
it as one.

## Phase D — field trial (requires funding)

20-25 nodes, 8-12 weeks, one or two wards, with a pre-registered comparison
against the existing monitoring record. Success means the node network reproduces
the reference monitor's daily pattern within a stated tolerance, not that AQI
"improved" — attributing a city-level change to a monitoring project is not
something a 12-week trial can establish.
