> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Findings for 1.0.19

## Reproduced in 1.0.18

The former implementation recalculated the start of the current night at UTC midnight. On 16 January 2026 it stepped from 08:35:30 NUR-N to 08:05:30 NUR-N. On 20 July the step was forwards. Its direct formatter also modified the supplied buffer when capacity was insufficient, contrary to the documented failure contract.

## Resolution

A compile-time month and day table determines scheduled boundaries. Before dawn the counter uses the previous evening’s start. All boundaries fall on apparent solar minutes, so the timer can refine the next numerical boundary without constructing labels. The formatter checks capacity before its first write.

The 1800–2199 comparison covered 146,097 UTC midnights. All 3,200 backward and 3,200 forward allocation jumps disappeared. All 146,097 midday samples still matched the fixed schedule and remained independent of user location. The 50 non-empty undersized buffers altered in the original test remained unchanged. The extended suite also checks the microsecond immediately before and at each transition on turning dates.

## Limits

Counting from the preceding evening is an explicit interpretation. The resulting 30-minute difference before dawn on turning dates is deliberate. The guide records the projected timetable, without claiming an exact historical observation.

[Previous audit](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Hours/tree/3d78c0a9332ba04ed2f5642bff26d35380148960/docs/FORENSIC-AUDIT.md) · [Test method](VALIDATION.md) · [Measurements](COMPARISON.md)
