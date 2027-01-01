# Historical Nuremberg Great Clock

The Nuremberg Great Clock, Große Uhr, counted equal hours anew at the beginning of daytime and of night. The length of each part changed at particular dates. This reconstruction uses a repeating civic schedule at the city meridian. It is useful for interpreting records that mention a day or night hour.

The InfiltratorOS clock resource `nuremberg-hours` implements the rules in the [Historical Nuremberg Great Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=14) from page 14
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Historical Nuremberg Great Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The dates use the repository’s 1488 Julian schedule shifted nine days to Gregorian seasonal positions and repeated by month and day. This is a reconstruction. It does not identify every historical maintenance practice. Ignore user coordinates and the civil offset.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Historical Nuremberg Great.so` and `/System/Resources/Manuals/Clocks/Historical Nuremberg Great.pdf`. The package identifier remains `clock-nuremberg-hours`.
