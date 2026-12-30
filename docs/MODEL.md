# Traditional Armenian Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The traditional Armenian era is anchored at Julian 11 July 552. Its first month is Nawasard. Aweleacʿ collects the additional days after Hroticʿ. The familiar month names can also occur in systems with later reforms, so identify the intended era and intercalation practice before interpreting a record.

Epoch E is day 1922868, the first day of year 1 on the underlying count. There are exactly five epagomenal days. Every year is 365 days. Use A(Y)=E+365(Y−1). For inversion take Y=1+floor((J−E)/365). This wandering cycle shifts against the seasons by roughly a day in four years.

Form twelve 30-day months and a thirteenth short period. The offset of a valid date is 30(M−1)+D−1. For decoding, find A(Y)≤J<A(Y+1) then divide J−A(Y) by 30. Add one to quotient and remainder to obtain month and day. Use signed years. Set special for all of period 13.
