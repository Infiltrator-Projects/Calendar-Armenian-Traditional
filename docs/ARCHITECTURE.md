# Provider architecture

`src/model.hpp` owns this calendar’s arithmetic and range checks. The adapter in `src/provider.cpp` exports only the version 1 resource metadata and calendar provider entry points. Function tables and compiled text are immutable. No application state, file handle, heap allocation, or initialisation routine is required by the module.

The decoder establishes the valid domain before any subtraction. Navigation uses a signed serial period index and a floor quotient at year boundaries. It clamps the day to the destination period, then checks the finished date before committing a result. Navigation can lose excess days. Zero displacement preserves every representable input.

The formatter assembles a complete answer on the stack. A label occupies at most 64 UTF-8 bytes. The 96-byte scratch space allows a signed 64-bit year, day and punctuation. The caller must provide room for the final zero byte. On success the returned byte count excludes that terminator. Failures leave the caller’s buffers, lengths and fields unchanged.

All ten catalogues use the same thirteen transliterated names. The compiler merges them into one row. A build-time assertion prevents any future distinct translations from being ignored. The provider imports no host symbols.

`tools/verify.sh` checks the exported interface, import list and absence of required shared libraries. GCC uses stack protection with a private failure trap. The module is built without exceptions, RTTI or a C++ runtime link. Build and test executables run as ordinary hosted tools.
