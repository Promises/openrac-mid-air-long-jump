# Changelog

## 1.1.0

- **Up Your Arsenal:** the mid-air long jump now works there too, with the same rules as in Going
  Commando: from a jump after its first moments, from a double jump, and from a fall.
  - Equip the Thruster-Pack on the pause menu's GADGETS page. A new game starts with the Heli-Pack.
  - It needs an OpenRAC with the hook points `rac3.player.update` and
    `rac3.player.enter_move_state` (any release after 1.2.0, or the
    development version 1.2.1-dev.1048941 or newer). On an older OpenRAC the mod does
    not load in Up Your Arsenal, and the game plays as without it.
- **New setting, Up Your Arsenal only:** "Half speed from high up" (on). On: the jump goes at half
  speed more than 1.4 above the ground, as in the first two games. Off: Up Your Arsenal's own speed
  at any height.
- Going Commando is unchanged.

## 1.0.0

- The first Ratchet & Clank's mid-air Thruster-Pack long jump in Going Commando.
