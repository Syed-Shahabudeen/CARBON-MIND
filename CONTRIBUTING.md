# Contributing

Small project, two maintainers. The rules below exist because most of what goes
wrong in a project like this is not code — it is a claim that outruns the evidence.

## The honesty rules

1. **Label simulated data.** Anything generated rather than measured says so, in
   the UI and in the docs. Never remove a "simulated" notice to make a screenshot
   look better.
2. **No invented numbers.** No made-up user counts, accuracy figures, cost savings,
   deployments or citations. If a figure is an estimate, say "projected" and give
   the assumption.
3. **No PM2.5 claims.** There is no particulate sensor in the build. Do not write
   text that implies one.
4. **One node is one node.** Do not describe the seven-zone view as a deployment.
5. **Cite statistics.** Every external number needs a source and a date. If you
   cannot find the source, drop the number.

## Workflow

```bash
npm install
git checkout -b feat/short-description
# ... change ...
npm run lint      # tsc --noEmit
npm run build
git commit -m "feat: short description"
```

- Branch from `main`; do not commit to `main` directly.
- One logical change per pull request.
- Conventional commit prefixes: `feat`, `fix`, `docs`, `chore`, `refactor`, `test`.
- Do not force-push a branch that has review comments on it.

## What CI checks

`.github/workflows/ci.yml` runs `npm ci`, `npm run lint` and `npm run build` on
Node 20. It does not run browser tests; there are none.

## Secrets

Never commit a key, token, Wi-Fi password or `.env` file.

- Application secrets go in `.env` (ignored). `NVIDIA_API_KEY` is read only in
  `server.js`.
- Firmware credentials go in `hardware/carbonmind_node/secrets.h` (ignored). Copy
  `secrets.example.h`.
- If you find a leaked credential in history, report it privately rather than
  opening a public issue, and rotate the key first — removing it from a commit does
  not un-leak it.

## Documentation changes

- Keep the "Built vs planned" table in the README accurate. Moving an item from
  planned to built requires a link to the thing that proves it.
- If you change a formula in `Simulator.tsx` or the random walk in `Dashboard.tsx`,
  update `docs/SIMULATOR_METHOD.md` in the same pull request. That document is the
  contract that keeps the maths checkable.
- Screenshots must come from a real run of this code, with the simulated-data
  notice visible.

## Reporting a problem

Use the issue templates. For anything involving a leaked secret or a safety
problem in the hardware notes, contact the maintainer directly instead:
syedshahabudeen133@gmail.com.
