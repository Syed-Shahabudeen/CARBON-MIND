# Changelog

All notable changes to this project are documented here. Format loosely follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/); versions use
[Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added
- Hardware folder: reference firmware, wiring table, wiring diagram, bill of
  materials priced from what was actually bought.
- Documentation set: architecture, functionality, stack, simulator method,
  validation plan, roadmap, privacy and safety, funding and sustainability.
- Contributor guide, issue and pull request templates, and a CI workflow that runs
  the typecheck and the production build.
- MIT licence.

### Changed
- README rewritten as a project front page: problem with cited figures, Mermaid
  architecture, screenshots, an explicit built-versus-planned table, and
  limitations stated before features.
- A persistent notice in the header states that readings are simulated and
  financial figures illustrative.

### Removed
- `scratch/`, `.vscode/` and three loose top-level notes, moved under `docs/`.

### Fixed
- Duplicate `dev` script key in `package.json`.
- Dev server binds to loopback instead of all interfaces.
- `tsc --noEmit` failed on the dashboard's `ZoneCard` key.

## [0.1.0] - 2026-06-04

### Added
- Initial CarbonMind console: dashboard for seven Chennai zones, intervention
  simulator, Leaflet map with six overlays, VayuBot chat with speech output, and a
  client-side PDF decision brief.

[Unreleased]: https://github.com/Syed-Shahabudeen/CARBON-MIND/compare/v0.1.0...HEAD
[0.1.0]: https://github.com/Syed-Shahabudeen/CARBON-MIND/releases/tag/v0.1.0
