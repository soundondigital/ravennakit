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

#include "ravennakit/core/clock.hpp"

#include <catch2/catch_all.hpp>
#include <thread>

TEST_CASE("rav::clock") {
    SECTION("now_monotonic_high_resolution_ns()") {
        SECTION("now") {
            const auto now = rav::clock::now_monotonic_high_resolution_ns();
            REQUIRE(now > 0);
        }
        SECTION("Progression") {
            for (int i = 0; i < 100; ++i) {
                const auto now = rav::clock::now_monotonic_high_resolution_ns();
                std::this_thread::sleep_for(std::chrono::nanoseconds(100));
                REQUIRE(rav::clock::now_monotonic_high_resolution_ns() >= now + 100);
            }
        }
    }

    SECTION("ticks_to_ns()") {
        REQUIRE(rav::clock::ticks_to_ns(0, 10'000'000) == 0);
        REQUIRE(rav::clock::ticks_to_ns(1, 10'000'000) == 100);
        REQUIRE(rav::clock::ticks_to_ns(10'000'000, 10'000'000) == 1'000'000'000);
        REQUIRE(rav::clock::ticks_to_ns(1, 24'000'000) == 41);  // Truncated, like the plain division
        REQUIRE(rav::clock::ticks_to_ns(3, 24'000'000) == 125);

        // A 10 MHz counter just past 2^63 / 1e9 ticks (922.34 s), where ticks * 1e9 overflowed int64 (issue #4)
        REQUIRE(rav::clock::ticks_to_ns(9'223'372'037, 10'000'000) == 922'337'203'700);

        // A 10 MHz and 24 MHz counter after a year
        constexpr uint64_t k_year_s = 365ull * 24 * 3600;
        REQUIRE(rav::clock::ticks_to_ns(k_year_s * 10'000'000 + 7, 10'000'000) == k_year_s * 1'000'000'000 + 700);
        REQUIRE(rav::clock::ticks_to_ns(k_year_s * 24'000'000 + 3, 24'000'000) == k_year_s * 1'000'000'000 + 125);
    }
}
