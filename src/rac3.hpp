// SPDX-License-Identifier: MIT
//
// Up Your Arsenal's part of Mid-Air Long Jump (rac3.cpp).
#pragma once

#include <cstdint>

#include "openrac/mod.hpp"

namespace mid_air_long_jump {
namespace rac3 OPENRAC_MOD_HIDDEN {

class MidAirLongJump {
public:
    // `pal`: the PAL disc, else NTSC-U.
    void connect(openrac::Mod& mod, bool pal);
    void set_enabled(bool on) { m_enabled = on; }
    // Half speed more than 1.4 above the ground, as in the first two games, or Up Your Arsenal's own.
    void set_half_speed(bool on) { m_half_speed = on; }
    // Before the hero's whole update each tick (rac3.player.update).
    void before_tick();

private:
    int ticks(int ntsc) const;
    // Whether `mask` was pressed in the last `frames` ticks, this one included; `age`: how long ago.
    bool pressed_within(std::uint32_t mask, int frames, int* age = nullptr) const;

    static constexpr int kHistory = 16;
    openrac::Mod* m_mod = nullptr;
    bool m_pal = false;
    bool m_enabled = true;
    bool m_half_speed = true;
    std::uint32_t m_pressed[kHistory] = {};
    int m_at = 0;
};

}  // namespace rac3
}  // namespace mid_air_long_jump
