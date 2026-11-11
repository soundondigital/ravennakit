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

#include "ravennakit/core/random.hpp"

#include <catch2/catch_all.hpp>
#include <fmt/ranges.h>

#include "ravennakit/dnssd/dnssd_config.hpp"
#include "ravennakit/dnssd/dnssd_advertiser.hpp"
#include "ravennakit/dnssd/dnssd_browser.hpp"
#include "ravennakit/dnssd/bonjour/bonjour.hpp"

namespace {
std::string generate_random_reg_type() {
    auto random_string = rav::Random().generate_random_string(20);
    return fmt::format("_{}._tcp.", random_string);
}

/**
 * Collects the errors of an advertiser and browser, so that a failing test tells why, and skips the test when local
 * network privacy denies access to Bonjour (as on a CI runner where nobody can allow it).
 */
struct DnssdErrors {
    std::vector<std::string> errors;

    void attach(rav::dnssd::Advertiser& advertiser, rav::dnssd::Browser& browser) {
        advertiser.on_error = [this](const std::string& error) {
            errors.push_back("Advertiser: " + error);
        };
        browser.on_error = [this](const std::string& error) {
            errors.push_back("Browser: " + error);
        };
    }

    [[nodiscard]] std::string to_string() const {
        return errors.empty() ? "(no errors)" : fmt::format("{}", fmt::join(errors, "; "));
    }

    void skip_if_policy_denied() const {
        for (const auto& error : errors) {
            if (error.find("PolicyDenied") != std::string::npos) {
                SKIP("Bonjour access denied by local network privacy: " << to_string());
            }
        }
    }
};
}  // namespace

TEST_CASE("rav::dnssd") {
    SECTION("On systems other than Apple and Windows, dnssd is not implemented") {
#if !RAV_HAS_DNSSD
        boost::asio::io_context io_context;
        auto advertiser = rav::dnssd::Advertiser::create(io_context);
        REQUIRE_FALSE(advertiser);
        auto browser = rav::dnssd::Browser::create(io_context);
        REQUIRE_FALSE(browser);
#endif
    }

#if RAV_HAS_APPLE_DNSSD && RAV_APPLE
    SECTION("Errors of local network privacy are named, which skip_if_policy_denied() looks for") {
        const std::string error = rav::dnssd::dns_service_error_to_string(kDNSServiceErr_PolicyDenied);
        REQUIRE(error.find("PolicyDenied") != std::string::npos);
    }
#endif

    SECTION("Advertise and discover a service") {
#if !RAV_HAS_DNSSD
        return;
#endif
        const auto reg_type = generate_random_reg_type();
        boost::asio::io_context io_context;

        std::vector<rav::dnssd::ServiceDescription> discovered_services;
        std::vector<rav::dnssd::ServiceDescription> resolved_services;
        std::vector<rav::dnssd::ServiceDescription> removed_services;

        auto advertiser = rav::dnssd::Advertiser::create(io_context);
        REQUIRE(advertiser);
        const rav::dnssd::TxtRecord txt_record {{"key1", "value1"}, {"key2", "value2"}};
        auto id = advertiser->register_service(reg_type, "test", nullptr, 1234, txt_record, false, true);

        auto browser = rav::dnssd::Browser::create(io_context);
        REQUIRE(browser);

        DnssdErrors errors;
        errors.attach(*advertiser, *browser);

        browser->on_service_discovered = [&](const auto& desc) {
            discovered_services.push_back(desc);
        };
        browser->on_service_resolved = [&](const auto& desc) {
            resolved_services.push_back(desc);
            advertiser->unregister_service(id);
        };
        browser->on_service_removed = [&](const auto& desc) {
            removed_services.push_back(desc);
            io_context.stop();
        };

        browser->browse_for(reg_type);

        io_context.run_for(std::chrono::seconds(10));

        errors.skip_if_policy_denied();
        INFO("DNS-SD errors: " << errors.to_string());
        REQUIRE(discovered_services.size() == 1);
        REQUIRE(discovered_services.at(0).name == "test");
        REQUIRE(discovered_services.at(0).reg_type == reg_type);
        REQUIRE(discovered_services.at(0).domain == "local.");
        REQUIRE(discovered_services.at(0).port == 0);
        REQUIRE(discovered_services.at(0).txt.empty());
        REQUIRE(discovered_services.at(0).host_target.empty());

        REQUIRE_FALSE(resolved_services.empty());
        REQUIRE(resolved_services.at(0).name == "test");
        REQUIRE(resolved_services.at(0).reg_type == reg_type);
        REQUIRE(resolved_services.at(0).domain == "local.");
        REQUIRE(resolved_services.at(0).port == 1234);
        REQUIRE(resolved_services.at(0).txt == txt_record);
        REQUIRE_FALSE(resolved_services.at(0).host_target.empty());

        REQUIRE(removed_services.size() == 1);
        REQUIRE(removed_services.at(0).name == "test");
        REQUIRE(removed_services.at(0).reg_type == reg_type);
        REQUIRE(removed_services.at(0).domain == "local.");
        REQUIRE(removed_services.at(0).port == 1234);
        REQUIRE(removed_services.at(0).txt == txt_record);
        REQUIRE_FALSE(removed_services.at(0).host_target.empty());
    }

    SECTION("Update a txt record") {
#if !RAV_HAS_DNSSD
        return;
#endif

        const auto reg_type = generate_random_reg_type();

        boost::asio::io_context io_context;
        std::optional<rav::dnssd::ServiceDescription> updated_service;

        const auto advertiser = rav::dnssd::Advertiser::create(io_context);
        RAV_ASSERT(advertiser, "Expected a dnssd advertiser");
        const rav::dnssd::TxtRecord txt_record {{"key1", "value1"}, {"key2", "value2"}};
        // Note: when local_only is true, the txt record update will not trigger a callback
        const auto id = advertiser->register_service(reg_type, "test", nullptr, 1234, {}, false, false);

        const auto browser = rav::dnssd::Browser::create(io_context);
        RAV_ASSERT(browser, "Expected a dnssd browser");

        DnssdErrors errors;
        errors.attach(*advertiser, *browser);

        bool updated = false;
        browser->on_service_resolved = [&](const auto& desc) {
            if (desc.txt.empty() && !updated) {
                advertiser->update_txt_record(id, txt_record);
                updated = true;
            }

            if (desc.txt == txt_record) {
                updated_service = desc;
                io_context.stop();
            }
        };

        browser->browse_for(reg_type);

        io_context.run_for(std::chrono::seconds(10));

        errors.skip_if_policy_denied();
        INFO("DNS-SD errors: " << errors.to_string());
        REQUIRE(updated_service.has_value());
    }

    SECTION("Name collision") {
        // It's tempting to test the name collision feature, but as it turns out the name collision doesn't seem to work
        // on a single host and only between different hosts. To prove this, run this command in two separate terminals:
        // dns-sd -R test _some_service_name._tcp. local. 1234
        // You'll find that both will register the service without any conflict.
    }
}
