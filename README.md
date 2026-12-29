# Historical Nuremberg Great Clock

Count scheduled day and night hours on the historical Nuremberg Great Clock. The fixed city longitude and 16 annual turning dates govern the display.

On a 16-hour day, noon reads **08:00 NUR-D** and the counter resets to **00:00 NUR-N** at 20:00 apparent solar time. The night keeps its original start when the next day has a different allocation. Civil offsets and user coordinates leave this fixed-city clock unchanged.

[Illustrated guide](docs/GUIDE.pdf) · [How it works](docs/MODEL.md) · [Comparison with 1.0.18](docs/COMPARISON.md) · [Releases](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Hours/releases)

## Compatibility

| Item | Value |
|---|---|
| Stable ID | `nuremberg-hours` |
| Interface | Infiltratr temporal clock provider v1, two C entry points |
| Installed module | `/System/Resources/Clocks/Historical Nuremberg Great Clock.so` |
| Installed manual | `/System/Resources/Documentation/Clock-Nuremberg-Hours.pdf` |
| Runtime dependencies | None |
| Language | C++20 |

## Build and test

Use Linux with Git, GCC and G++, Make, binutils, Bash and Debian packaging tools. Initialise the pinned Common submodule for the ABI, build utilities and independent consumer tests.

```sh
git submodule update --init -- common
make -j4
make check
make audit-authorities
make sanitise
```

The default output is `build/Historical Nuremberg Great Clock.so`. The original 164 fixtures remain unchanged. The [extended tests](docs/VALIDATION.md) compare the installed interface with a separate calculation. A reference comparison checks the documented model, with the [historical and numerical limits](docs/FORENSIC-AUDIT.md) shown separately.

## Packages

`make release` creates a portable amd64 Debian package and an exact-source native installer in an empty `dist/`. The installer builds for the local CPU, trains a two-pass profile and installs through the package manager. To build into a folder without installing, use the following command with the matching installer.

```sh
bash clock-nuremberg-hours-1.0.19-native-installer.run --profile aggressive --build-only --output ./packages
```

The native version has a `+native1` suffix. Both packages own only the two files listed above and support transfer from `infiltrator-calendar-resources`. [Packaging and ownership tests](docs/PACKAGING.md) cover the system worker, upgrade and removal.

The pinned Common renderer creates the manual from [GUIDE.json](docs/GUIDE.json). The [vector illustration](docs/ILLUSTRATION.svg) shows the daytime and night-time intervals on a sixteen-hour day. Both packages verify the reviewed PDF byte for byte.

[Documentation index](docs/README.md) · [Source and provenance](SOURCE.md) · [GPL-3.0-or-later](LICENSE)
