# Islamic Umm al-Qura Calendar

Umm al-Qura is a published Saudi calendar. Its criteria and issued tables have changed. In current-era discussion both conjunction relative to sunset and moonset relative to sunset at Mecca matter. A modern visibility rule cannot reconstruct every earlier issued month. This edition freezes month starts for deterministic conversion.

The InfiltratorOS calendar resource `islamic-umalqura` implements the [Islamic Umm al-Qura Calendar reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Islamic Umm al-Qura Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

AH 1343–1500 uses HijriDate 2.7.0 month starts. Its reduced day numbers require addition of 2400000. The outer bands use the project projection, independently reconstructed from ICU month bits with the explicit join at 1343. The archived reference-policy investigation predates this change. Do not present the entire range as observed or as an undertaking about future official dates.
