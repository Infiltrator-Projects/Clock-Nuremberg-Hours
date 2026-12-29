# The Nuremberg Great Clock

`nuremberg-hours` projects the repository's 1488 Julian turning dates onto their Gregorian seasonal equivalents, nine days later at that epoch. It repeats the following 16 dates each year. Month and day stay fixed across leap years. The projection models a civic timetable. The separate local solar clock answers a different question.

| From | Day hours | Scheduled start | Scheduled end |
|---|---:|---:|---:|
| 16 January | 9 | 07:30 | 16:30 |
| 6 February | 10 | 07:00 | 17:00 |
| 23 February | 11 | 06:30 | 17:30 |
| 12 March | 12 | 06:00 | 18:00 |
| 28 March | 13 | 05:30 | 18:30 |
| 14 April | 14 | 05:00 | 19:00 |
| 2 May | 15 | 04:30 | 19:30 |
| 24 May | 16 | 04:00 | 20:00 |
| 20 July | 15 | 04:30 | 19:30 |
| 11 August | 14 | 05:00 | 19:00 |
| 29 August | 13 | 05:30 | 18:30 |
| 14 September | 12 | 06:00 | 18:00 |
| 1 October | 11 | 06:30 | 17:30 |
| 17 October | 10 | 07:00 | 17:00 |
| 5 November | 9 | 07:30 | 16:30 |
| 25 November | 8 | 08:00 | 16:00 |

## Solar scale

All table times are apparent solar time at 11.0767 degrees east. Add 240 seconds per degree east to UTC and apply the compact NOAA equation of time in seconds. Its fractional year uses the actual Gregorian year length. The user's location, civil offset and daylight saving have no effect. Inputs are signed 64-bit UTC microseconds and finite coordinate placeholders.

The scheduled day begins at `(24 − day hours) / 2` and ends that many hours before midnight. At the first instant of daytime the counter is zero with suffix `NUR-D`. At scheduled dusk it resets to zero with `NUR-N`. The seconds option adds the last field. Vertical mode separates each field and suffix with a newline.

## A night belongs to the evening that began it

From 15 to 16 January, dusk is 16:00 and the next start is 07:30. The night therefore lasts 15½ apparent hours. At 00:00 apparent solar time, eight hours of that night have elapsed. Using 16 January's later dusk to reconstruct the previous evening would discard 30 minutes. This revision keeps the actual scheduled start of the interval. It deliberately changes early-morning readings on turning dates. On ordinary dates the night lasts the complement of the scheduled day.

The convention preserves elapsed time through the 16 annual allocation changes. It does not establish exactly how a keeper adjusted any historical instrument.

## Timer

All day and night boundaries are on whole solar minutes. The timer looks for the first changed apparent second or minute on the caller's millisecond grid. The compact equation's harmonic derivative bounds drift below 0.0004 seconds per second. A two-millisecond margin for seconds and 26 milliseconds for minutes bracket the crossing. January transitions are split at the UTC year boundary to accommodate the change of the fractional-year denominator. The final supported timestamp clips the search. If there is no representable change, the callback fails without writing a delay.

[Original civic schedule](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Hours/blob/3d78c0a9332ba04ed2f5642bff26d35380148960/docs/GUIDE.json) · [NOAA solar equations](https://gml.noaa.gov/grad/solcalc/solareqns.PDF) · [Independent tests](../tests/reference.hpp)
