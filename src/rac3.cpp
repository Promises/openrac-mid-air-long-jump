// SPDX-License-Identifier: MIT
//
// Up Your Arsenal's part (rac3.hpp): Ratchet & Clank's two mid-air entries into the Thruster-Pack
// long jump, with the same rules as in Going Commando (rac2.cpp). Up Your Arsenal keeps the state
// (0x10), its setup, animation, flames and landing; its own entry from the air is an R1 press in a
// jump's first 2 ticks (PAL; 3 on NTSC-U), and none from a fall or a double jump (rac3-decomp,
// src/levels/shared/hero/hero_transitions.c).
//
// Before the hero's whole update (rac3.player.update) the mod checks the rules and starts the
// state through the game's own change of state (rac3.player.enter_move_state, the loaded level's
// copy). Two numbers are Ratchet & Clank's and Going Commando's, not Up Your Arsenal's own, whose
// setup does neither: the forward speed is halved when he is more than 1.4 above the ground, and
// from the air he takes off later (8 ticks, as on the ground plus 3).
#include "rac3.hpp"

#include <cstdio>
#include <string>

#include "openrac/games/rac3.hpp"

namespace mid_air_long_jump::rac3 {

namespace {

// Up Your Arsenal's hero states (rac3-decomp include/enums/hero_state.h; 0xC and 0xD are the
// jump group's too, hero_transitions.c).
constexpr std::uint32_t kFall = 0x06, kJump = 0x07, kRunJump = 0x09, kFlipJump = 0x0B, kState0C = 0x0C,
                        kThrusterHighJump = 0x0D, kDoubleJump = 0x0E, kLongJump = 0x10, kLedgeJump = 0x1B,
                        kFall2C = 0x2C;
bool in_jump_state(std::uint32_t s) {
    return s == kJump || s == kRunJump || s == kFlipJump || s == kState0C || s == kThrusterHighJump ||
           s == kDoubleJump || s == kLedgeJump;
}

// The hero (0x001A4BE0 on both discs) and his fields.
constexpr std::uint32_t kHero = 0x001A4BE0;
constexpr std::uint32_t kHeroTimer = 0x1B8;          // s32: ticks in the state
constexpr std::uint32_t kHeroGround = 0x33C;         // f32: clearance above the ground (32: none)
constexpr std::uint32_t kHeroPastApex = 0x46E;       // u8: past the jump's peak
constexpr std::uint32_t kHeroSlot3Status = 0x1314;   // s32: 2 when the back slot holds an item
constexpr std::uint32_t kHeroSlot3Item = 0x1318;     // s32: its item (3 the Thruster-Pack)
constexpr std::uint32_t kHeroForward = 0x424;        // f32: the long jump's forward speed a tick
constexpr std::uint32_t kHeroTakeOff = 0x47C;        // s32: ticks before the push off
constexpr std::uint32_t kHeroState = 0x25C4;         // s32
constexpr std::uint32_t kHeroPackOff = 0x2884;       // s16: every pack move blocked
constexpr std::uint32_t kHeroThrusterBlock = 0x1E4;  // s16: the long jump blocked
// The pad: hero_pad (a pointer at 0x001D52FC to pad 0's record), its buttons held and pressed.
constexpr std::uint32_t kPadPointer = 0x001D52FC, kPadHeld = 0x1A0, kPadPressed = 0x1A4;
constexpr std::uint32_t kR1 = 0x08, kR2 = 0x02, kCross = 0x40;
constexpr int kThrusterPack = 3;

}  // namespace

void MidAirLongJump::connect(openrac::Mod& mod, bool pal) {
    m_mod = &mod;
    m_pal = pal;
}

// The port runs both discs' hero code at 60 ticks a second (port/game/rac3-pal/hostgen.json,
// tick_rate; measured: the long jump's forward speed is 0.1917 a tick on PAL too), so the first
// game's tick counts stand as they are on both.
int MidAirLongJump::ticks(int ntsc) const { return ntsc; }

bool MidAirLongJump::pressed_within(std::uint32_t mask, int frames, int* age) const {
    for (int ago = 0; ago < frames && ago < kHistory; ++ago) {
        if ((m_pressed[(m_at - ago + kHistory) % kHistory] & mask) != 0) {
            if (age != nullptr) {
                *age = ago;
            }
            return true;
        }
    }
    return false;
}

void MidAirLongJump::before_tick() {
    const openrac::Memory m = m_mod->memory();
    const std::uint32_t pad = m.read<std::uint32_t>(kPadPointer);
    if (pad == 0) {
        return;
    }
    // This tick's presses, kept whether or not the move is on, so the windows are whole.
    m_at = (m_at + 1) % kHistory;
    m_pressed[m_at] = m.read<std::uint32_t>(pad + kPadPressed);
    if (!m_enabled) {
        return;
    }
    const std::uint32_t state = m.read<std::uint32_t>(kHero + kHeroState);
    const bool falling = state == kFall || state == kFall2C;
    if (!in_jump_state(state) && !falling) {
        return;
    }
    if (m.read<std::int16_t>(kHero + kHeroPackOff) != 0 || m.read<std::int16_t>(kHero + kHeroThrusterBlock) != 0 ||
        m.read<std::int32_t>(kHero + kHeroSlot3Status) != 2 || m.read<std::int32_t>(kHero + kHeroSlot3Item) != kThrusterPack) {
        return;
    }
    const bool r_held = (m.read<std::uint32_t>(pad + kPadHeld) & (kR1 | kR2)) != 0;
    const std::int32_t timer = m.read<std::int32_t>(kHero + kHeroTimer);
    bool go = false;
    if (in_jump_state(state)) {
        go = r_held && (state == kDoubleJump || timer > ticks(9)) && pressed_within(kCross, ticks(8));
    } else {
        int x_age = -1, r_age = -1;
        const bool both = pressed_within(kCross, ticks(9), &x_age) && pressed_within(kR1 | kR2, ticks(9), &r_age);
        const int apart = x_age > r_age ? x_age - r_age : r_age - x_age;
        const bool x_now = (m_pressed[m_at] & kCross) != 0;
        go = both && apart < ticks(8) && r_held && x_now &&
             (m.read<std::uint8_t>(kHero + kHeroPastApex) == 0 || m.read<float>(kHero + kHeroGround) > 1.5f);
    }
    if (!go) {
        return;
    }
    const auto enter = m_mod->hook_entry<openrac::rac3::Hero_EnterMoveState>();
    if (enter == nullptr) {
        return;
    }
    const float ground = m.read<float>(kHero + kHeroGround);
    if (enter(static_cast<int>(kLongJump), 1) == 0 || m.read<std::uint32_t>(kHero + kHeroState) != kLongJump) {
        return;
    }
    // Ratchet & Clank's and Going Commando's: half the speed high up, and a later push off (the
    // setting "Going Commando's numbers"; off, Up Your Arsenal's own setup stands).
    const bool high = m_rac2_numbers && ground > 1.4f;
    if (high) {
        m.write<float>(kHero + kHeroForward, m.read<float>(kHero + kHeroForward) * 0.5f);
    }
    if (m_rac2_numbers) {
        m.write<std::int32_t>(kHero + kHeroTakeOff, ticks(8));
    }
    char line[200];
    std::snprintf(line, sizeof line, "long jump from state 0x%X at tick %d, %.2f above the ground%s%s",
                  static_cast<unsigned>(state), static_cast<int>(timer), ground, high ? " (half speed)" : "",
                  m_rac2_numbers ? "" : " (Up Your Arsenal's numbers)");
    m_mod->info(std::string("Mid-Air Long Jump: ") + line);
}

}  // namespace mid_air_long_jump::rac3
