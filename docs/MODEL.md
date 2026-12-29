# Traditional Armenian Calendar

The epoch is 1 Nawasard of year 1, equivalent to 11 July 552 in the Julian calendar, at Julian day number 1,922,868. This implementation extends the traditional wandering year through year zero. Later reforms and regional historical usage are outside its scope.

For a year `y`, period `m` and day `d`, the integer day number is `1922868 + 365 × (y − 1) + 30 × (m − 1) + d − 1`. Months 1–12 allow days 1–30. Period 13 allows days 1–5 and sets the special flag. In the reverse direction, floor division by 365 splits the elapsed days into whole years and a remainder in 0–364. A negative remainder in C++ requires reducing the quotient by one and adding 365 to the remainder.

| Julian day number | Calendar date |
| --- | --- |
| 1,922,867 | 5 Aweleacʿ 0 |
| 1,922,868 | 1 Nawasard 1 |
| 1,923,227 | 30 Hroticʿ 1 |
| 1,923,228 | 1 Aweleacʿ 1 |
| 1,923,233 | 1 Nawasard 2 |

The supported day numbers run from −9,223,372,036,852,852,647 to 9,223,372,036,854,775,806 inclusive. The first bound preserves representability of the complete year product. The last excludes the previous failure sentinel. The last year is partial, so encoding checks the offset before adding it.

Moving one period forward from 30 Hroticʿ gives 5 Aweleacʿ. Moving back gives 5 Hroticʿ because the previous navigation discarded the excess days.

A Julian day number here identifies a whole civil day supplied by the caller. The host is responsible for turning a local instant into that day. The provider performs no clock or time zone conversion.

The [previous model](https://github.com/Infiltrator-Projects/Calendar-Armenian-Traditional/blob/7889fa0191c10ef31ca3ab2b63eb42daafc1d4f2/docs/MODEL.md) and the original reference and accuracy fixtures define the compatibility baseline. See the [project chronology notes](https://github.com/Infiltrator-Projects/Calendar/blob/main/docs/MODELS.md).
