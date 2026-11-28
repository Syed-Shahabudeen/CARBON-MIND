# Functionality Overview

CarbonMind is a browser-based decision-support dashboard for urban air quality in
Chennai. It is a **demonstration build**: the interface, the intervention model and
the assistant are real and runnable, but the sensor readings they display are
simulated. See [SIMULATOR_METHOD.md](SIMULATOR_METHOD.md) for exactly how.

## 1. Dashboard (`/dashboard`)

- Seven Chennai zones held in a Zustand store (`src/store.ts`): Ramapuram,
  Velachery, Perungudi, Arumbakkam, Alandur, Tambaram, T. Nagar.
- Each zone carries a gas index (uncalibrated, unitless), a status band, an AQI-style number
  and a short trend series.
- Status bands are fixed thresholds in `updateZoneGasIndex`: `> 200 DANGEROUS`,
  `> 130 MODERATE`, `> 80 FAIR`, otherwise `GOOD`.
- A `setInterval` every 3.5 s applies a small random walk to the values, which is
  what produces the "live" feel. No network device is contacted.
- The left-hand live panel is pinned to Ramapuram so the number does not jump when
  the operator selects a different zone.
- City-wide strip: a scrolling ticker, a "cost of inaction" figure and three KPI
  tiles. These are illustrative placeholders, not measurements.
- **Export report** (`src/components/reports/ReportGenerator.tsx`) builds a PDF
  client-side with jsPDF from whatever is currently in the store.

## 2. Illustrative 30-minute projection

`src/components/dashboard/ForecastChart.tsx` draws two Recharts lines: a
no-action path extrapolated from the current trend, and an intervention path
derived from the simulator's reduction coefficients. Both are illustrative
what-if projections (not a trained forecast) from a constant, not a fitted model:
the panel is labelled "30-MIN ILLUSTRATIVE PROJECTION" for that reason.

## 3. Causal attribution

`src/components/dashboard/CauseChart.tsx` renders a per-zone breakdown of
suspected sources (traffic, industrial, dust, construction, landfill, commercial).
The percentages are static illustrative values in `src/store.ts`, not results of
source apportionment.

## 4. VayuBot (`/chatbot`)

- Chat UI in `src/pages/VayuBot.tsx`, posting to the Express backend at
  `POST /api/chat`.
- `server.js` forwards to the NVIDIA-hosted OpenAI-compatible endpoint using
  `meta/llama-3.1-8b-instruct` and a server-side `NVIDIA_API_KEY`. The key never
  reaches the browser.
- The system prompt is built at request time from the zone array the client
  sends, so answers reference the current (simulated) numbers.
- Browser speech synthesis reads replies aloud; Chrome's
  `webkitSpeechRecognition` provides optional voice input where available.
- Without a key the endpoint returns 500 with a clear message and the UI shows an
  error — the rest of the app keeps working.

## 5. Intervention simulator (`/simulator`)

Three sliders — green belt, traffic restriction, industrial scrub, each 0-100% —
feed two transparent formulas in `src/pages/Simulator.tsx`:

```
projected_index = max(round(base_index - (greenBelt*0.4 + traffic*0.6 + industrial*0.8)), 40)
cost_crore    = greenBelt*0.06 + traffic*0.045 + industrial*0.09
```

"AI Optimize" simply writes a fixed preset (80 / 40 / 90) and shows a toast. There
is no optimiser: the preset is a hand-picked combination, not a solved optimum.
Costs are placeholder coefficients and must be replaced with real unit rates before
anyone uses them for budgeting.

## 6. Map (`/map`)

`src/pages/MapView.tsx` embeds `public/CarbonMind_map_v9.html` in a full-height
iframe. That page is a standalone Leaflet map (tiles from CARTO) with seven zone
markers and six view modes: CO₂, AQI, heat, drift, plume and risk. It generates
its own animated values in the browser so the layers move; the geography is real,
the readings are not.

## 7. About / reports (`/about`)

The page labelled **REPORTS** in the navigation is a static narrative page: the
project's framing, a four-step pipeline description and hardware summary. Figures
on it (city count, cost-saving and economic-impact tiles) are illustrative
placeholders and are not cited measurements.

## What is deliberately absent

- No database, no accounts, no server-side persistence. A page reload resets
  everything.
- No PM2.5 sensor. The physical node measures a gas proxy only; PM2.5 is a funded
  Phase 2 item (see [../hardware/README.md](../hardware/README.md)).
- No real deployment across zones. One breadboard node exists.
