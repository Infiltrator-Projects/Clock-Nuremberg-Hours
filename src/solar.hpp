// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include <cstdint>
#include <numbers>

// Private building blocks for the compact annual model. No host calendar,
// locale, time zone, external maths library or mutable cache is required.
namespace sky {
using Time = std::int64_t;
inline constexpr Time second = 1'000'000;
inline constexpr Time day = 86'400 * second;
inline constexpr double pi = std::numbers::pi;
struct Utc { Time days, phase; };
struct Date { unsigned index, length; }; // January 1 = 0

[[nodiscard]] constexpr Utc split(Time t) noexcept
{
    const auto r = t % day;
    return {t / day - (r < 0), r < 0 ? r + day : r};
}

// Day zero of each Gregorian 400-year cycle starts a sequence of three
// short centuries. Only the final century ends in a leap year.
[[nodiscard]] constexpr Date date(Time days) noexcept
{
    const auto r = (days + 719'162) % 146'097;
    const auto cycle = static_cast<unsigned>(r < 0 ? r + 146'097 : r);
    const auto century = cycle == 146'096 ? 3U : cycle / 36'524;
    const auto within = cycle - century * 36'524;
    const auto year4 = within % 1461;
    const auto year = year4 == 1460 ? 3U : year4 / 365;
    const bool leap = year == 3 && (within / 1461 < 24 || century == 3);
    return {year4 - 365 * year, leap ? 366U : 365U};
}

struct Pair { double sine, cosine; };

// Quarter turns. Arguments are in [-1,4]. Reduction keeps |x| <= pi/4.
// Alternating sine and cosine expansions through degrees 17 and 16.
// The next terms have magnitude below 3e-18 before rounding.
[[nodiscard]] constexpr Pair direction(double q) noexcept
{
    const int quadrant = static_cast<int>(q + (q < 0 ? -0.5 : 0.5));
    const double x = (q - quadrant) * (pi / 2);
    const double z = x * x;
    const double s = x * (1 + z * (-1.0/6 + z * (1.0/120 + z * (-1.0/5040 +
        z * (1.0/362880 + z * (-1.0/39916800 + z * (1.0/6227020800 +
        z * (-1.0/1307674368000 + z / 355687428096000.0))))))));
    const double c = 1 + z * (-1.0/2 + z * (1.0/24 + z * (-1.0/720 +
        z * (1.0/40320 + z * (-1.0/3628800 + z * (1.0/479001600 +
        z * (-1.0/87178291200 + z / 20922789888000.0)))))));
    switch (quadrant) {
        case 1: return {c,-s};
        case 2: return {-s,-c};
        case -1: case 3: return {-c,s};
        default: return {s,c};
    }
}

[[nodiscard]] constexpr Pair twice(Pair p) noexcept
{
    return {2 * p.sine * p.cosine, (p.cosine - p.sine) * (p.cosine + p.sine)};
}

[[nodiscard]] constexpr double equation_minutes(Pair p, Pair p2) noexcept
{
    return 229.18 * (0.000075 + 0.001868*p.cosine - 0.032077*p.sine
                   - 0.014615*p2.cosine - 0.040849*p2.sine);
}

static_assert(split(-1).phase == day - 1 && split(-1).days == -1);
static_assert(date(0).index == 0 && date(0).length == 365);
static_assert(date(-25567).length == 365 && date(10957).length == 366);
} // namespace sky
