> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Implementation findings

The [previous version](https://github.com/Infiltrator-Projects/Calendar-Armenian-Traditional/tree/7889fa0191c10ef31ca3ab2b63eb42daafc1d4f2) carried a mixed-language engine, adapters and GLib formatting. Its deployed module needed GLib and libc. The new calendar uses dedicated integer arithmetic and caller-owned output. Both released date ranges and the public interface are preserved.

Seven Armenian names had lost characters in each of ten source catalogues. The original runtime could still fall back to intact text. The new source, compiled names and PDF use the same spellings, including Hoṙi, Trē and Kʿałocʿ.

The [model](MODEL.md) states the supported mathematical interpretation. The [tests](VALIDATION.md) establish conformance in the exercised cases. No historical authority or live desktop integration claim follows from these checks. The [previous audit](https://github.com/Infiltrator-Projects/Calendar-Armenian-Traditional/blob/7889fa0191c10ef31ca3ab2b63eb42daafc1d4f2/docs/FORENSIC-AUDIT.md) remains in Git history.
