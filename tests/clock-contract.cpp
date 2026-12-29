// SPDX-License-Identifier: GPL-3.0-or-later
// Black-box tests for the actual loadable clock. The reference does not
// include any production source, and the test host can use libc and libm.
#include "reference.hpp"
#include <infiltratr/temporal_clock_resource.h>
#include <array>
#include <atomic>
#include <cstring>
#include <dlfcn.h>
#include <memory>
#include <thread>
#include <vector>

namespace {
using ref::Time;
using ref::second;
using ref::day;
using Module=InfiltratrTemporalClockModule;
using Provider=InfiltratrTemporalClockProvider;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"line %d failed %s\n", __LINE__,#x); std::exit(1); } } while (false)

struct Test {
    const Module *m;
    const Provider *p;
    unsigned labels{}, timers{}, buffers{}, regressions{};

    bool matches(Time t,double lat,double lon,bool fine,bool vertical,
                 const std::string &expected,int offset=39600) const
    {
        char b[96]{};
        std::size_t n=SIZE_MAX;
        return infiltratr_temporal_clock_format(m,vertical?"hi_IN":"en_AU",t,offset,
                   fine,vertical,lat,lon,b,sizeof b,&n)
               && n==expected.size() && b[n]=='\0' && b==expected;
    }

    void check_labels(Time t,double lat,double lon,const ref::Value &v)
    {
        for (bool fine:{false,true}) for (bool vertical:{false,true}) {
            const auto expected=v.display(fine,vertical);
            if (!matches(t,lat,lon,fine,vertical,expected,vertical?-43200:39600)) {
                std::fprintf(stderr,"At %lld (%.8f, %.8f), expected %s\n",
                    static_cast<long long>(t),lat,lon,expected.c_str());
                std::exit(1);
            }
            ++labels;
        }
    }

    void storage(Time t,double lat,double lon)
    {
        const ref::Value v(t,lat,lon);
        for (bool fine:{false,true}) for (bool vertical:{false,true}) {
            const auto expected=v.display(fine,vertical);
            for (std::size_t cap=0; cap<=expected.size()+1; ++cap) for (bool direct:{false,true}) {
                std::array<char,96> b;
                b.fill('X');
                const auto original=b;
                std::size_t n=777;
                const bool ok=direct
                  ? p->format(p,nullptr,t,0,fine,vertical,lat,lon,b.data(),cap,&n)
                  : infiltratr_temporal_clock_format(m,nullptr,t,0,fine,vertical,lat,lon,b.data(),cap,&n);
                if (cap<=expected.size()) {
                    CHECK(!ok && n==777 && b==original);
                    ++buffers;
                } else {
                    CHECK(ok && n==expected.size() && expected==b.data());
                    CHECK(!std::memcmp(b.data()+cap,original.data()+cap,b.size()-cap));
                }
            }
        }
    }

    void basic()
    {
        const auto *info=infiltratr_temporal_clock_module_metadata(m);
        CHECK(info && !std::strcmp(info->id,ref::id) && !std::strcmp(info->name,ref::name));
        CHECK(info->supports_seconds==!ref::location && info->requires_latitude==ref::location);
        CHECK(info->requires_longitude==ref::location && p && !std::strcmp(p->clock_id,ref::id));
        storage(0,0,0); storage(ref::epoch,90,0); storage(-1,-36.4,145.4);
        char b[96]="untouched";
        std::size_t n=888;
        std::uint32_t ms=777;
        CHECK(!p->format(p,nullptr,0,0,false,false,0,0,nullptr,32,&n));
        CHECK(!p->next_tick(p,0,0,false,0,0,nullptr));
        CHECK(!p->next_tick(nullptr,0,0,false,0,0,&ms));
        CHECK(!p->format(nullptr,nullptr,0,0,false,false,0,0,b,sizeof b,&n));
        CHECK(!p->format(p,nullptr,0,0,false,false,NAN,0,b,sizeof b,&n));
        CHECK(!p->next_tick(p,0,0,false,0,INFINITY,&ms));
        CHECK(!p->next_tick(p,ref::last,0,true,0,0,&ms));
        CHECK(ms==777 && n==888 && !std::strcmp(b,"untouched"));
        CHECK(p->format(p,nullptr,0,0,false,false,0,0,b,sizeof b,nullptr));
        CHECK(ref::Value(0,0,0).display(false,false)==b);
        std::atomic<bool> good{true};
        std::vector<std::thread> workers;
        for (int i=0;i<8;i++) workers.emplace_back([&,i]{
            const auto t=ref::epoch+(i-4)*day;
            const double lon=45*i-180;
            const auto text=ref::Value(t,35,lon).display(i&1,i&2);
            std::uint32_t want=0;
            if (!p->next_tick(p,t,0,i&1,35,lon,&want)) good=false;
            for (int k=0;k<4096;++k) {
                std::uint32_t delay=0;
                if (!matches(t,35,lon,i&1,i&2,text,k) ||
                    !p->next_tick(p,t,k,i&1,35,lon,&delay) || delay!=want) good=false;
            }
        });
        for (auto &worker:workers) worker.join();
        CHECK(good);
    }
    void sample(Time t,double lat=0,double lon=0)
    {
        const ref::Value v(t);
        check_labels(t,lat,lon,v);
        for (bool fine:{false,true}) {
            std::uint32_t ms=777;
            const bool ok=infiltratr_temporal_clock_next_tick(m,t,0,fine,lat,lon,&ms);
            const auto cap=fine ? 2000 : 61000;
            if (!ok) {
                CHECK(ms==777 && t>INT64_MAX-cap*Time{1000});
                const auto bound=(INT64_MAX-t)/1000;
                CHECK(ref::Value(t+bound*1000).key(fine)==v.key(fine));
            } else {
                CHECK(ms>=1 && ms<=static_cast<unsigned>(cap));
                const Time delta=ms*Time{1000};
                CHECK(t<=INT64_MAX-delta);
                CHECK(ref::Value(t+delta-1000).key(fine)==v.key(fine));
                CHECK(ref::Value(t+delta).key(fine)!=v.key(fine));
            }
            ++timers;
        }
    }

    void model(bool full)
    {
        for (Time t:{INT64_MIN,INT64_MIN+1,Time{-1},Time{0},INT64_MAX-Time{30000000},
                     INT64_MAX-Time{500000},INT64_MAX-1,INT64_MAX}) sample(t);
        constexpr Time origin=-5364662400000000LL; // 1800-01-01 UTC
        const int count=full ? 146097 : 1461;
        unsigned changes=0;
        for (int i=0;i<count;++i) {
            const auto t=(full ? origin : ref::epoch)+i*day;
            const auto date=ref::Solar(t).date;
            const bool changed=ref::allocation(date,0)!=ref::allocation(date,-1);
            if (changed) ++changes;
            const ref::Value before(t-1),after(t);
            CHECK(!before.daylight && !after.daylight);
            CHECK(std::abs(before.elapsed-after.elapsed)<=1);
            CHECK(matches(t-1,0,0,true,false,before.display(true,false)));
            CHECK(matches(t,0,0,true,false,after.display(true,false)));
            ++regressions;
            sample(t+day/2+123456,89.9,-178);
            if (changed || date.tm_yday==0) {
                sample(t-100000);
                sample(t+3600*second);
                // Check the first and last visible instant at the day's
                // scheduled dawn and dusk independently of the provider.
                for (Time start:{t,t+day/2}) {
                    auto lo=start,hi=start+day/2;
                    const bool initial=ref::Value(lo).daylight;
                    while (hi-lo>1) {
                        const auto mid=lo+(hi-lo)/2;
                        if (ref::Value(mid).daylight==initial) lo=mid;
                        else hi=mid;
                    }
                    CHECK(ref::Value(hi).elapsed==0);
                    sample(lo); sample(hi);
                }
            }
        }
        CHECK(changes==(full ? 6400U : 64U));
        std::printf("Midnights checked %d, allocation changes %u\n",count,changes);
    }
};
} // namespace

int main(int argc,char **argv)
{
    if (argc<2 || argc>3 || (argc==3 && std::strcmp(argv[2],"--model"))) return 2;
    using Handle=std::unique_ptr<Module,decltype(&infiltratr_temporal_clock_module_free)>;
    const Handle module(infiltratr_temporal_clock_module_open(argv[1]),infiltratr_temporal_clock_module_free);
    CHECK(module);
    auto *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    CHECK(lib);
    auto *symbol=dlsym(lib,INFILTRATR_TEMPORAL_CLOCK_PROVIDER_SYMBOL);
    InfiltratrTemporalClockProviderEntry entry=nullptr;
    static_assert(sizeof entry==sizeof symbol);
    CHECK(symbol);
    std::memcpy(&entry,&symbol,sizeof entry);
    Test t{module.get(),entry()};
    t.basic();
    t.model(argc==3);
    std::printf("%s passed: %u labels, %u timers, %u short buffers, %u transition checks\n",
                ref::id,t.labels,t.timers,t.buffers,t.regressions);
    CHECK(t.labels && t.timers && dlclose(lib)==0);
}
