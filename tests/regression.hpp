// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "04:45 NUR-N", 11},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "04:45 NUR-N", 11},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "04:45 NUR-N", 11},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "04\n45\nNUR-N", 11},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "04\n45\nNUR-N", 11},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "04\n45\nNUR-N", 11},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "04:45:23 NUR-N", 14},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "04:45:23 NUR-N", 14},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "04:45:23 NUR-N", 14},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "04\n45\n23\nNUR-N", 14},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "04\n45\n23\nNUR-N", 14},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "04\n45\n23\nNUR-N", 14},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "12:38 NUR-N", 11},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "12:38 NUR-N", 11},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "12:38 NUR-N", 11},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n38\nNUR-N", 11},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n38\nNUR-N", 11},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n38\nNUR-N", 11},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "12:38:36 NUR-N", 14},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "12:38:36 NUR-N", 14},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "12:38:36 NUR-N", 14},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n38\n36\nNUR-N", 14},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n38\n36\nNUR-N", 14},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n38\n36\nNUR-N", 14},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "08:41 NUR-N", 11},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "08:41 NUR-N", 11},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "08:41 NUR-N", 11},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n41\nNUR-N", 11},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n41\nNUR-N", 11},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n41\nNUR-N", 11},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "08:41:37 NUR-N", 14},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "08:41:37 NUR-N", 14},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "08:41:37 NUR-N", 14},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n41\n37\nNUR-N", 14},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n41\n37\nNUR-N", 14},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n41\n37\nNUR-N", 14},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "08:41 NUR-N", 11},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "08:41 NUR-N", 11},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "08:41 NUR-N", 11},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n41\nNUR-N", 11},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n41\nNUR-N", 11},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n41\nNUR-N", 11},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "08:41:37 NUR-N", 14},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "08:41:37 NUR-N", 14},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "08:41:37 NUR-N", 14},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n41\n37\nNUR-N", 14},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n41\n37\nNUR-N", 14},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n41\n37\nNUR-N", 14},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "04:41 NUR-D", 11},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "04:41 NUR-D", 11},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "04:41 NUR-D", 11},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "04\n41\nNUR-D", 11},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "04\n41\nNUR-D", 11},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "04\n41\nNUR-D", 11},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "04:41:24 NUR-D", 14},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "04:41:24 NUR-D", 14},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "04:41:24 NUR-D", 14},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "04\n41\n24\nNUR-D", 14},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "04\n41\n24\nNUR-D", 14},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "04\n41\n24\nNUR-D", 14},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "06:00 NUR-D", 11},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "06:00 NUR-D", 11},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "06:00 NUR-D", 11},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "06\n00\nNUR-D", 11},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "06\n00\nNUR-D", 11},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "06\n00\nNUR-D", 11},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "06:00:29 NUR-D", 14},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "06:00:29 NUR-D", 14},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "06:00:29 NUR-D", 14},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "06\n00\n29\nNUR-D", 14},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "06\n00\n29\nNUR-D", 14},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "06\n00\n29\nNUR-D", 14},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "05:16 NUR-D", 11},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "05\n16\nNUR-D", 11},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "05:16:20 NUR-D", 14},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "05\n16\n20\nNUR-D", 14},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "00:13 NUR-D", 11},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "00\n13\nNUR-D", 11},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "00:13:55 NUR-D", 14},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "00\n13\n55\nNUR-D", 14},
        {{-1404601749546339LL, 19800, 90, 180, false, false}, nullptr, 512, true, "05:32 NUR-N", 11},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "05\n32\nNUR-N", 11},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "05:32:11 NUR-N", 14},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "05\n32\n11\nNUR-N", 14},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "01:44 NUR-D", 11},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "01\n44\nNUR-D", 11},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "01:44:30 NUR-D", 14},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "01\n44\n30\nNUR-D", 14},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "08:37 NUR-D", 11},
        {{13348279834277LL, 50400, 65, 20, false, true}, nullptr, 512, true, "08\n37\nNUR-D", 11},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "08:37:43 NUR-D", 14},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "08\n37\n43\nNUR-D", 14},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "03:01 NUR-D", 11},
        {{806048594475515LL, 50400, -90, -180, false, true}, nullptr, 512, true, "03\n01\nNUR-D", 11},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "03:01:28 NUR-D", 14},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "03\n01\n28\nNUR-D", 14},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "06:59 NUR-D", 11},
        {{938781296789123LL, INT32_MAX, 0, 0, false, true}, nullptr, 512, true, "06\n59\nNUR-D", 11},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "06:59:43 NUR-D", 14},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "06\n59\n43\nNUR-D", 14},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "07:48 NUR-D", 11},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "07\n48\nNUR-D", 11},
        {{967811696789123LL, 0, -65, -20, true, false}, nullptr, 512, true, "07:48:59 NUR-D", 14},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "07\n48\n59\nNUR-D", 14},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "08:17 NUR-D", 11},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "08\n17\nNUR-D", 11},
        {{999002096789123LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "08:17:37 NUR-D", 14},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "08\n17\n37\nNUR-D", 14},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "01:55 NUR-N", 11},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "01\n55\nNUR-N", 11},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, false}, nullptr, 512, true, "01:55:16 NUR-N", 14},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "01\n55\n16\nNUR-N", 14},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "07:45 NUR-D", 11},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "07\n45\nNUR-D", 11},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, false}, nullptr, 512, true, "07:45:07 NUR-D", 14},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "07\n45\n07\nNUR-D", 14},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "07:43 NUR-D", 11},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "07\n43\nNUR-D", 11},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "07:43:36 NUR-D", 14},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, true}, nullptr, 512, true, "07\n43\n36\nNUR-D", 14},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "06:36 NUR-D", 11},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "06\n36\nNUR-D", 11},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "06:36:11 NUR-D", 14},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, true}, nullptr, 512, true, "06\n36\n11\nNUR-D", 14},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "05:36 NUR-D", 11},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "05\n36\nNUR-D", 11},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "05:36:05 NUR-D", 14},
        {{1833021296789123LL, 0, -90, -180, true, true}, nullptr, 512, true, "05\n36\n05\nNUR-D", 14},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "02:30 NUR-N", 11},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "02\n30\nNUR-N", 11},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "02:30:02 NUR-N", 14},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "02\n30\n02\nNUR-N", 14},
        {{2532083696789123LL, 50400, -65, -20, false, false}, nullptr, 512, true, "07:43 NUR-D", 11},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "07\n43\nNUR-D", 11},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "07:43:36 NUR-D", 14},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "07\n43\n36\nNUR-D", 14},
        {{2671611918726149LL, 3600, 35, 135, false, false}, nullptr, 512, true, "05:38 NUR-D", 11},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "05\n38\nNUR-D", 11},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "05:38:16 NUR-D", 14},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "05\n38\n16\nNUR-D", 14},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "01:20 NUR-D", 11},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "01\n20\nNUR-D", 11},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "01:20:58 NUR-D", 14},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "01\n20\n58\nNUR-D", 14},
        {{4074714011293492LL, 0, 90, 180, false, false}, nullptr, 512, true, "08:30 NUR-N", 11},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "08\n30\nNUR-N", 11},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "08:30:14 NUR-N", 14},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "08\n30\n14\nNUR-N", 14},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "05:36 NUR-D", 11},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, true}, nullptr, 512, true, "05\n36\nNUR-D", 11},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "05:36:50 NUR-D", 14},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "05\n36\n50\nNUR-D", 14},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 36248},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 236},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, false, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, false, 123456789},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 22356},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 349},
        {{0, 39600, -36.4, 145.4, false, false}, true, 22356},
        {{0, 39600, -36.4, 145.4, true, false}, true, 349},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 35854},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 843},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 30898},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 899},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        reject(p,{0,0,x,0,false,false});
        reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    auto sample=[&](I u,double y=0,double z=0) {
        for(bool fine:{false,true}) {
            Input x{u,0,y,z,fine,false};
            expect(p,x);
            x.vertical=true;
            expect(p,x);
            uint32_t ms=773;
            if(p->next_tick(p,u,0,fine,y,z,&ms)) {
                REQUIRE(ms>0 && u<=INT64_MAX-1000*I(ms));
                transition(p,{u,0,y,z,fine,false});
            } else {
                REQUIRE(ms==773 && u>INT64_MAX-61000000);
                auto b=reading(x);
                for(int k=1;k<=(INT64_MAX-u)/1000;k++) {
                    x.time=u+1000*k;
                    REQUIRE(reading(x)==b);
                }
            }
        }
    };
    for(I u:std::array<I,8>{INT64_MIN,INT64_MIN+1,-1,0,INT64_MAX-30000000,INT64_MAX-500000,INT64_MAX-1,INT64_MAX}) sample(u);
    auto morning=[](I t){return reading({t,0,0,0,true,false}).ends_with("NUR-D");};
    for(int run=0;run<=int(extended);++run) {
        int changes=0;
        for(int i=0;i<(run?146097:1461);++i) {
            I t=(run?-5364662400000000LL:epoch)+i*day;
            for(I u:{t-1,t}) {
                REQUIRE(!morning(u));
                expect(p,{u,0,0,0,true,false});
            }
            sample(t+day/2+123456,89.9,-178);
            auto d=std::chrono::year_month_day(std::chrono::sys_days{std::chrono::days{t/::day}});
            int md=int(unsigned(d.month())*100+unsigned(d.day()));
            constexpr int shifts[]={116,206,223,312,328,414,502,524,720,811,829,914,1001,1017,1105,1125};
            bool changed=std::binary_search(std::begin(shifts),std::end(shifts),md);
            changes+=changed;
            if(!changed && md!=101) continue;
            sample(t-100000);sample(t+hour);
            for(I left:{t,t+day/2}) {
                I right=left+day/2;
                bool light=morning(left);
                while(right-left>1){
                    I mid=left+(right-left)/2;
                    (morning(mid)==light?left:right)=mid;
                }
                REQUIRE(morning(right)!=light);
                sample(left); sample(right);
            }
        }
        REQUIRE(changes==(run?6400:64));
    }

}
