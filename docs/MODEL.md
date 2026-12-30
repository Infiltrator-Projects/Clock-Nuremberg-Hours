# Historical Nuremberg Great Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The Nuremberg Great Clock, Große Uhr, counted equal hours anew at the beginning of daytime and of night. The length of each part changed at particular dates. This reconstruction uses a repeating civic schedule at the city meridian. It is useful for interpreting records that mention a day or night hour.

Use apparent solar time at 11.0767° east. Select the scheduled whole daytime hours L from the month-day table. Use 8 before the first entry, then the last entry whose date has arrived. The first date admitting a new length uses the new dawn. Let a=1800(24−L), b=86400−a. Day lasts from a to b. During day subtract a from the phase. From dusk subtract b. Before dawn add yesterday’s a to the phase. Yesterday matters at every change. Count complete sexagesimal units.
