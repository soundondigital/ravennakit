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

#include "ravennakit/dnssd/bonjour/bonjour.hpp"

#include "ravennakit/core/log.hpp"

#if RAV_HAS_APPLE_DNSSD

bool rav::dnssd::is_bonjour_service_running() {
    uint32_t version;
    uint32_t size = sizeof(version);
    const DNSServiceErrorType error = DNSServiceGetProperty(kDNSServiceProperty_DaemonVersion, &version, &size);
    if (error == kDNSServiceErr_NoError) {
        return true;
    }
    if (error == kDNSServiceErr_ServiceNotRunning) {
        return false;
    }
    RAV_LOG_ERROR("DNSServiceGetProperty failed: {}", dns_service_error_to_string(error));
    return false;
}

const char* rav::dnssd::dns_service_error_to_string(const DNSServiceErrorType error) noexcept {
    switch (error) {
        case kDNSServiceErr_NoError:
            return "kDNSServiceErr_NoError";
        case kDNSServiceErr_Unknown:
            return "kDNSServiceErr_Unknown";
        case kDNSServiceErr_NoSuchName:
            return "kDNSServiceErr_NoSuchName";
        case kDNSServiceErr_NoMemory:
            return "kDNSServiceErr_NoMemory";
        case kDNSServiceErr_BadParam:
            return "kDNSServiceErr_BadParam";
        case kDNSServiceErr_BadReference:
            return "kDNSServiceErr_BadReference";
        case kDNSServiceErr_BadState:
            return "kDNSServiceErr_BadState";
        case kDNSServiceErr_BadFlags:
            return "kDNSServiceErr_BadFlags";
        case kDNSServiceErr_Unsupported:
            return "kDNSServiceErr_Unsupported";
        case kDNSServiceErr_NotInitialized:
            return "kDNSServiceErr_NotInitialized";
        case kDNSServiceErr_AlreadyRegistered:
            return "kDNSServiceErr_AlreadyRegistered";
        case kDNSServiceErr_NameConflict:
            return "kDNSServiceErr_NameConflict";
        case kDNSServiceErr_Invalid:
            return "kDNSServiceErr_Invalid";
        case kDNSServiceErr_Firewall:
            return "kDNSServiceErr_Firewall";
        case kDNSServiceErr_Incompatible:
            return "kDNSServiceErr_Incompatible (client library incompatible with daemon)";
        case kDNSServiceErr_BadInterfaceIndex:
            return "kDNSServiceErr_BadInterfaceIndex";
        case kDNSServiceErr_Refused:
            return "kDNSServiceErr_Refused";
        case kDNSServiceErr_NoSuchRecord:
            return "kDNSServiceErr_NoSuchRecord";
        case kDNSServiceErr_NoAuth:
            return "kDNSServiceErr_NoAuth";
        case kDNSServiceErr_NoSuchKey:
            return "kDNSServiceErr_NoSuchKey";
        case kDNSServiceErr_NATTraversal:
            return "kDNSServiceErr_NATTraversal";
        case kDNSServiceErr_DoubleNAT:
            return "kDNSServiceErr_DoubleNAT";
        case kDNSServiceErr_BadTime:
            return "kDNSServiceErr_BadTime";
        case kDNSServiceErr_BadSig:
            return "kDNSServiceErr_BadSig";
        case kDNSServiceErr_BadKey:
            return "kDNSServiceErr_BadKey";
        case kDNSServiceErr_Transient:
            return "kDNSServiceErr_Transient";
        case kDNSServiceErr_ServiceNotRunning:
            return "kDNSServiceErr_ServiceNotRunning (background daemon not running)";
        case kDNSServiceErr_NATPortMappingUnsupported:
            return "kDNSServiceErr_NATPortMappingUnsupported (NAT doesn't support PCP, NAT-PMP or UPnP)";
        case kDNSServiceErr_NATPortMappingDisabled:
            return "kDNSServiceErr_NATPortMappingDisabled (NAT supports PCP, NAT-PMP or UPnP, but it's disabled by the "
                   "administrator)";
        case kDNSServiceErr_NoRouter:
            return "kDNSServiceErr_NoRouter (No router currently configured (probably no network connectivity)";
        case kDNSServiceErr_PollingMode:
            return "kDNSServiceErr_PollingMode";
        case kDNSServiceErr_Timeout:
            return "kDNSServiceErr_Timeout";
    #ifndef _WIN32
        case kDNSServiceErr_DefunctConnection:
            return "kDNSServiceErr_DefunctConnection (connection to daemon returned a SO_ISDEFUNCT error result)";
    #endif
    #if RAV_APPLE
        case kDNSServiceErr_PolicyDenied:
            return "kDNSServiceErr_PolicyDenied (not allowed by local network privacy)";
        case kDNSServiceErr_NotPermitted:
            return "kDNSServiceErr_NotPermitted";
        case kDNSServiceErr_StaleData:
            return "kDNSServiceErr_StaleData";
        case kDNSServiceErr_AWDLTimeout:
            return "kDNSServiceErr_AWDLTimeout";
    #endif
        default:
            return "Unknown error";
    }
}

#endif
