// SPDX-License-Identifier: MIT
//
// Mid-Air Long Jump: Ratchet & Clank's Thruster-Pack long jump in mid-air (hold R1 or R2 and press
// X during a jump, a double jump or a fall), back in Going Commando, where the state, its setup,
// animation, flames and landing are still there but the mid-air entries are gone (src/rac2.cpp).
// One hook point: rac2.player.update, around the hero's tick, which every level's update is.
#include "openrac/games/rac2.hpp"
#include "openrac/mod.hpp"

#include "rac2.hpp"

namespace {

namespace rac2 = openrac::rac2;
using mid_air_long_jump::rac2::MidAirLongJump;

openrac::Mod* g_mod = nullptr;
MidAirLongJump g_rac2;

void read_settings(openrac::Mod& mod) { g_rac2.set_enabled(mod.setting<bool>("enabled")); }

void load(openrac::Mod& mod) {
    if (mod.game() != "rac2") {
        throw openrac::Error("this mod is for Ratchet & Clank: Going Commando");
    }
    const auto* disc = mid_air_long_jump::rac2::disc_for(mod.version());
    if (disc == nullptr) {
        throw openrac::Error("this mod knows Going Commando's NTSC-U (v1.01 and v2.00) and PAL discs only");
    }
    g_mod = &mod;
    g_rac2.connect(mod, *disc);
    read_settings(mod);
    mod.hook<rac2::Hero_Update>([](auto original) {
        g_rac2.before_tick();
        original();
    });
    if (mod.has_settings_set()) {
        mod.on_settings([] { read_settings(*g_mod); });
    }
    mod.info("Mid-Air Long Jump: the Thruster-Pack's long jump in mid-air (R1 or R2 held, X)");
}

}  // namespace

OPENRAC_MOD_CPP("mid-air-long-jump", "0.1.0", load)
