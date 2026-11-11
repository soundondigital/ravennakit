# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Fixed

- On Windows, the monotonic clock jumped back every ~922 s of uptime (10 MHz performance counter) because the conversion
  to nanoseconds overflowed, which stepped the PTP clock and stalled RTP senders (#4).

### Removed

- `rav::query_performance_counter_ns()`. Use `rav::clock::now_monotonic_high_resolution_ns()` or
  `rav::clock::ticks_to_ns()`.

## [v0.22.0]

### Added

- Added compile options to configure the max number of senders and receivers (RAV_MAX_NUM_WRITERS and
  RAV_MAX_NUM_READERS).
- Added label and description fields to receivers.

## [v0.21.4] - February 4, 2026

### Changed

- Make streaming work on Linux.
- Update awesom-doxygen.
- Move fmt::formatter<rav::PathMatcher::Error> before its being used

## [v0.21.3] - January 7, 2026

### Changed

- Updated vcpkg dependencies.

## [v0.21.0] - November 27, 2025

### Changed

- Make the codebase open source under AGPLv3 and a commercial license.

## [v0.20.0] - November 24, 2025

### Added

- A method to RavennaSender and RavennaNode to get the SDP for a sender.

### Fixed

- Audio conversions from floating point to integer are now clipped to [-1, 1].

## [v0.18.0] - November 1, 2025

### Added

- Added configuration options to enable or disable dns-sd discovery and advertisement.

### Fixed

- Fixed a crash caused by an assertion when receiving PTP management messages (and when `RAV_ABORT_ON_ASSERT` was
  enabled). Now PTP management and signalling messages are ignored.
- Fixed TTL not being updated. TTL is now updated for both unicast and multicast datagrams.

## [v0.17.0] - October 27, 2025

### Fixed

- Removed some realtime unsafe branches from realtime paths.

## [v0.16.0] - October 16, 2025

### Changed

- Minor improvements and fixes to support sample rate conversion and drift correction.
- The pipeline will no longer trigger on pushes to the main branch.

## [v0.15.0] - September 8, 2025

### Added

- Added the RAV_DEBUG macro which enables certain debugging facilities. Can also be enabled for release builds.
- Added the RAV_ENABLE_DEBUG cmake option to enable RAV_DEBUG in release builds.

### Changed

- Renamed logging macros from RAV_LEVEL to RAV_LOG_LEVEL format.

### Fixed

- Improved streaming performance.

## [v0.14.0] - September 7, 2025

### Added

- The ability to configure the PTP domain.
- Added a callback rav::ptp::Instance::Subscriber::ptp_stats_updated to receive updates with PTP stats.

### Changed

- Methods of rav::ptp::Instance::Subscriber will now always be called when subscribing, regardless of the PTP state.

### Fixed

- Fixed an issue where RTP receiver state could be bouncing between receiving and ok_no_consumer.

## v0.13.1 - September 19, 2025
