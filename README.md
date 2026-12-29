# Traditional Armenian Calendar

InfiltratorOS calendar provider `armenian-traditional` · 1.0.15 · C++20

The traditional Armenian year has twelve 30-day months followed by five days of Aweleacʿ. Every year lasts exactly 365 days. Its beginning moves gradually through the seasons.

The provider converts an integer Julian day number into display fields and labels. It also locates a period start and moves by periods or years. Switching calendars leaves stored instants and event order unchanged.

## Build and test

Use Linux, GNU Make, GCC with C++20 support, Bash and binutils. A Git checkout uses the pinned Common submodule for interface headers and test utilities. A prepared source snapshot includes those inputs for offline work. No GLib, ICU or gettext runtime is required.

```sh
make -j2
make check
make sanitise
make deb
```

The portable amd64 package contains exactly two files.

- `/System/Resources/Calendars/Traditional Armenian Calendar.so`
- `/System/Resources/Documentation/Calendar-Armenian-Traditional.pdf`

The illustrated [reading guide](docs/GUIDE.pdf) gives examples. See the [date model](docs/MODEL.md), [implementation](docs/ARCHITECTURE.md), [validation](docs/VALIDATION.md), [packaging](docs/PACKAGING.md) and [source record](SOURCE.md).
