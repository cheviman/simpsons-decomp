# The 2 players Japan version against the 2 players World one

What MAME's `simpsons2pj` (program 072-s02/t01/213/212, sound 072-g03) changes from `simpsons2p` (g02/p01/013/012, the
same g03). Both have the same graphics, samples, select screen, seats and test mode; the Japan version is the World
one's program rebuilt with its own texts, balance and fixes. Each point says where it shows: the places are the Japan
version's, the World version's in parentheses, from `build/versions/simpsons2p|simpsons2pj/listing/simpsons.s` and
`symbols.txt` (`tools/match_version.py rom/simpsons2pj.zip --from simpsons2p`).

## Texts

- The export warning only: "THIS GAME IS FOR USE IN JAPAN ONLY. IF THIS PRODUCT IS SOLD, EXPORTED OUTSIDE JAPAN, WE,
  KONAMI INDUSTRY CO., LTD. WILL NOT WARRANT..." (`game_texts` entry 14), where the World version says "IN ASIA EXCL.
  JAPAN". The program's other texts are the same; the speech balloons are sprites, the same in every set, and the
  Japan version shows the English ones ("Hey, no fair!", "Ha, ha, made you look!").

## Fixes and behaviour

- **The hat goon's hat no longer comes back.** In the World version the thrown hat is a boomerang: the hat's states
  (`goon_hat_burst_states`, 8 there: 02BF2F) go on from `goon_hat_throw_start` to `goon_hat_turn_back` (after 32 frames it
  turns back towards its thrower) and `goon_hat_return`, and the goon keeps the hat's object in its field 40
  (`hat_goon_throw_release` 0292BC "STU #$40,X"), then in `hat_goon_throw_wait` (0292C8) ends its throw as soon as that
  object's slot is free or, 48 frames later, catches it (animation AC). In the Japan version the hat's states are 6
  (02BEE6): after `goon_hat_throw_start` it is `goon_hat_done`, so it flies straight on; the goon keeps no pointer to it
  and, 16 frames after the throw (0292BC "LDA #$10"), takes the catch pose (0292C5) whatever the hat does.
  `goon_hat_turn_back` and `goon_hat_return` are still in the program, with no way to them.
- **The stage 3 wandering zombie is out**: its slot in bank 18's jump table (030021) jumps to a bare RTS (030057) and its
  runner's place holds a new routine's slot (030054); its hit routine and tables are left with nothing reaching them.
- **The ending goes to the game over**: the ending's phases are two (`step_ending`, table 07E763); the second
  (`ending_run`, 07AEEE) runs the ending scene and then clears the layers, queues the GAME OVER music (9200) and puts the
  game in its game over phase (mode_phase 3), where the World version's `ending_end` cleared the objects and ended the
  game itself.
- **Score by enemy**: `score_additions` (07E3CD, `add_score`) has 11 entries, BCD 0 1 2 3 5 10 20 30 50 100 200; the World
  version's only 0 and 1. The goons' setups give 2 points' entry where the World version's give 1 (`bomb_goon_setup`,
  `hat_goon_setup`, `umbrella_goon_setup`, `shovel_goon_setup`, `fat_goon_object_setup`, `fat_goon_base_object_setup`:
  their `points` byte 01 -> 02).
- **A new hit kind and two new reactions for enemies**: the hit kinds (`enemy_hit_kind_reactions`, 07F0F0) are 5, the
  World version's 4; the fifth (07CD26) puts the enemy in reaction 0D or 0E (by its facing), which the reactions' table
  (07F647, by field 28) has of its own: 15 entries, 13 there.
- **Objects moved between banks** (their code the same, their slots in the jump tables changed): the kid in sunglasses
  (5280 type 2A) from bank 1B to bank 14 (bank 1B's slot 036021 there, bank 14's 02807E here), the rabbit and the rising scenery from bank 16 to bank
  19, the woman in apron's device from bank 16 to bank 1B (a new type 26). The car whose doors let enemies out (type 12)
  keeps bank 1B's slot with its code rewritten.
- **New objects**: in the slots the World version had spare and after the last of banks 14, 16, 17, 18, 19 and 1A (bank
  1A's new slot 0 runs an object with 17 records of 4 bytes at 035F34). To be named.

## Balance

- Enemies hurt more: in the scenarios a character can lose two lives in 300 frames (the World version's scripts keep
  them up every 300 frames; the Japan version's need every 40).
- The bosses last longer: Mr. Burns falls about frame 39100 of the stage 8 scenario, the World version's about 30000;
  stage 4's man in pink (the pool room) waits with his arms crossed until a player walks down the room, where the World
  version's players' wander is enough.
- The Krusty balloon takes 3 hits a round (`krusty_balloon_hit_limits_by_players` 03 03 03 03; there 05 05 05 05), and
  attacks from further (`krusty_balloon_check_over_target` CMPD #$0050, there #$0040; `krusty_balloon_aim` B0/50, there
  C0/40).
- The goons wait longer between strikes with three players or more (`goon_strike_waits_by_players` and
  `fat_goon_strike_waits_by_players` 04 04 03 03 02, there 04 04 02 01 01; `shovel_goon_close_strike_waits_by_players`
  04 04 03 02 02, there 04 04 02 01 01; the far ones 08 08 06 04 04, there 08 08 04 02 02).
- The wrestler (stage 1's boss) speeds up with the rank (`wrestler_speeds_by_rank` 20 ... 36, there 20 all along).
- The Dreamland boss changes form at a higher vitality (`object_1a_levels`, 4 rows of 5 by players: CF CF BF AF 9F ...,
  there BF BF 9F 7F 5F ...).
- An enemy wave more (bank 15's enemy waves: 14 spawns, there 13) and other spawn lists (`object_15_spawn_lists_5` to
  `_11`).
- The football player (stage 4's boss): 03C619 "LDD #$003C; BRA" over the World version's "LDD #$0040", and
  `football_player_run` CMPA #$08 (there #$0C).
- The bear (stage 5's boss): `bear_walk` CMPD #$8000 (there #$3000) and `bear_knocked_down` 11/0D/15 (there 0F/0C/14).

Still to read: the other functions whose code changed (193 by name, `build/versions/work/step7/diff_2p_2pj.txt`), the
data tables whose values changed (`balance.txt` there), and what each new object is. Some changed constants are object
types renumbered by the new ones (the players' 0D -> 0F, 0B -> 0D, 0C -> 0E), not balance.
