# Traditional Armenian Calendar

The traditional Armenian era is anchored at Julian 11 July 552. Its first month is Nawasard. Aweleacʿ collects the additional days after Hroticʿ. The familiar month names can also occur in systems with later reforms, so identify the intended era and intercalation practice before interpreting a record.

The InfiltratorOS calendar resource `armenian-traditional` implements the rules in the [Traditional Armenian Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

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

The portable resource is `build/Traditional Armenian Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

No fixed-season reform is introduced. The mathematical continuation uses zero and negative years. The signed day range is asymmetric because the epoch must be subtracted without overflow.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/Traditional Armenian.so` and `/System/Resources/Manuals/Calendars/Traditional Armenian.pdf`. The package identifier remains `calendar-armenian-traditional`.
