# Mid-Air Long Jump

The first Ratchet & Clank's Thruster-Pack long jump in mid-air, back in Going Commando and (new in
1.1.0) in Up Your Arsenal.

Requested in the OpenRAC Discord.

## How to use it

- Equip the **Thruster-Pack**.
  - Going Commando: once you have it, as in the game.
  - Up Your Arsenal: on the pause menu's **GADGETS** page. A new game starts with the Heli-Pack.
- In the air, **hold R1 (or R2) and press X**, and Ratchet thrusts forward:
  - from a jump, after its first moments;
  - from a double jump, at any time;
  - from a fall, before the jump's peak or when high above the ground.
- Higher than 1.4 above the ground, the jump goes at half speed, as in the first game.

## What it does

Both games kept the whole Thruster-Pack long jump: the move, its flames, its landing. Only the
first game's mid-air entries were removed (Up Your Arsenal keeps one: R1 in the first instant of a
jump). The mod restores them with Ratchet & Clank's own rules, and the game does the rest: its
speed, height, flames and landing.

- X without R1 still gives the hover and the glide.
- On the ground, the high jump and the long jump are unchanged.
- The Heli-Pack and the Hydro-Pack are unchanged.
- There is no limit per jump. As in the first game, a long jump that runs out into a fall can be
  followed by another.

Compared with the first game, the speed is the same. The jump rises a little less (about 0.45
instead of 0.5), which comes from each game's own code for the move.

## Settings

- **Mid-air long jump** (on): off gives the game as it was.
- **Half speed from high up** (on; Up Your Arsenal only): on, the jump goes at half speed more than
  1.4 above the ground, as in the first two games; off, at Up Your Arsenal's own speed at any height.

## Versions

- **Going Commando:** tested in the game on NTSC-U v2.00, in 14 of Ratchet's levels. NTSC-U v1.01
  and PAL are supported but not run yet: their addresses come from the decompilation.
- **Up Your Arsenal:** tested on PAL and NTSC-U on Veldin and Florana.
  - It needs an OpenRAC with the hook points `rac3.player.update` and
    `rac3.player.enter_move_state` (any release after 1.2.0, or the
    development version 1.2.1-dev.1048941 or newer).
  - On an older OpenRAC the mod does not load in Up Your Arsenal: the game's log says it needs
    those hook points, and the game plays as without it. Going Commando is not affected.

A gameplay mod: in multiplayer, every player in the game needs it.
