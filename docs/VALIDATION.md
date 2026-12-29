# Validation

`make check` loads the compiled module, verifies both ABI entry points and runs 84 original regression cases and 116 model cases. The original vectors and their encoded arguments are unchanged. The separate C++ test enumerates 146,000 consecutive days across years −199 to 200 using explicit month lengths. It checks field values, special flags, period starts, inverse conversion and both directions of period and year navigation.

A separate wide-integer calculation and binary search locate 740 dates at each end of the domain. Tests exercise the adjacent invalid dates, extreme signed displacements, null arguments and unchanged outputs on failure. There are 3,821 pairs of exact and one-byte-short text buffers across boundary years, language catalogues and aliases. The catalogue tests verify rendering against source text. They cannot certify linguistic quality.

`make sanitise` instruments a separate build with AddressSanitizer and UndefinedBehaviorSanitizer. The packaged module is also checked after stripping. See [recorded results](../VALIDATION-RESULTS.json).

## Comparing with an earlier module

```sh
make benchmark BASELINE="/absolute/path/to/Traditional Armenian Calendar.so"
```

Each case warms up both providers, alternates order for eleven rounds of 80,000 calls per version and compares result checksums. The median time is reported in nanoseconds per call. The benchmarks step through a range of 146,097 Julian day numbers. The standalone benchmark also accepts two explicit module paths for comparing stripped packages. The results measure provider calls on one machine. UI responsiveness depends on the host.
