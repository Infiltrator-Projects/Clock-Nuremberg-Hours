// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cmath>
#include <chrono>
#include <numbers>
#include <bitset>
#include <string>
#include <cstdint>
using S=std::string;
using Time=std::int64_t;
struct Input { Time time; int offset; double north,east; bool fine,vertical; };
constexpr Time day=86400000000LL, second=1000000;
Time mod(Time t,Time unit) {return (t%unit+unit)%unit;}
Time floor_div(Time t,Time unit) {return t/unit-(t%unit<0);}
S pad(Time n,int width=2){
    auto t=std::to_string(n);
    while(int(t.size())<width) t.insert(t.begin(),'0');
    return t;
}
S hms(Time s,Input x) {
    const char sep=x.vertical?'\n':':';
    return pad(s/3600)+sep+pad(s/60%60)+(x.fine?sep+pad(s%60):"");
}
// UTC ordinal from the standard civil calendar, with long-double harmonics.
using Real=long double;
constexpr Real rad=std::numbers::pi_v<Real>/180;
struct Solar {Real equation,delta;};
Solar sun(Time days, Real fraction) {
    using namespace std::chrono;
    sys_days now{std::chrono::days{10957+mod(days-10957,146097)}};
    auto y=year_month_day(now).year();
    auto start=sys_days(y/January/1),end=sys_days((y+years{1})/January/1);
    Real g=360*rad*((now-start).count()+fraction-0.5L)/(end-start).count();
    auto c=[&](int n){return std::cos(g*n);};
    auto s=[&](int n){return std::sin(g*n);};
    return {229.18L*(75+1868*c(1)-32077*s(1)-14615*c(2)-40849*s(2))/1e6L,
            (6918-399912*c(1)+70257*s(1)-6758*c(2)+907*s(2)-2697*c(3)+1480*s(3))/1e6L};
}
Real cosine(Real latitude,Real altitude,Real delta) {
    auto a=std::sin(altitude*rad)-std::sin(latitude*rad)*std::sin(delta);
    auto b=std::cos(latitude*rad)*std::cos(delta);
    return std::abs(b)<1e-12L ? (a<0?-2:2) : a/b;
}
Real apparent(Input x,Real east) {
    const Real f=Real(mod(x.time,day))/day;
    return f*86400+east*240+60*sun(floor_div(x.time,day),f).equation;
}

S reading(Input x) {
    [[maybe_unused]] const S gap=x.vertical?"\n":" ",dot=x.vertical?"\n":" · ",sep=x.vertical?"\n":":";
    [[maybe_unused]] const Time local=mod(x.time%day+second*x.offset,day);
    auto turning=[](Time n){
        using namespace std::chrono;
        year_month_day date{sys_days{days{10957+mod(n-10957,146097)}}};
        int mmdd=int(unsigned(date.month())*100+unsigned(date.day()));
        constexpr int dates[]={116,206,223,312,328,414,502,524,720,811,829,914,1001,1017,1105,1125};
        int k=int(std::upper_bound(std::begin(dates),std::end(dates),mmdd)-std::begin(dates));
        return (4+0.5L*std::abs(k-8))*3600;
    };
    auto j=floor_div(x.time,day);
    Real phase=apparent(x,11.0767L);
    Real dawn=turning(j),dusk=86400-dawn;
    bool light=phase>=dawn && phase<dusk;
    Real start=phase<dawn ? -turning(j-1) : light?dawn:dusk;
    return hms(Time(phase-start),x)+gap+(light?"NUR-D":"NUR-N");
}
