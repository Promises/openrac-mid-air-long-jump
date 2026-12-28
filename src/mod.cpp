// SPDX-License-Identifier: MIT
//
// Mid-Air Long Jump: Ratchet & Clank's Thruster-Pack long jump in mid-air (hold R1 or R2 and press
// X during a jump, a double jump or a fall), back in Going Commando, where the state, its setup,
// animation, flames and landing are still there but the mid-air entries are gone (src/rac2.cpp).
// Going Commando: one hook point, rac2.player.update, around the hero's tick, which every level's
// update is. Up Your Arsenal (src/rac3.cpp): rac3.player.update, and rac3.player.enter_move_state
// to start the state.
#include "openrac/games/rac2.hpp"
#include "openrac/games/rac3.hpp"
#include "openrac/mod.hpp"

#include "rac2.hpp"
#include "rac3.hpp"

namespace {

namespace rac2 = openrac::rac2;
namespace rac3 = openrac::rac3;
using mid_air_long_jump::rac2::MidAirLongJump;

openrac::Mod* g_mod = nullptr;
MidAirLongJump g_rac2;
mid_air_long_jump::rac3::MidAirLongJump g_rac3;

void read_settings(openrac::Mod& mod) {
    g_rac2.set_enabled(mod.setting<bool>("enabled"));
    g_rac3.set_enabled(mod.setting<bool>("enabled"));
    if (mod.game() == "rac3") {
        g_rac3.set_rac2_numbers(mod.setting<bool>("rac2_numbers"));
    }
}

void load_rac3(openrac::Mod& mod) {
    const bool pal = mod.version() == "pal";
    if (!pal && mod.version() != "ntsc") {
        throw openrac::Error("this mod knows Up Your Arsenal's PAL and NTSC-U discs only");
    }
    if (mod.hook_entry<rac3::Hero_EnterMoveState>() == nullptr) {
        throw openrac::Error("needs OpenRAC with the hook point rac3.player.enter_move_state");
    }
    g_mod = &mod;
    g_rac3.connect(mod, pal);
    read_settings(mod);
    mod.hook<rac3::Hero_Update>([](auto original) {
        g_rac3.before_tick();
        original();
    });
    if (mod.has_settings_set()) {
        mod.on_settings([] { read_settings(*g_mod); });
    }
    mod.info("Mid-Air Long Jump: the Thruster-Pack's long jump in mid-air (R1 or R2 held, X)");
}

void load(openrac::Mod& mod) {
    if (mod.game() == "rac3") {
        load_rac3(mod);
        return;
    }
    if (mod.game() != "rac2") {
        throw openrac::Error("this mod is for Going Commando and Up Your Arsenal");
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

OPENRAC_MOD_CPP("mid-air-long-jump", "1.1.0-test.1", load)
