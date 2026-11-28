# Tech Stack and How It Works

## Stack

| Layer | Choice |
| --- | --- |
| UI | React 19 with function components and hooks |
| Build | Vite 6, TypeScript 5.8 (`tsc --noEmit` is the lint step) |
| Styling | Tailwind CSS 4 through `@tailwindcss/vite`, custom theme tokens in `src/index.css` |
| Motion | `motion` (Framer Motion API) for entrance and slider transitions |
| Icons | `lucide-react` |
| State | Zustand (`src/store.ts`) — zones, selected zone, chat messages, simulator parameters |
| Charts | Recharts 3 (SVG) for the projection, cause breakdown and trends |
| Map | Leaflet 1.9 loaded from unpkg inside `public/CarbonMind_map_v9.html` |
| PDF | jsPDF, generated in the browser |
| API | Express 4 on Node, `cors`, `dotenv`, `node-fetch` |
| Model call | NVIDIA `integrate.api.nvidia.com`, `meta/llama-3.1-8b-instruct` |

## How it works

### Simulation instead of telemetry

Both `Dashboard.tsx` and `Home.tsx` start an interval that applies a small random
walk to every zone's gas index through `updateZoneGasIndex`. The status band is recomputed
from the new value with the same thresholds used everywhere else. Nothing is
fetched: there is no MQTT broker, no WebSocket and no device API in this build.
The header's "SIMULATED FEED" badge refers to that in-browser loop.

### One source of truth for numbers

`INITIAL_ZONES` in `src/store.ts` is the only place zone data is defined. The
gauge, zone cards, ticker, simulator, map seed and the chat context all read from
it, so a change there propagates consistently. `server.js` keeps its own copy of
the same seven zones purely as a fallback when the client sends none.

### Chat context injection

`VayuBot.tsx` sends the conversation plus the current zones. `buildSystemPrompt`
in `server.js` flattens them to `Name: 148 gas index (MODERATE), …` and prepends that to
the system message, so the model can answer about the current screen without the
user restating it. The request is server-side, so the API key stays on the server.

### Projection

The 30-minute view is an illustrative what-if projection (not a trained forecast):
it is a two-line extrapolation, not a time-series model: the
no-action line extends the stored trend, the intervention line subtracts the
simulator's reduction estimate. Treat both as visual what-ifs.

### Map

`public/CarbonMind_map_v9.html` is a self-contained Leaflet page with its own
styling, marker layer and six selectable overlays. It is embedded as an iframe so
it can be iterated without touching the React bundle.
