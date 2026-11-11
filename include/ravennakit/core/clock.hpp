// SPDX-License-Identifier: AGPL-3.0-or-later
/*
 * Project: RAVENNAKIT (RAVENNA / AES67 / ST2110-30 SDK)
 * Copyright (c) 2024-2025 Sound on Digital
 *
 * This file is part of RAVENNAKIT.
 *
 * RAVENNAKIT is dual-licensed:
 *   1) Under the terms of the GNU Affero General Public License as published by
 *      the Free Software Foundation, either version 3 of the License, or
 *      (at your option) any later version (the "AGPL License"); and
 *   2) Under a commercial license from Sound on Digital, for customers who
 *      cannot (or do not wish to) comply with the AGPL License terms.
 *
 * If you obtained this file under the AGPL License, you may redistribute it
 * and/or modify it under the terms of the AGPL License. See the LICENSE
 * file in the project root for details.
 *
 * For commercial licensing, support, and other inquiries, please visit:
 *
 *     https://ravennakit.com
 *
 */

#pragma once

#include "ravennakit/core/platform/apple/mach.hpp"
#include "ravennakit/core/platform/posix/clock.hpp"
#include "ravennakit/core/platform/windows/query_performance_counter.hpp"

#include <cstdint>

namespace rav::clock {

/**
 * Converts a tick count to nanoseconds without overflowing the intermediate result, which a plain
 * ticks * 1'000'000'000 / frequency does once ticks exceeds 2^63 / 1e9 (about 15 minutes of a 10 MHz counter).
 * @param ticks The number of ticks.
 * @param frequency The number of ticks per second, must not be 0.
 * @return The number of nanoseconds.
 */
constexpr uint64_t ticks_to_ns(const uint64_t ticks, const uint64_t frequency) {
    constexpr uint64_t k_ns_per_second = 1'000'000'000;
    return ticks / frequency * k_ns_per_second + ticks % frequency * k_ns_per_second / frequency;
}

/**
 * @return The time of a monotonic clock in nanoseconds, with the highest resolution the platform offers. The epoch is
 * unspecified (usually system boot), so only differences are meaningful.
 */
inline uint64_t now_monotonic_high_resolution_ns() {
#if RAV_APPLE
    return mach_absolute_time_ns();
#elif RAV_WINDOWS
    static const auto frequency = static_cast<uint64_t>(query_performance_counter_frequency().QuadPart);
    if (frequency == 0) {
        return 0;  // QueryPerformanceFrequency failed, which doesn't happen on Windows XP and later
    }
    return ticks_to_ns(static_cast<uint64_t>(query_performance_counter().QuadPart), frequency);
#elif RAV_POSIX
    return clock_get_time_ns();
#endif
}

}  // namespace rav::clock
