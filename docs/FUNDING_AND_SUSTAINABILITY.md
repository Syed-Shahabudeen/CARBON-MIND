# Funding and sustainability

**Status: a plan, not a record.** Everything in the tables below is projected.
Money actually spent to date on hardware is about **Rs 2,000, self-funded**, for
one node on a breadboard.

## The ask

**Rs 1,00,000** to turn one prototype node into a small, calibrated field network
with a written evaluation.

## Budget — projected

| Line | Amount (Rs) | Basis | Assumption that could break it |
| --- | --- | --- | --- |
| 12 field nodes (core hardware) | 42,000 | 12 × 3,500 | Enclosure and mounting prices vary by site |
| Particulate sensors | 12,000 | 12 × 1,000 | PMS5003-class pricing; a better sensor doubles this |
| Cloud and connectivity | 12,000 | ~2,000/month × 6 | Free tiers could cover most of it |
| Installation and access | 10,000 | 12 sites, mixed rooftop and pole | Permission delays, not cost, are the real risk |
| Calibration and reference co-location | 14,000 | Labour, travel, reference access | Reference access may be free or unavailable |
| Documentation and publication | 10,000 | Writing, design, open-access fee | Fees can exceed this |
| Contingency | 10,000 | 10% | Sensor or board failure |
| **Total** | **1,00,000** | | |

Note the scope change from the original sketch: **12 nodes, not 20-25**, because
adding a particulate sensor and a calibration line to each node is the difference
between a demo and a measurement network. A smaller, calibrated network is worth
more than a larger uncalibrated one.

## What the money does not buy

- A city-wide network. Twelve nodes in one or two wards is a pilot.
- An impact claim. A 12-week trial can show that the network tracks a reference
  monitor; it cannot show that air quality improved.
- Staff. There is no salary line; the work is done by the authors.

## Sustainability after the grant

| Cost | Monthly (Rs, projected) | Approach |
| --- | --- | --- |
| Hosting and database | 0-2,000 | Stay on free tiers; the payload is tiny |
| Connectivity | 1,200-2,400 | Institution Wi-Fi where available; SIM only where not |
| Sensor replacement | ~500 amortised | MQ-135 and PM sensors degrade; budget replacement, do not pretend they last |
| Calibration re-runs | annual | Fold into a partner institution's existing co-location work |

The realistic sustainability answer is institutional hosting: a university
department or municipal body absorbing the small recurring cost, because the
project is not designed to generate revenue and should not pretend to.

## If funding does not arrive

The project stays useful as it is: an open console, an open firmware reference and
a documented method. The next step that costs nothing is Phase A of the
[validation plan](VALIDATION_PLAN.md) — burn-in, repeatability and a rail check on
the existing node. Publishing that result, including a negative one, is worth more
than another screenshot.
