# Source record

The [previous repository](https://github.com/Infiltrator-Projects/Calendar-Armenian-Traditional/tree/7889fa0191c10ef31ca3ab2b63eb42daafc1d4f2) at `7889fa0191c10ef31ca3ab2b63eb42daafc1d4f2` supplies the public behaviour, package identity, licence, fixtures and translation inputs. This revision replaces the mixed C and C++ calendar engine with dedicated C++20 arithmetic and an adapter for the existing interface. The repository retains its upstream history.

Common stays pinned at `40229eeab44333eb49039826aca43e6e70e5259b`. The module compiles against four interface headers checked by `tools/headers.sha256`. Build and verification scripts use the existing shared tools. No calendar engine is linked from Common.

[Build inputs](SOURCE-MANIFEST.json) · [Translation data](i18n/SOURCE.md) · [Verification record](VALIDATION-RESULTS.json)
