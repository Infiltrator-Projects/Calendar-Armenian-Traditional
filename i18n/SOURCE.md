# Embedded month and day names

The [source catalogues](https://github.com/Infiltrator-Projects/Calendar-Armenian-Traditional/tree/7889fa0191c10ef31ca3ab2b63eb42daafc1d4f2/i18n) originated with the provider’s extraction from Common 1.19.78. The current module owns the message data. The build reads the ten entries in LINGUAS and the ordered keys in names.txt.

Seven Armenian names had lost characters in each of ten source catalogues. The original runtime could still fall back to intact text. The new source, compiled names and PDF use the same spellings, including Hoṙi, Trē and Kʿałocʿ.

`tools/catalogue.cpp` accepts literal single-line UTF-8 message pairs. It rejects duplicate, missing, oversized and malformed labels. Repeated text and identical rows share storage. Only the generated lookup data enters the installed module.

All ten catalogues use the same thirteen transliterated names. The compiler merges them into one row. A build-time assertion prevents any future distinct translations from being ignored. The provider imports no host symbols.
