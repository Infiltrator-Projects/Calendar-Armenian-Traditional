// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <stdint.h>
#include <infiltratr/temporal_calendar.h>

namespace model {
using Date = InfiltratrTemporalCalendarFields;
inline constexpr char id[] = "armenian-traditional";
inline constexpr char name[] = "Traditional Armenian Calendar";
inline constexpr int periods = 13;

// Julian 552-07-11. Day zero of the wandering year is Nawasard 1.
// Day numbers are integers. No time zone or clock time enters this calculation.
inline constexpr int64_t epoch = 1922868;
// Preserve the original reversible domain. The first year must have a
// representable (year-1)*365. INT64_MAX was the old failure sentinel.
inline constexpr int64_t first_year = INT64_MIN / 365 + 1;
inline constexpr int64_t first = epoch + (first_year - 1) * 365;
inline constexpr int64_t last = INT64_MAX - 1;
inline constexpr int64_t last_year = (last - epoch) / 365 + 1;

constexpr bool decode(int64_t jdn, Date& out) noexcept {
    if (jdn < first || jdn > last) return false;
    const auto elapsed = jdn - epoch;
    // C++ truncates towards zero. Correct the quotient and remainder as
    // a pair, keeping the day within [0,364] even before the epoch.
    const int rem = static_cast<int>(elapsed % 365);
    const auto year = elapsed / 365 + 1 - (rem < 0);
    const int index = rem < 0 ? rem + 365 : rem;
    out = {year, index / 30 + 1, index % 30 + 1, 0, index >= 360};
    return true;
}

constexpr bool encode(int64_t year, int month, int day, int64_t& out) noexcept {
    if (year < first_year || year > last_year || month < 1 || month > 13 ||
        day < 1 || day > (month == 13 ? 5 : 30)) return false;
    const auto begin = epoch + (year - 1) * 365;
    const int offset = 30 * (month - 1) + day - 1;
    if (begin > last - offset) return false;
    out = begin + offset;
    return true;
}

constexpr bool shift_period(const Date& date, int32_t amount, int64_t& out) noexcept {
    // The day-number range bounds the serial to about 3.29e17 periods.
    const int64_t serial = date.year * periods + date.month - 1 + amount;
    const int rem = static_cast<int>(serial % periods);
    const auto year = serial / periods - (rem < 0);
    const int month = rem + (rem < 0 ? periods : 0) + 1;
    return encode(year, month, month == 13 && date.day > 5 ? 5 : date.day, out);
}

constexpr bool shift_year(const Date& date, int32_t amount, int64_t& out) noexcept {
    return encode(date.year + amount, date.month, date.day, out);
}
static_assert(first == -9223372036852852647LL);
} // namespace model
