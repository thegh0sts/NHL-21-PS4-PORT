// SPDX-License-Identifier: GPL-2.0-or-later
//
// NHL 21 (issue 7, GTX 970): how many rounds the loops of the pixel shaders really run.
//
// Every draw that hung the card had a pixel shader that loops over a light list. BB_LOOP_REPORT=1
// makes each pixel shader with loops note, per loop, the most rounds one pixel took and how often
// the limit (kPixelLoopGuardLimit, BB_PIXEL_LOOP_LIMIT) ended it. The numbers are in host memory:
// they can still be read after the device is lost. A test mode: the saved shader cache is not used
// (every shader is built again), so expect stutters.
#pragma once

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <vector>

namespace BbLoopReport {

/// Two u32 per slot: the most rounds, and the pixels the limit stopped (counted up to about 1000).
constexpr std::uint32_t Slots = 8192;
constexpr std::uint32_t BufferBytes = Slots * 2 * sizeof(std::uint32_t);
constexpr std::uint32_t MaxTrips = 1000;

inline bool Enabled() {
    static const bool on = [] {
        const char* e = std::getenv("BB_LOOP_REPORT");
        return e && e[0] == '1';
    }();
    return on;
}

struct Entry {
    std::uint64_t hash;
    std::uint32_t loop;
};
inline std::mutex mutex;
inline std::vector<Entry> entries;
inline std::atomic<const volatile std::uint32_t*> data{nullptr};

/// The slot of loop number `loop` of pixel shader `hash`; the last slot is shared once all are used.
inline std::uint32_t Slot(std::uint64_t hash, std::uint32_t loop) {
    std::scoped_lock lock{mutex};
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].hash == hash && entries[i].loop == loop) {
            return static_cast<std::uint32_t>(i);
        }
    }
    if (entries.size() >= Slots) {
        return Slots - 1;
    }
    entries.push_back({hash, loop});
    return static_cast<std::uint32_t>(entries.size() - 1);
}

inline void Report(const char* when) {
    const volatile std::uint32_t* counts = data.load(std::memory_order_acquire);
    if (!Enabled() || !counts) {
        return;
    }
    struct Row {
        std::uint32_t rounds, trips;
        Entry entry;
    };
    std::vector<Row> rows;
    std::size_t known = 0;
    {
        std::scoped_lock lock{mutex};
        known = entries.size();
        for (std::size_t i = 0; i < known; ++i) {
            if (const std::uint32_t rounds = counts[i * 2]; rounds != 0) {
                rows.push_back({rounds, counts[i * 2 + 1], entries[i]});
            }
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
        return a.trips != b.trips ? a.trips > b.trips : a.rounds > b.rounds;
    });
    const auto over = [&](std::uint32_t limit) {
        return std::count_if(rows.begin(), rows.end(), [=](const Row& r) { return r.rounds > limit; });
    };
    std::printf("Loop report (%s): %zu pixel shader loops built, %zu ran; more than 32 rounds: %td, "
                "64: %td, 128: %td, 256: %td, 512: %td; most rounds:",
                when, known, rows.size(), over(32), over(64), over(128), over(256), over(512));
    for (std::size_t i = 0; i < rows.size() && i < 16; ++i) {
        std::printf(" ps %08llx loop %u: %u", (unsigned long long)rows[i].entry.hash, rows[i].entry.loop,
                    rows[i].rounds);
        if (rows[i].trips != 0) {
            std::printf(" (STOPPED BY THE LIMIT, %u%s pixels)", rows[i].trips,
                        rows[i].trips >= MaxTrips ? "+" : "");
        }
        std::printf(";");
    }
    std::printf("\n");
    std::fflush(stdout);
}

/// Once a submission: a report every 30 seconds.
inline void Tick() {
    if (!Enabled()) {
        return;
    }
    static auto last = std::chrono::steady_clock::now();
    if (const auto now = std::chrono::steady_clock::now(); now - last >= std::chrono::seconds(30)) {
        last = now;
        Report("every 30 s");
    }
}

} // namespace BbLoopReport
