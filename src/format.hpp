// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "clock.hpp"
#include <span>

namespace nuremberg {
constexpr void pair(char *p, unsigned value) noexcept
{
    p[0] = static_cast<char>('0'+value/10);
    p[1] = static_cast<char>('0'+value%10);
}

[[nodiscard]] inline bool write(Reading r, bool seconds, bool vertical,
                                std::span<char> out, std::size_t *length) noexcept
{
    const unsigned n = seconds ? 14 : 11;
    if (out.size() <= n) return false;
    const char sep = vertical ? '\n' : ':';
    auto *p = out.data();
    pair(p,r.second/3600);
    p[2]=sep;
    pair(p+3,r.second/60%60);
    if (seconds) { p[5]=sep; pair(p+6,r.second%60); }
    p[n-6]=vertical ? '\n' : ' ';
    p[n-5]='N'; p[n-4]='U'; p[n-3]='R'; p[n-2]='-';
    p[n-1]=r.daytime ? 'D' : 'N';
    p[n]='\0';
    if (length) *length=n;
    return true;
}
} // namespace nuremberg
