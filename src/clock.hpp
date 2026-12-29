// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "solar.hpp"

namespace nuremberg {
using sky::Time;
inline constexpr Time hour = 3600 * sky::second;
inline constexpr Time half_hour = hour / 2;
inline constexpr long double east = 11.0767L;

struct TurningDay { unsigned month, day, hours; };
// Project the documented 1488 civic dates onto Gregorian month and day.
// The dates are already shifted by the nine days for that historical year.
inline constexpr TurningDay schedule[]{
    {1,16,9}, {2,6,10}, {2,23,11}, {3,12,12},
    {3,28,13}, {4,14,14}, {5,2,15}, {5,24,16},
    {7,20,15}, {8,11,14}, {8,29,13}, {9,14,12},
    {10,1,11}, {10,17,10}, {11,5,9}, {11,25,8}
};

struct Table {
    struct Entry { unsigned short index, hours; } rows[16]{};
    consteval Table()
    {
        constexpr unsigned start[]{0,31,59,90,120,151,181,212,243,273,304,334};
        for (unsigned i = 0; i != 16; ++i) {
            const auto row = schedule[i];
            rows[i] = {static_cast<unsigned short>(start[row.month-1] + row.day - 1),
                       static_cast<unsigned short>(row.hours)};
        }
    }
};
inline constexpr Table table{};

// Use a common-year day number. February 29 shares the February 28 rule.
[[nodiscard]] constexpr Time day_begin(int index, bool previous) noexcept
{
    const int idx = index - previous;
    // For January 1 the previous date uses the winter allocation too.
    unsigned length = 8;
    for (const auto &row : table.rows) {
        if (idx < row.index) break;
        length = row.hours;
    }
    return (24-length)*half_hour;
}

struct Sun {
    Time apparent; // elapsed from UTC date's apparent midnight, may exceed 24h
    int index;
    unsigned january;
};

[[nodiscard, gnu::noinline]] inline Sun solar_time(Time us) noexcept
{
    const auto utc = sky::split(us);
    const auto date = sky::date(utc.days);
    const auto p = sky::direction(4*(date.index +
                        (static_cast<double>(utc.phase)/sky::day - 0.5))/date.length);
    const auto eq = sky::equation_minutes(p,sky::twice(p));
    // The meridian correction exceeds the largest negative seasonal term.
    // Keeping 24:xx unwrapped assigns it to the evening that began this night.
    const auto phase = utc.phase + east*240'000'000 + eq*60'000'000.0L;
    const auto remaining = sky::day-utc.phase;
    const bool near_january = date.index+1==date.length && remaining<=61*sky::second;
    const int index = static_cast<int>(date.index) - (date.length==366 && date.index>=59);
    return {static_cast<Time>(phase),index,
            near_january ? static_cast<unsigned>((remaining+999)/1000) : 0U};
}

struct Reading { unsigned second; bool daytime; };
[[nodiscard]] inline Reading read(Time us) noexcept
{
    const auto sun = solar_time(us);
    const Time dawn = day_begin(sun.index,false);
    const Time dusk = sky::day - dawn;
    const Time phase = sun.apparent;
    const bool daylight = phase >= dawn && phase < dusk;
    // Pre-dawn counts from yesterday's dusk. A new allocation changes
    // today's scheduled dawn and dusk without rewriting last evening.
    const Time start = phase < dawn ? -day_begin(sun.index,true) : daylight ? dawn : dusk;
    return {static_cast<unsigned>((phase - start) / sky::second),daylight};
}

[[nodiscard]] inline bool changed(Time us, Time unit, Time bucket, unsigned offset) noexcept
{
    return solar_time(us+offset*Time{1000}).apparent % sky::day / unit != bucket;
}

[[nodiscard]] inline unsigned first_change(Time us, Time unit, Time bucket,
                                          unsigned lo, unsigned hi) noexcept
{
    while (hi-lo>1) {
        const unsigned mid=lo+(hi-lo)/2;
        if (changed(us,unit,bucket,mid)) hi=mid;
        else lo=mid;
    }
    return hi;
}

// All scheduled boundaries fall on whole apparent minutes. Consequently
// crossing a displayed second/minute always changes the label, even if
// its numeric counter resets and its day/night suffix changes with it.
[[nodiscard]] inline bool tick(Time us, bool fine, std::uint32_t &ms) noexcept
{
    const Time unit = fine ? sky::second : 60*sky::second;
    const unsigned window = fine ? 2000 : 61000;
    const auto limit = us > INT64_MAX - window*Time{1000}
        ? static_cast<unsigned>((INT64_MAX-us)/1000) : window;
    if (!limit) return false;
    const auto now = solar_time(us);
    const auto bucket = now.apparent % sky::day / unit;
    // Leap year changes introduce a small discontinuity in the solar
    // approximation. Bound each continuous interval separately.
    const auto edge = now.january;
    if (edge && edge <= limit) {
        const auto jan = static_cast<unsigned>(edge);
        if (jan>1 && changed(us,unit,bucket,jan-1))
            ms=first_change(us,unit,bucket,0,jan-1);
        else if (changed(us,unit,bucket,jan)) ms=jan;
        else if (jan<limit && changed(us,unit,bucket,limit))
            ms=first_change(us,unit,bucket,jan,limit);
        else return false;
        return true;
    }
    // The harmonic derivative bound is <0.0004 s/s. Over 61 seconds
    // the boundary moves by <24.4 ms. Include one millisecond of rounding.
    const auto predicted = static_cast<unsigned>((unit - now.apparent % unit) / 1000);
    const auto margin = fine ? 2U : 26U;
    const auto lo = predicted > margin ? predicted - margin : 0;
    const auto hi = predicted+margin < limit ? predicted+margin : limit;
    if (hi <= lo || (hi == limit && !changed(us,unit,bucket,hi))) return false;
    ms=first_change(us,unit,bucket,lo,hi);
    return true;
}

static_assert(day_begin(15,true)==8*hour);
static_assert(day_begin(15,false)==15*half_hour);
static_assert(day_begin(69,false)==13*half_hour);
static_assert(day_begin(70,false)==6*hour);
} // namespace nuremberg
