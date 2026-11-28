# Privacy and safety

An air-quality project mostly handles environmental data, so the risk profile is
low — but not zero, and "it is just sensor data" is not a policy.

## What this project collects

| Data | Where it lives | Personal? |
| --- | --- | --- |
| Simulated zone readings | Browser memory only | No |
| Chat messages to VayuBot | Sent to the configured model endpoint, not stored by this app | Potentially — users type free text |
| Node telemetry (designed) | Not collected yet; schema fixed at `node_id`, timestamp, location, readings | No, if `node_id` is not tied to a person |

There is no account system, no analytics, no cookie, no fingerprinting and no
third-party script beyond the map tiles and fonts.

## Rules this repository follows

1. **No credentials in the repository.** `.env` and `hardware/carbonmind_node/secrets.h`
   are git-ignored; only the templates are committed. The model key is read
   server-side and never shipped to the browser.
2. **No personal contact details published.** The README links a LinkedIn profile
   and an email address. No phone number, address or identity document appears in
   this repository or its history.
3. **No real people in demo data.** Zone values are generated; nothing is
   attributed to a named resident, official or organisation.
4. **No claim of authority.** VayuBot is labelled an assistant. It does not speak
   for a municipality and its answers are not regulatory advice.

## Chat data

Messages are forwarded to the configured inference endpoint to generate a reply.
That provider's retention policy applies once the text leaves this application —
a real deployment would need to state that in a user-facing notice, and should
avoid sending personal data in prompts. The system prompt contains only zone
names, numbers and status bands.

If a deployment adds accounts, the minimum additions are: a documented retention
period, deletion on request, and prompt logging disabled by default.

## Field safety

- Enclosures must be weatherproof and correctly earthed if mounted on metal
  structures; do not attach equipment to live street furniture without the
  utility's permission.
- The MQ-135 heater runs hot. Keep it away from flammable material and do not
  enclose it without ventilation.
- Verify sensor output voltage before connecting it to a 3.3 V ADC. Over-voltage
  damages the board and can be a fire risk on a breadboard left running.
- Rooftop installation requires safe access; this is not a task for a lone student
  with a ladder.

## Known gaps

- No rate limiting on `/api/chat`; a public deployment would need it to prevent
  cost abuse.
- `cors()` is open to any origin. Acceptable for local development, not for a
  public host.
- No integrity check on incoming telemetry (M2), so a node ID is currently
  trustable only by convention.
