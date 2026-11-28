# Simulator and projection method

Everything here is deterministic arithmetic on constants. There is no fitted
model, no training data and no validation set. This document exists so that claim
is checkable line by line.

## 1. The live feed

`src/pages/Dashboard.tsx` and `src/pages/Home.tsx`:

```ts
setInterval(() => {
  zones.forEach(zone => {
    const offset = Math.floor(Math.random() * 5) - 2;   // -2 .. +2
    updateZoneGasIndex(zone.id, zone.gasIndex + offset);
  });
}, 3500);
```

A symmetric random walk with step −2…+2, applied every 3.5 s, unbounded. Each
zone drifts independently. The band is recomputed on every write:

| Band | Condition |
| --- | --- |
| POOR / DANGEROUS | index > 200 |
| MODERATE | index > 130 |
| FAIR | index > 80 |
| GOOD | otherwise |

These are the same thresholds the firmware uses, so a future real feed will colour
the UI identically.

Consequences worth stating plainly:

- The trend is a random walk, so it has no autocorrelation structure that a real
  pollutant series would have (diurnal peaks, wind response, weekend effects).
- Values drift without bound; over hours a zone can wander far from its seed.
- Two browser tabs show different numbers for the same zone, because each tab runs
  its own interval.

## 2. The intervention model

`src/pages/Simulator.tsx`:

```ts
reduction   = greenBelt * 0.4 + traffic * 0.6 + industrial * 0.8    // index units
projected   = max(round(base - reduction), 40)                      // floor at 40
cost_crore  = greenBelt * 0.06 + traffic * 0.045 + industrial * 0.09
timeline    = round(cost_crore * 3)                                 // "local cycles"
```

The levers are 0-100 integers. Coefficients are hand-chosen to make the sliders
feel consequential: a maximum industrial scrub (100) removes 80 units, a maximum
green belt removes 40. Nothing links those numbers to measured effect sizes for
Chennai, and the cost coefficients are not derived from tender data.

The `40` floor is a presentational guard, not a physical bound.

**"AI Optimize"** writes the fixed preset `{ greenBelt: 80, traffic: 40,
industrial: 90 }` and shows a toast. It is not an optimiser: no objective function
is searched and the preset is not the minimum-cost solution to any stated target.
The name is retained because it is part of the interface, but the documentation and
the README do not claim optimisation.

## 3. The 30-minute projection chart

`ForecastChart.tsx` projects two lines from the selected zone's stored trend: a
no-action continuation and an intervention line offset by the simulator's current
reduction. It is an illustrative what-if projection, not a trained forecast and
not a time-series model. No model is
evaluated, so no error metric (MAE, RMSE) is reported anywhere in this README or
the docs — there is nothing meaningful to measure against.

## 4. What would make this a model

1. Real co-located series: node output plus a reference monitor, same hours, same
   location.
2. A calibration curve from (1), with residual diagnostics.
3. A baseline before any forecast is added: seasonal-naive or persistence.
4. Backtested error on held-out periods, reported with the interval.
5. Effect sizes for each intervention lever taken from evaluated programmes, with
   citations, instead of coefficients tuned for slider feel.

Until 1-4 exist, the honest label for sections 1-3 is "simulated" and the docs say
so in the first paragraph of every relevant file.
