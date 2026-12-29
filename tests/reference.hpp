// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Independent oracle. Gregorian conversions and trigonometry use the
// host's standard library in the test executable only.
#include <cmath>
#include <ctime>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numbers>
#include <string>
#include <optional>

namespace ref {
using Time = std::int64_t;
inline constexpr Time day = 86'400'000'000;
inline constexpr Time second = 1'000'000;
inline constexpr Time epoch = 1704067200000000LL; // 1 January 2024
inline constexpr double pi = std::numbers::pi;

struct Solar {
    std::tm date{};
    double gamma;
    double minutes;
    double utc;
    explicit Solar(Time t)
    {
        const std::time_t s = t/second - (t%second < 0);
        if (!gmtime_r(&s,&date)) std::abort();
        const int y = date.tm_year+1900;
        const int days = 365 + (y%4==0 && (y%100!=0 || y%400==0));
        const auto f = (t%second + second)%second;
        utc = date.tm_hour*3600 + date.tm_min*60 + date.tm_sec + f/1e6;
        gamma = 2*pi*(date.tm_yday + (utc-43200)/86400) / days;
        minutes = 229.18*(0.000075+0.001868*std::cos(gamma)-0.032077*std::sin(gamma)
                         -0.014615*std::cos(2*gamma)-0.040849*std::sin(2*gamma));
    }
};
inline constexpr auto id = "nuremberg-hours";
inline constexpr auto name = "Historical Nuremberg Great Clock";
inline constexpr bool location = false;
inline constexpr Time first = INT64_MIN, last = INT64_MAX;

// One-based ordinals from the original guide. The production table uses
// calendar dates, so these independent encodings catch leap-day mistakes.
inline int allocation(const std::tm &date,int offset)
{
    constexpr int thresholds[] = {16,37,54,71,87,104,122,144,201,223,241,257,274,290,309,329};
    const int y=date.tm_year+1900;
    const bool leap = y%4==0 && (y%100!=0 || y%400==0);
    int count=8;
    for (int day_of_year:thresholds) {
        if (date.tm_yday+1+offset < day_of_year+(leap&&day_of_year>=71)) break;
        count += day_of_year<=144 ? 1 : -1;
    }
    return count;
}

struct Value {
    int elapsed;
    bool daylight;
    explicit Value(Time t,double=0,double=0)
    {
        const Solar sun(t);
        const int phase=static_cast<int>(sun.utc+11.0767*240+sun.minutes*60);
        const int start=(24-allocation(sun.date,0))*1800;
        const int end=86400-start;
        daylight=phase>=start && phase<end;
        if (daylight) elapsed=phase-start;
        else if (phase>=end) elapsed=phase-end;
        else elapsed=phase+(24-allocation(sun.date,-1))*1800;
    }

    int key(bool fine) const { return (daylight?86400:0)+elapsed/(fine?1:60); }

    std::string display(bool fine, bool vertical) const
    {
        char text[64]{};
        const char sep = vertical?'\n':':';
        std::snprintf(text,sizeof text,"%02d%c%02d%c%02d",elapsed/3600,sep,elapsed/60%60,sep,elapsed%60);
        if (!fine) text[5]=0;
        return std::string(text)+(vertical?"\n":" ")+(daylight?"NUR-D":"NUR-N");
    }
};
} // namespace ref
