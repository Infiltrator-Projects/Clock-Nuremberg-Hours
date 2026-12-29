# Provider design

A compile-time month and day table determines scheduled boundaries. Before dawn the counter uses the previous evening’s start. All boundaries fall on apparent solar minutes, so the timer can refine the next numerical boundary without constructing labels. The formatter checks capacity before its first write.

| Source | Responsibility |
|---|---|
| [provider.cpp](../src/provider.cpp) | Validate requests, expose the metadata and v1 C callbacks |
| [solar.hpp](../src/solar.hpp) | Signed UTC day decomposition, Gregorian cycle, trigonometry and solar correction |
| [clock.hpp](../src/clock.hpp) | Apply the clock model and calculate the next wake |
| [format.hpp](../src/format.hpp) | Calculate exact capacity and write the requested layout |
| [reference.hpp](../tests/reference.hpp) | Test-only host calendar and libm reference |

Each request carries its complete state. There is no heap, process-global mutable state, I/O or background worker in the provider. The dynamic symbol table is limited to the two names in [exports.map](../exports.map). The pinned Common archive is a build input. Stripping and packaging repeat the checks for undefined symbols, shared libraries and constructors.
