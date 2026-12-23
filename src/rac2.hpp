// SPDX-License-Identifier: MIT
//
// Going Commando's part of Mid-Air Long Jump (rac2.cpp).
#pragma once

#include <cstdint>
#include <string_view>

#include "openrac/mod.hpp"

// Hidden as the SDK's own layer is (it holds the SDK's Mod).
namespace mid_air_long_jump {
namespace rac2 OPENRAC_MOD_HIDDEN {

// A level's place of a function: its program's number and the address there (0: none).
struct LevelPlace {
    int level = -1;
    std::uint32_t address = 0;
};
constexpr int kLevels = 27;

struct Disc;
// The disc's, for mod.version() ("ntsc" v1.01, "ntsc2" v2.00, "pal"); null for another.
const Disc* disc_for(std::string_view version);

class MidAirLongJump {
public:
    // Throws openrac::Error when the disc's build lacks a function the mod calls.
    void connect(openrac::Mod& mod, const Disc& disc);
    void set_enabled(bool on) { m_enabled = on; }
    // Before the hero's tick (rac2.player.update).
    void before_tick();

private:
    using PressedWithin = int (*)(int, int, int);
    using SlotItem = int (*)(int);
    using Setup = int (*)(int, int);

    int ticks(int ntsc) const;
    int pressed_within(std::uint32_t mask, int frames, int* age = nullptr) const;
    Setup setup_here();

    openrac::Mod* m_mod = nullptr;
    const Disc* m_disc = nullptr;
    PressedWithin m_pressed_within = nullptr;
    SlotItem m_slot_item = nullptr;
    bool m_pal = false;
    bool m_enabled = true;
    int m_level = -2;
    Setup m_setup = nullptr;
};

}  // namespace rac2
}  // namespace mid_air_long_jump
