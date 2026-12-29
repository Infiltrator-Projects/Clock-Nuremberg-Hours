# Validation for 1.0.19

The original 84 baseline and 80 accuracy cases are unchanged. Run `make check` for these fixtures, direct callbacks, consumer loading, small buffers, invalid arguments, eight concurrent callers and a focused model comparison. `make audit-authorities` adds the full independent calculation. `make sanitise` exercises a separate AddressSanitizer and UndefinedBehaviorSanitizer build.

The 1800–2199 comparison covered 146,097 UTC midnights. All 3,200 backward and 3,200 forward allocation jumps disappeared. All 146,097 midday samples still matched the fixed schedule and remained independent of user location. The 50 non-empty undersized buffers altered in the original test remained unchanged. The extended suite also checks the microsecond immediately before and at each transition on turning dates.

| Extended check | Count |
|---|---:|
| Label checks | 747,620 |
| Timer checks | 373,810 |
| Short buffer checks | 324 |
| Midnights | 146,097 |
| Allocation changes | 6,400 |

Counts describe a single full run. Contract checks use the module through its C entry points and the consumer API. The independent implementation uses host UTC conversion and library trigonometry. It shares no provider implementation headers.

The branch workflow builds both package profiles, runs the exact network installer in build-only mode, checks installed files and exercises package ownership changes in an isolated root. Published release qualification requires a separate successful run on main.

[Machine-readable measurements](../VALIDATION-RESULTS.json) · [Baseline comparison](COMPARISON.md)
