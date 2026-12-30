> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Historical Nuremberg Great Clock comparison

The original was the [published portable 1.0.18 package](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Hours/releases/tag/v1.0.18). The comparison used the stripped module from a local portable 1.0.19 package. The original archive matched its GitHub release digest.

## Timings

| Operation | C 1.0.18 (ns) | C++20 1.0.19 (ns) | Speedup |
|---|---:|---:|---:|
| format-coarse | 523.71 | 221.31 | 2.37× |
| format-fine | 543.93 | 161.56 | 3.37× |
| timer-coarse | 12513.05 | 469.03 | 26.68× |
| timer-fine | 8879.93 | 269.26 | 32.98× |

The [benchmark](../tests/benchmark.cpp) uses the same consumer interface for both modules, compares each output and timer before measuring, then alternates the order over nine 18,000-call batches. Entries are the median batch averages. The timing window begins at Unix microsecond 1718400123123456 with increments of 17,000,003 microseconds and coordinates 36.4° S, 145.4° E. It avoids deliberately changed behaviour. The separate correctness checks cover that behaviour.

Local x86-64 virtual host, Intel Xeon Platinum 8573C, GCC 14.2.0 for the candidate and harness. Wall-clock times vary with hardware and host load. These measurements cover callback cost. They do not predict desktop CPU or battery savings. The release runner can use a different compiler. [Raw ranges and hashes](../VALIDATION-RESULTS.json).

## Installed bytes

| Component | Original | Candidate |
|---|---:|---:|
| Clock module | 14,472 | 13,504 |
| Illustrated PDF | 5,350 | 9,134 |
| Total | 19,822 | 22,638 |

The portable module shrank by 968 bytes. The embedded illustration and font increase the total by 2,816 bytes. The old module imported libc and libm. The new one has no imported symbols or shared-library requirements.

## Behaviour

The 1800–2199 comparison covered 146,097 UTC midnights. All 3,200 backward and 3,200 forward allocation jumps disappeared. All 146,097 midday samples still matched the fixed schedule and remained independent of user location. The 50 non-empty undersized buffers altered in the original test remained unchanged. The extended suite also checks the microsecond immediately before and at each transition on turning dates.

## Reproduce

Extract the original Debian package with `dpkg-deb -x`. From the candidate source root, run `make benchmark BASELINE="/absolute/path/to/Historical Nuremberg Great Clock.so"`. The build target tests the new module before packaging. The timed calls use the same code after stripping. For direct packaged comparisons, run `build/benchmark` with the two extracted absolute module paths as arguments.
