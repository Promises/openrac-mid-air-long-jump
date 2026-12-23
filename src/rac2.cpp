// SPDX-License-Identifier: MIT
//
// Going Commando's part (rac2.hpp): Ratchet & Clank's two mid-air entries into the Thruster-Pack
// long jump, read off its decompilation (games/rac1/decomp, src/overlays/l01_novalis/
// hero_items_and_hud.c, HeroL01_UpdateStateTransitions, the same in every level copy):
//
//   in a jump state (not the long jumps, the wall jump, ...): Thruster-Pack on and not switched
//   off, the state a double jump or more than 9 ticks old, R1 or R2 held, X pressed in the last
//   8 ticks;
//   in a fall: Thruster-Pack on and not switched off, X and R1/R2 both pressed in the last 9
//   ticks less than 8 apart, R1/R2 held and X pressed now, before the jump's peak or more than
//   1.5 above the ground.
//
// Going Commando keeps the state (0x10), its setup (the forward speed halved above 1.4 and the
// later take-off from the air), its animation (0x26), its flames and trail and its landing; only
// these entries are gone (its decider keeps an R1 press in a jump's first 7 frames). The mod checks
// them before the hero's tick (rac2.player.update, which every level's update is) and starts the
// state through the loaded level's own state setup, as the game's decider does: each group of
// levels has its own copy, at the places below (the decompilation's catalogues, per disc).
#include "rac2.hpp"

#include <cstdint>
#include <cstdio>
#include <string>

namespace mid_air_long_jump::rac2 {

struct Disc {
    const char* pressed_within;  // PadPressedWithin(mask, frames, &age): every level's
    const char* slot_item;       // hero_slot_item_id(slot): every level's
    std::uint32_t hero, pad;     // g_hero_state, g_pad_state
    LevelPlace setup[kLevels];   // each level's state setup (hero_l00_set_action and its copies)
};

namespace {

// Going Commando's hero states, as its decider numbers them (games/rac2/decomp,
// src/levels/shared/L00_002CB3A8-decider.c): Ratchet & Clank's, one less from the ledge jump on.
constexpr std::uint32_t kFall = 0x06, kJump = 0x07, kRunJump = 0x09, kHighJump = 0x0B, kState0C = 0x0C,
                        kThrusterHighJump = 0x0D, kDoubleJump = 0x0E, kLongJump = 0x10, kLedgeJump = 0x1B,
                        kReleaseFall = 0x2C;
// Ratchet & Clank's jump states the mid-air entry takes (its jump case less the ones it leaves
// out: the long jumps, 0xF, 0x11, 0x12, 0x3C and the respawn jump), in Going Commando's numbers.
bool in_jump_state(std::uint32_t s) {
    return s == kJump || s == kRunJump || s == kHighJump || s == kState0C || s == kThrusterHighJump ||
           s == kDoubleJump || s == kLedgeJump;
}

// g_hero_state's fields.
constexpr std::uint32_t kHeroTimer = 0x1B8;          // s32: ticks in the state
constexpr std::uint32_t kHeroGround = 0x31C;         // f32: height above the ground
constexpr std::uint32_t kHeroPastApex = 0x49E;       // u8: past the jump's peak
constexpr std::uint32_t kHeroState = 0x2294;         // u32
constexpr std::uint32_t kHeroPackDisabled = 0x24FC;  // s16: the pack switched off
// g_pad_state: the buttons held (as the decider reads them) and pressed this tick.
constexpr std::uint32_t kPadHeld = 0x1A0, kPadPressed = 0x1A4;
constexpr std::uint32_t kR1 = 0x08, kR2 = 0x02, kCross = 0x40;
constexpr int kThrusterPack = 3, kPackSlot = 3;

constexpr Disc kNtsc = {
    "func_L00_0032EF10", "func_L00_002ADEA0", 0x00189E20u, 0x00138180u,
    {{0, 0x002C42E0u}, {1, 0x002BEB90u}, {2, 0x002C7760u}, {3, 0x002C6F08u}, {4, 0x002E7C08u}, {5, 0x002DCB60u},
     {6, 0x00303A60u}, {7, 0x002BE770u}, {8, 0x002D2ED8u}, {9, 0x002C3580u}, {10, 0x002DF060u}, {11, 0x002D8EF8u},
     {12, 0x002C8BD0u}, {13, 0x002CEF00u}, {14, 0x002CBBE0u}, {15, 0x002DD160u}, {16, 0x002C0BC8u}, {17, 0x002C5480u},
     {18, 0x002E0070u}, {19, 0x002C44F8u}, {20, 0x002D7730u}, {22, 0x002C9898u}, {23, 0x002CDF78u}, {24, 0x002C33E0u},
     {25, 0x002D74E0u}, {26, 0x002C4A60u}, {30, 0x002CB0E0u}},
};
constexpr Disc kNtsc2 = {
    "func_L00_00330240", "func_L00_002ADF18", 0x00189E20u, 0x00138180u,
    {{0, 0x002C4560u}, {1, 0x002BEEA8u}, {2, 0x002C7A60u}, {3, 0x002C7288u}, {4, 0x002E7F28u}, {5, 0x002DCDE0u},
     {6, 0x00303DE0u}, {7, 0x002BE988u}, {8, 0x002D31F8u}, {9, 0x002C3818u}, {10, 0x002DF2E0u}, {11, 0x002D9208u},
     {12, 0x002C8DD8u}, {13, 0x002CF1F8u}, {14, 0x002CBEE0u}, {15, 0x002DD3E0u}, {16, 0x002C0E50u}, {17, 0x002C5778u},
     {18, 0x002E02E8u}, {19, 0x002C4708u}, {20, 0x002D79B0u}, {22, 0x002C9B20u}, {23, 0x002CE200u}, {24, 0x002C3660u},
     {25, 0x002D7760u}, {26, 0x002C4D60u}, {30, 0x002CB260u}},
};
constexpr Disc kPal = {
    "func_L00_003310F0", "func_L00_002ADD88", 0x00189EA0u, 0x00138200u,
    {{0, 0x002C4480u}, {1, 0x002BEC60u}, {2, 0x002C7900u}, {3, 0x002C7068u}, {4, 0x002E7DA8u}, {5, 0x002DCC80u},
     {6, 0x00303C80u}, {7, 0x002BE8C8u}, {8, 0x002D3078u}, {9, 0x002C3708u}, {10, 0x002DF180u}, {11, 0x002D9038u},
     {12, 0x002C8C58u}, {13, 0x002CF0A0u}, {14, 0x002CBD80u}, {15, 0x002DD300u}, {16, 0x002C0CB0u}, {17, 0x002C5620u},
     {18, 0x002E01E0u}, {19, 0x002C45D0u}, {20, 0x002D7920u}, {22, 0x002C99C8u}, {23, 0x002CE0A8u}, {24, 0x002C3500u},
     {25, 0x002D7600u}, {26, 0x002C4C80u}, {30, 0x002CB280u}},
};

}  // namespace

const Disc* disc_for(std::string_view version) {
    if (version == "ntsc") return &kNtsc;
    if (version == "ntsc2") return &kNtsc2;
    if (version == "pal") return &kPal;
    return nullptr;
}

void MidAirLongJump::connect(openrac::Mod& mod, const Disc& disc) {
    m_mod = &mod;
    m_disc = &disc;
    m_pressed_within = mod.required_function<PressedWithin>(disc.pressed_within);
    m_slot_item = mod.required_function<SlotItem>(disc.slot_item);
    // Ratchet & Clank's tick counts are its NTSC frames; on PAL (50 a second) fewer, as its
    // scale_ticks makes them.
    m_pal = mod.version() == "pal";
}

int MidAirLongJump::ticks(int ntsc) const { return m_pal ? (ntsc * 5 + 3) / 6 : ntsc; }

int MidAirLongJump::pressed_within(std::uint32_t mask, int frames, int* age) const {
    if (age == nullptr) {
        return m_pressed_within(static_cast<int>(mask), frames, 0);
    }
    const openrac::StackFrame frame(*m_mod, 4);
    m_mod->memory().write<std::int32_t>(frame.address(), -1);
    const int got = m_pressed_within(static_cast<int>(mask), frames, static_cast<int>(frame.address()));
    *age = m_mod->memory().read<std::int32_t>(frame.address());
    return got;
}

// The loaded level's state setup, or null (a level the table has not, or whose place holds no
// function): then the mod does nothing there.
MidAirLongJump::Setup MidAirLongJump::setup_here() {
    const int level = m_mod->loaded_level();
    if (level == m_level) {
        return m_setup;
    }
    m_level = level;
    m_setup = nullptr;
    for (const LevelPlace& p : m_disc->setup) {
        if (p.level == level && p.address != 0) {
            m_setup = m_mod->function_at<Setup>(p.address);
            char line[160];
            std::snprintf(line, sizeof line, "level %d: the state setup at 0x%08X %s", level,
                          static_cast<unsigned>(p.address), m_setup != nullptr ? "found" : "MISSING: the move is off here");
            m_mod->info(std::string("Mid-Air Long Jump: ") + line);
            break;
        }
    }
    return m_setup;
}

// Before the hero's tick: Ratchet & Clank's mid-air entries.
void MidAirLongJump::before_tick() {
    if (!m_enabled) {
        return;
    }
    const openrac::Memory m = m_mod->memory();
    const std::uint32_t hero = m_mod->relocate(m_disc->hero), pad = m_mod->relocate(m_disc->pad);
    const std::uint32_t state = m.read<std::uint32_t>(hero + kHeroState);
    const bool falling = state == kFall || state == kReleaseFall;
    if (!in_jump_state(state) && !falling) {
        return;
    }
    if (m.read<std::int16_t>(hero + kHeroPackDisabled) != 0 || m_slot_item(kPackSlot) != kThrusterPack) {
        return;
    }
    const std::uint32_t held = m.read<std::uint32_t>(pad + kPadHeld);
    const bool r_held = (held & (kR1 | kR2)) != 0;
    const std::int32_t timer = m.read<std::int32_t>(hero + kHeroTimer);
    bool go = false;
    if (in_jump_state(state)) {
        go = r_held && (state == kDoubleJump || timer > ticks(9)) && pressed_within(kCross, ticks(8)) != 0;
    } else {
        int x_age = -1, r_age = -1;
        const bool both = pressed_within(kCross, ticks(9), &x_age) != 0 && pressed_within(kR1 | kR2, ticks(9), &r_age) != 0;
        const int apart = x_age > r_age ? x_age - r_age : r_age - x_age;
        const bool x_now = (m.read<std::uint32_t>(pad + kPadPressed) & kCross) != 0;
        go = both && apart < ticks(8) && r_held && x_now &&
             (m.read<std::uint8_t>(hero + kHeroPastApex) == 0 || m.read<float>(hero + kHeroGround) > 1.5f);
    }
    if (!go) {
        return;
    }
    const Setup setup = setup_here();
    if (setup == nullptr) {
        return;
    }
    const float ground = m.read<float>(hero + kHeroGround);
    setup(static_cast<int>(kLongJump), 1);
    char line[200];
    std::snprintf(line, sizeof line, "long jump from state 0x%X at tick %d, %.2f above the ground (now state 0x%X)",
                  static_cast<unsigned>(state), static_cast<int>(timer), ground,
                  static_cast<unsigned>(m.read<std::uint32_t>(hero + kHeroState)));
    m_mod->info(std::string("Mid-Air Long Jump: ") + line);
}

}  // namespace mid_air_long_jump::rac2
