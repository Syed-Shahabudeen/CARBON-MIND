# Architecture

## Two loops that must not be confused

CarbonMind has a working interface and a partially working field layer. They are
drawn separately because conflating them is how demo projects end up claiming
deployments that do not exist.

```mermaid
flowchart TB
    subgraph Field["Field layer — partially built"]
        NODE["ESP32 node<br/>MQ-135 + DHT11<br/>built, uncalibrated"]
        SEC["secrets.h<br/>Wi-Fi, git-ignored"]
        NODE --- SEC
        INGEST["Ingestion endpoint<br/>NOT IMPLEMENTED"]
        NODE -.->|"serial JSON now,<br/>HTTP later"| INGEST
    end

    subgraph Client["Client layer — built"]
        STORE["Zustand store<br/>src/store.ts<br/>7 zones"]
        DASH["Dashboard"]
        SIM["Simulator"]
        MAP["Map iframe"]
        BOT["VayuBot UI"]
        PDF["PDF export"]
        STORE --> DASH
        STORE --> SIM
        STORE --> MAP
        STORE --> BOT
        DASH --> PDF
    end

    subgraph Backend["Server layer — built"]
        EXPRESS["Express<br/>POST /api/chat"]
        ENV[".env<br/>NVIDIA_API_KEY"]
        EXPRESS --- ENV
    end

    LLM["NVIDIA inference<br/>llama-3.1-8b-instruct"]

    INGEST -.->|"planned: replaces<br/>the random walk"| STORE
    BOT -->|"messages + current zones"| EXPRESS
    EXPRESS --> LLM
    LLM --> EXPRESS
    EXPRESS --> BOT
```

Solid arrows exist today. Dotted arrows are design intent, not behaviour.

## Components

| Path | Responsibility |
| --- | --- |
| `src/store.ts` | Single source of truth: seven zones, selection, chat history, simulator parameters, status thresholds |
| `src/pages/Dashboard.tsx` | Zone grid, live panel, ticker, illustrative 30-minute projection, PDF brief |
| `src/pages/Simulator.tsx` | Three levers, projection formula, cost estimate, preset |
| `src/pages/MapView.tsx` | Full-height iframe host for the Leaflet map |
| `public/CarbonMind_map_v9.html` | Standalone Leaflet map, six overlays |
| `src/pages/VayuBot.tsx` | Chat UI, speech synthesis, optional speech recognition |
| `src/pages/Home.tsx` | Landing view, duplicate of the live feed for presentation |
| `src/pages/About.tsx` | Narrative page reached through the REPORTS nav item |
| `src/components/dashboard/*` | Gauge, zone card, cause chart, projection chart |
| `src/components/reports/ReportGenerator.tsx` | Report composition helpers |
| `server.js` | Express service, builds the system prompt, calls the model |

## Data flow, end to end

1. **Zone state** lives in the Zustand store. `INITIAL_ZONES` is the seed.
2. **Simulation** — `Dashboard.tsx` and `Home.tsx` each run a 3.5 s interval that
   adds a random offset in the range −2…+2 to every zone and recomputes its band
   from the same thresholds (`> 200` poor, `> 130` moderate, `> 80` fair, else
   good).
3. **Derived views** — the gauge is pinned to Ramapuram; the cause chart and
   projection read the selected zone; the simulator reads the selected zone's base
   value and applies its own formula.
4. **Chat** — the client posts `{ messages, zones }`; the server flattens zones
   into `Name: 148 gas index (MODERATE), …`, prepends it to a persona prompt, and
   forwards the conversation to the model. The reply returns as JSON and is read
   aloud by the browser if the user enables audio.
5. **Report** — `handleExport` collects the current zones and builds a two-page
   A4 PDF entirely client-side.

## Why the chat route is a separate process

The model key must never be in browser code. A static bundle cannot keep a secret,
so the one network call that needs a credential lives in `server.js`, reading
`process.env.NVIDIA_API_KEY`. Everything else is static and could be hosted on any
CDN; the chat feature needs that one Node process running.

## Scaling path

The interface assumes seven zones and a desktop operator. The store, the charts and
the map are all driven from one array, so adding zones is data work, not a rewrite.
What does not scale as-is: the in-browser random walk (must be replaced by real
ingestion), the absence of any persistence layer, and the unbounded `cors()` on the
API.
