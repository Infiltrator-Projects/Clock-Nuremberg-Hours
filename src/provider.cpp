// SPDX-License-Identifier: GPL-3.0-or-later
#include "format.hpp"
#include <infiltratr/temporal_clock_resource.h>

namespace {
using Provider = InfiltratrTemporalClockProvider;
using Metadata = InfiltratrTemporalResourceMetadata;
inline constexpr char id[] = "nuremberg-hours";

bool render(const Provider *self, const char *, std::int64_t us, std::int32_t,
            bool fine, bool vertical, double lat, double lon, char *out,
            std::size_t capacity, std::size_t *length) noexcept
{
    if (!self || !out || !capacity || !__builtin_isfinite(lat) || !__builtin_isfinite(lon)) return false;
    return nuremberg::write(nuremberg::read(us),fine,vertical,{out,capacity},length);
}

bool tick(const Provider *self, std::int64_t us, std::int32_t, bool fine,
          double lat, double lon, std::uint32_t *ms) noexcept
{
    if (!self || !ms || !__builtin_isfinite(lat) || !__builtin_isfinite(lon)) return false;
    return nuremberg::tick(us,fine,*ms);
}

constexpr Metadata metadata{
    .struct_size = sizeof(Metadata),
    .abi_version = INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    .kind = INFILTRATR_TEMPORAL_RESOURCE_CLOCK,
    .id = id, .name = "Historical Nuremberg Great Clock",
    .supports_seconds = true, .requires_latitude = false, .requires_longitude = false
};
constexpr Provider provider{
    .struct_size = sizeof(Provider),
    .abi_version = INFILTRATR_TEMPORAL_CLOCK_PROVIDER_ABI,
    .clock_id = id, .format = render, .next_tick = tick
};
} // namespace

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1() noexcept
{
    return &metadata;
}

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalClockProvider *infiltratr_temporal_clock_provider_v1() noexcept
{
    return &provider;
}
