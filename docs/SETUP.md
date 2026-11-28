# Setup

CarbonMind is a Vite + React + TypeScript front end with one small Express
service for the VayuBot chat route.

## Prerequisites

- Node.js 18 or newer
- npm (the repo ships a `package-lock.json`)

## Install

```bash
npm install
```

## Environment

Copy the example file and fill in what you have:

```bash
cp .env.example .env
```

| Variable | Required | Purpose |
| --- | --- | --- |
| `NVIDIA_API_KEY` | only for VayuBot | Server-side key for the NVIDIA inference endpoint. Without it `/api/chat` returns a clear 500 and the rest of the app still works. |
| `PORT` | no | Port for the Express service. Default `3001`. |

Never commit `.env`. It is ignored by `.gitignore`, and the key is only ever read
in `server.js`, never in browser code.

## Run

```bash
npm run dev
```

This starts both processes with `concurrently`:

- front end: Vite on <http://127.0.0.1:3000>
- API: Express on <http://127.0.0.1:3001>

If port 3000 is already taken, Vite picks the next free port — read the terminal
output for the actual URL. The front end calls the API on 3001, so change both
ports together if you move them.

Run only one side if you prefer:

```bash
npm run frontend
npm run server
```

## Build

```bash
npm run build     # writes dist/
npm run lint      # tsc --noEmit
npm run preview   # serve the built bundle
```

`dist/` is a static bundle. The chat route is a separate Node process, so a static
host alone will serve the UI but VayuBot will fail until the Express service is
running somewhere the browser can reach.

## Troubleshooting

- **Blank map tiles** — the map iframe loads Leaflet from unpkg and tiles from
  CARTO. Both must be reachable; `index.html` contains a CSP that allows them.
- **VayuBot says the key is missing** — `NVIDIA_API_KEY` is unset in `.env`, or the
  server process was started before you added it. Restart `npm run server`.
- **Port already in use** — stop the old process, or set `PORT` and adjust the
  front end's API base.
