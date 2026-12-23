# Mid-Air Long Jump

An OpenRAC native mod for Ratchet & Clank: Going Commando: Ratchet & Clank's Thruster-Pack long
jump in mid-air, back. With the Thruster-Pack on, hold R1 (or R2) and press X during a jump, a
double jump or a fall, and Ratchet thrusts forward in the long jump, as in the first game.

## What it does

Going Commando still has the Thruster-Pack long jump (its state, setup, animation, flames,
afterimage and landing), and its setup still handles being started in the air: the forward speed
is halved when he is more than 1.4 above the ground, and the take-off comes later. Only the
first game's mid-air entries are gone. The mod puts them back, with Ratchet & Clank's own rules
(its `HeroL01_UpdateStateTransitions`, the same in every level copy):

- **From a jump** (jump, running jump, flip, the Thruster-Pack's high jump, ledge jump): after
  its first 9 ticks, or **from a double jump** at any time: R1 or R2 held, X pressed in the last
  8 ticks.
- **From a fall**: X and R1/R2 both pressed in the last 9 ticks less than 8 apart, R1/R2 held and
  X pressed now, before the jump's peak or more than 1.5 above the ground.
- Only with the Thruster-Pack on and not switched off. The Heli-Pack, the Hydro-Pack, the
  Thruster-Pack's hover (X held, without R1) and the Charge Boots are as they were.

The move itself is the game's: the mod starts the state through the loaded level's own state
setup, as the game's decider does. Each group of levels has its own copy of that setup; the mod
has each one's place for every level and disc (`src/rac2.cpp`), and a level it does not know
keeps the game as it was (the log says so).

## Settings

| Setting | Default | What it does |
|---|---|---|
| Mid-air long jump | On | Off: the game as it was. |

## Requirements

OpenRAC with the hook point `rac2.player.update` and mod interface 1.41. Going Commando NTSC-U
(v1.01 and v2.00) and PAL.

**A gameplay mod**: in multiplayer, everyone in the game needs it.

## Build

```sh
python3 tools/fetch_sdk.py          # the SDK sdk.lock pins, into .sdk/
cmake -S . -B build -G Ninja
cmake --build build
python3 .sdk/openrac-mod-sdk-*/tools/package_mod.py build/package/mid_air_long_jump
```

## License

MIT (LICENSE).
