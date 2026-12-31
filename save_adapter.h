#pragma once
// Include after the original SaveData definition, before struct Saves.
#include "grid.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <type_traits>
#include <utility>

namespace GridSave {
using Wire = gridlock_savepilot_Progress;
constexpr std::size_t maxSavedRides = 32;
constexpr std::size_t maxSkatedNames = 200;
constexpr std::size_t skatedNameBytes = 48;
static_assert(sizeof(Wire) == 10504 && alignof(Wire) == 8);
static_assert(std::is_same_v<decltype(Wire::kinds), std::int32_t[maxSavedRides]>);
static_assert(std::is_same_v<decltype(Wire::colors), std::uint32_t[maxSavedRides]>);
static_assert(std::is_same_v<decltype(Wire::lengths), std::uint8_t[maxSkatedNames]>);
static_assert(std::is_same_v<decltype(Wire::names), std::uint8_t[maxSkatedNames * skatedNameBytes]>);
static_assert(WP_FISTS == 0 && WP_N == 8 && Hero::NADES == 8 && Hud::L_N == 10);
static_assert(DEF_N == 12 && STOCK_N == 6 && TAPE_N == 60 && JUMP_N == 20 && RACE_N == 4 && SPOT_N == 8);
static_assert(VK_N == 21 && VK_CIVIC == 11 && VK_CLASSIC == 16 && VK_SPORTBIKE == 17);
static_assert(char(-1) < 0 && sizeof(long) == 8);

template<class T, class U>
static void copy_value(T &dst, const U &src) {
    if constexpr (std::is_array_v<T>) {
        static_assert(std::extent_v<T> == std::extent_v<U>);
        static_assert(std::is_same_v<std::remove_extent_t<T>, std::remove_extent_t<U>>);
        std::copy_n(src, std::size(src), dst);
    } else {
        static_assert(sizeof(T) == sizeof(U) && std::is_signed_v<T> == std::is_signed_v<U>);
        static_assert(std::is_floating_point_v<T> == std::is_floating_point_v<U>);
        dst = src;
    }
}

// One mapping for both directions. Vectors are handled separately below.
template<class Data, class Flat, class Assign>
static void fields(Data &d, Flat &w, Assign assign) {
    assign(d.jobs, w.jobs);
    assign(d.cash, w.inv.cash);
    assign(d.secs, w.seconds);
    assign(d.pick, w.ride);
    assign(d.bought, w.murray);
    assign(d.gone, w.vesper_gone);
    assign(d.asked, w.murray_rang);
    assign(d.guns, w.inv.guns);
    assign(d.ammo, w.inv.ammo);
    assign(d.mag, w.inv.magazine);
    assign(d.weapon, w.inv.weapon);
    assign(d.nades, w.inv.grenades);
    assign(d.armor, w.armor);
    assign(d.tapes, w.tapes);
    assign(d.jumps, w.jumps);
    assign(d.races, w.races);
    assign(d.spots, w.spots);
    assign(d.lap, w.lap);
    assign(d.list, w.wanted);
    assign(d.hour, w.hour);
    assign(d.score, w.score);
    assign(d.combo, w.combo);
    assign(d.earned, w.earned);
    assign(d.way, w.meters);
    assign(d.air, w.air);
    assign(d.top, w.top);
    assign(d.stolen, w.stolen);
    assign(d.crashes, w.crashes);
    assign(d.wrecks, w.wrecks);
    assign(d.busts, w.busted);
    assign(d.wipes, w.wiped_out);
    assign(d.known, w.lessons);
    assign(d.told, w.told);
    assign(d.coach, w.coach);
    assign(d.tricks, w.tricks);
    assign(d.streakBest, w.courier_streaks);
    assign(d.days, w.days);
    assign(d.chalDay, w.chal_day);
    assign(d.chalKind, w.chal_kind);
    assign(d.chalProg, w.chal_prog);
    assign(d.chalDone, w.chal_done);
    assign(d.gear, w.gear);
    assign(d.gearOwned, w.gear_owned);
    assign(d.pinned, w.pinned);
    assign(d.pin, w.pin);
    assign(d.music, w.music);
    assign(d.shake, w.shake);
    assign(d.invert, w.invert);
    assign(d.gain, w.mouse);
    assign(d.sky, w.weather);
    assign(d.season, w.season);
    assign(d.leaves, w.leaves);
    assign(d.cinematic, w.cinematic);
    assign(d.hudhc, w.hud_hc);
    assign(d.graphics, w.graphics);
    assign(d.slowmo, w.slow_motion);
    assign(d.clock, w.clock_runs);
    assign(d.cops, w.police);
    assign(d.mute, w.radio_off);
    assign(d.view, w.camera);
    assign(d.eye, w.first_person);
}

static bool pack(const SaveData &d, Wire &w) {
    if (d.rides.size() > std::size(w.kinds) || d.skated.size() > std::size(w.lengths)) return false;
    fields(d, w, [](const auto &src, auto &dst) { copy_value(dst, src); });
    w.ride_count = static_cast<uint32_t>(d.rides.size());
    for (size_t i = 0; i < d.rides.size(); ++i) {
        w.kinds[i] = d.rides[i].first;
        w.colors[i] = d.rides[i].second;
    }
    w.skated_count = static_cast<uint32_t>(d.skated.size());
    for (size_t i = 0; i < d.skated.size(); ++i) {
        const auto &name = d.skated[i];
        if (name.size() > skatedNameBytes) return false;
        w.lengths[i] = static_cast<uint8_t>(name.size());
        std::memcpy(w.names + skatedNameBytes * i, name.data(), name.size());
    }
    return true;
}

enum class Read { accepted, rejected, fallback };

static Read parse(const std::string &text, SaveData &dst) {
    Wire w{};
    const bool ok = grid_save_progress(reinterpret_cast<const uint8_t *>(text.data()), text.size(), &w);
    if (blood_last_trap_code() != 0) return Read::fallback;
    if (!ok) return Read::rejected;
    if (w.ride_count > std::size(w.kinds) || w.skated_count > std::size(w.lengths)) return Read::fallback;
    SaveData d;
    fields(d, w, [](auto &target, const auto &src) { copy_value(target, src); });
    d.rides.reserve(w.ride_count);
    for (size_t i = 0; i < w.ride_count; ++i) {
        if (w.kinds[i] < 0 || w.kinds[i] >= VK_N || w.colors[i] > 0xffffff) return Read::fallback;
        d.rides.emplace_back(w.kinds[i], w.colors[i]);
    }
    d.skated.reserve(w.skated_count);
    for (size_t i = 0; i < w.skated_count; ++i) {
        if (w.lengths[i] == 0 || w.lengths[i] > skatedNameBytes) return Read::fallback;
        d.skated.emplace_back(reinterpret_cast<const char *>(w.names + skatedNameBytes * i), w.lengths[i]);
    }
    dst = std::move(d);
    return Read::accepted;
}

static bool text(const SaveData &d, std::string &result) {
    Wire w{};
    if (!pack(d, w)) return false;
    std::string buf(2048, '\0');
    auto write = [&] {
        auto n = grid_save_write(&w, reinterpret_cast<uint8_t *>(buf.data()), buf.size());
        return blood_last_trap_code() == 0 ? n : int64_t{0};
    };
    int64_t n = write();
    if (n < 0) {
        // Match Saves::open's size ceiling, including malformed return values.
        if (n <= -(1 << 18) || n >= -static_cast<int64_t>(buf.size())) return false;
        buf.resize(static_cast<size_t>(-n));
        n = write();
    }
    if (n <= 0 || static_cast<size_t>(n) > buf.size()) return false;
    buf.resize(static_cast<size_t>(n));
    result = std::move(buf);
    return true;
}
}  // namespace GridSave
