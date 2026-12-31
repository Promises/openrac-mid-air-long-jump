# Mid-Air Long Jump

An OpenRAC native mod for Ratchet & Clank: Going Commando and (since 1.1.0) Up Your Arsenal. It
brings back the first game's Thruster-Pack long jump in mid-air. With the Thruster-Pack on, hold R1 (or R2) and press X during
a jump, a double jump or a fall, and Ratchet thrusts forward, as in Ratchet & Clank.

Requested in the OpenRAC Discord.

## How to use it

- Equip the **Thruster-Pack**. In Up Your Arsenal: on the pause menu's **GADGETS** page (a new
  game starts with the Heli-Pack).
- In the air, **hold R1 (or R2) and press X**.
  - From a jump: after its first moments (9 frames).
  - From a double jump: at any time.
  - From a fall: before the jump's peak, or when high above the ground.
- Higher than 1.4 above the ground, the jump goes at half speed, as in the first game.
- X without R1 still gives the hover and the glide. On the ground, R1 + X and the long jump
  are unchanged.

## What it does

Going Commando still has the whole Thruster-Pack long jump: its state, setup, animation,
flames, afterimage and landing. Its setup even handles being started in the air: it halves the
forward speed when Ratchet is more than 1.4 above the ground and takes off later. Only the first
game's mid-air entries were removed.

The mod puts them back with Ratchet & Clank's own rules (its `HeroL01_UpdateStateTransitions`,
which is the same in every level):

- **From a jump** (jump, running jump, flip, the Thruster-Pack's high jump, ledge jump): after
  its first 9 ticks, or **from a double jump** at any time. R1 or R2 must be held, and X pressed
  in the last 8 ticks.
- **From a fall**: X and R1/R2 both pressed in the last 9 ticks, less than 8 ticks apart. R1/R2
  must be held and X pressed now. It works before the jump's peak, or when Ratchet is more than
  1.5 above the ground.
- **Only with the Thruster-Pack** on and not switched off. The Heli-Pack, the Hydro-Pack and the
  Thruster-Pack's hover (X held without R1) are unchanged.

There is no limit per jump. As in the first game, a long jump that runs out into a fall can be
followed by another.

The move itself is the game's own. The mod starts it through the loaded level's own state setup,
as the game's own controls do. Each group of levels has its own copy of that setup, and the mod
knows where each one is for every level and disc (`src/rac2.cpp`). In a level it does not know,
the game is unchanged and the log says so.

### Compared with Ratchet & Clank

Measured with the same input in both games:

- **Forward speed:** the same, about 11 units per second, or about 5.5 from high up.
- **Height:** in Going Commando, Ratchet sinks a little (about 0.1) before take-off and peaks
  about 0.45 above the take-off point. In the first game he peaks about 0.5 above it. This comes
  from Going Commando's own code for the move, which the mod does not change.

## Up Your Arsenal

Up Your Arsenal keeps the move too (its state 0x10), with one entry from the air: R1 in a jump's
first 2 ticks (3 on NTSC-U), and none from a fall or a double jump. The mod adds the first game's
rules there on two hook points: `rac3.player.update` (before the hero's whole update) and
`rac3.player.enter_move_state` (the game's own change of state, the loaded level's copy). Up Your
Arsenal's setup never halves the speed high up; the setting "Half speed from high up" does, as the
first two games do. The port runs both discs at 60 ticks a second, so the first game's tick counts
stand as they are.

It needs an OpenRAC with those two hook points (any release after 1.2.0, or the development version 1.2.1-dev.1048941 or newer). On an older
OpenRAC the mod does not load in Up Your Arsenal: the log says it needs
`rac3.player.enter_move_state`, and the game plays as without it. Going Commando is not affected.

## Settings

| Setting | Default | What it does |
|---|---|---|
| Mid-air long jump | On | Off: the game as it was. |
| Half speed from high up (Up Your Arsenal) | On | On: half speed more than 1.4 above the ground, as in the first two games. Off: Up Your Arsenal's own speed at any height. |

## Requirements

OpenRAC with the hook point `rac2.player.update` (mod interface 1.41 or later).

## Tested

Run in the game on Going Commando **NTSC-U v2.00** (scripted runs and play):

- The long jump fires from a jump, a double jump (half speed) and a fall, with R1 or R2. It
  fires in levels 1 to 4, 6, 7, 9, 11, 12, 13, 16 and 18 to 20. Between them, these levels
  use every copy of the state setup except level 8's.
  - Level 8 (Tabora) was not run: the scripted start never reached control.
  - Levels 22 and 23 (the Giant Clank orbits) have no Ratchet to jump.
- Nothing changes with the Heli-Pack, the Hydro-Pack, the Thruster-Pack switched off, or the
  setting off.
- X without R1 (hover and glide) and R1 + X on the ground (high jump and long jump) behave the
  same with the mod on and off.
- Landing, the wall bonk and falling into the void end the jump as in the game.
- Run together with Spiral Weapon Wheel 2.0.0 and stadia-icons: all load, the wheel opens, and
  the long jump still fires after the wheel was used, including when the wheel was opened in
  mid-air.

**NTSC-U v1.01 and PAL:** supported but not run yet. Their addresses were read from the
decompilation the same way as v2.00's. When the port has no function at a level's address,
the log says "MISSING" and the move is off in that level.

**A gameplay mod:** in multiplayer, every player in the game needs it.

## Build

```sh
python3 tools/fetch_sdk.py          # the SDK that sdk.lock pins, into .sdk/
cmake -S . -B build -G Ninja
cmake --build build
python3 .sdk/openrac-mod-sdk-*/tools/package_mod.py build/package/mid_air_long_jump
```

A tag `v<version>` makes the build workflow (`.github/workflows/build.yml`) build every platform
(Windows, Linux x86_64 and arm64, macOS arm64 and x86_64, Android arm64) and publish the release.

## License

MIT (LICENSE).
