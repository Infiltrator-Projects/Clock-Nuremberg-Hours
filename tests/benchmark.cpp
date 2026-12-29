// SPDX-License-Identifier: GPL-3.0-or-later
// Compare two DSOs through the same Common wrapper, with the same instants.
// Each pair runs in alternating order to reduce bias from scheduling or heat.
#include <infiltratr/temporal_clock_resource.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

namespace {
using Clock = std::chrono::steady_clock;
using Module = InfiltratrTemporalClockModule;
using Owner = std::unique_ptr<Module, decltype(&infiltratr_temporal_clock_module_free)>;
struct Case { const char *name; bool fine; bool tick; };
constexpr std::array cases{
    Case{"format-coarse",false,false}, Case{"format-fine",true,false},
    Case{"timer-coarse",false,true}, Case{"timer-fine",true,true}};
constexpr unsigned repeats = 9;
constexpr unsigned calls = 18000;
constexpr auto start = INT64_C(1718400123123456);

void require(bool value)
{
    if (!value) {
        std::fputs("Benchmark requires matching, successful readings\n", stderr);
        std::exit(1);
    }
}

// Only benchmark an interval where the two models agree. Compare every
// input before the timed loops, including the last byte of the UTF-8 text.
void compare(const Module *a, const Module *b, Case item)
{
    for (unsigned i=0; i<calls; ++i) {
        const auto t = start + i*INT64_C(17000003);
        if (item.tick) {
            std::uint32_t x{}, y{};
            require(infiltratr_temporal_clock_next_tick(a,t,39600,item.fine,-36.4,145.4,&x));
            require(infiltratr_temporal_clock_next_tick(b,t,39600,item.fine,-36.4,145.4,&y));
            require(x==y);
        } else {
            char x[128]{}, y[128]{};
            std::size_t nx{}, ny{};
            require(infiltratr_temporal_clock_format(a,"en_AU",t,39600,item.fine,i&1,
                                                      -36.4,145.4,x,sizeof x,&nx));
            require(infiltratr_temporal_clock_format(b,"en_AU",t,39600,item.fine,i&1,
                                                      -36.4,145.4,y,sizeof y,&ny));
            require(nx==ny && nx<sizeof x && !std::memcmp(x,y,nx+1));
        }
    }
}

std::uint64_t batch(const Module *m, Case item, unsigned count)
{
    char buf[256]{};
    std::uint64_t sum{};
    for (unsigned i = 0; i < count; ++i) {
        auto us = start + i * INT64_C(17000003);
        if (item.tick) {
            std::uint32_t delay{};
            require(infiltratr_temporal_clock_next_tick(m,us,39600,item.fine,-36.4,145.4,&delay));
            sum += delay;
        } else {
            std::size_t n{};
            require(infiltratr_temporal_clock_format(m,"en_AU",us,39600,item.fine,i&1,-36.4,145.4,
                                                      buf,sizeof buf,&n));
            require(n && n < sizeof buf && !buf[n]);
            sum += n + static_cast<unsigned char>(buf[0]) + static_cast<unsigned char>(buf[n-1]);
        }
    }
    return sum;
}
}

int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const Owner a(infiltratr_temporal_clock_module_open(argv[1]),infiltratr_temporal_clock_module_free);
    const Owner b(infiltratr_temporal_clock_module_open(argv[2]),infiltratr_temporal_clock_module_free);
    require(a && b);
    for (auto m : {a.get(), b.get()})
        require(std::strcmp(infiltratr_temporal_clock_module_metadata(m)->id,"nuremberg-hours") == 0);
    std::puts("case,base_ns,new_ns,speedup,base_min,base_max,new_min,new_max");
    for (Case item : cases) {
        compare(a.get(),b.get(),item);
        std::array<double,repeats> samples[2]{};
        for (unsigned r = 0; r < repeats; ++r) {
            std::uint64_t sums[2]{};
            for (unsigned j = 0; j < 2; ++j) {
                const unsigned i = (r+j)%2;
                auto begin = Clock::now();
                sums[i] = batch(i ? b.get() : a.get(),item,calls);
                auto dt = std::chrono::duration<double,std::nano>(Clock::now() - begin);
                samples[i][r] = dt.count() / calls;
            }
            require(sums[0] == sums[1]);
        }
        for (auto &series : samples) std::sort(series.begin(),series.end());
        const auto x = samples[0][repeats/2], y = samples[1][repeats/2];
        std::printf("%s,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",item.name,x,y,x/y,
                    samples[0].front(),samples[0].back(),samples[1].front(),samples[1].back());
    }
}
