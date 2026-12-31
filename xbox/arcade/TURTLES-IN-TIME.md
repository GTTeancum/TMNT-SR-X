# Turtles in Time: how the arcade game is laid out

Notes for the second campaign, read from the player's own `tmnt2.zip` (UK 4-player version UAA). Levels 1 to 5 are built.
Addresses are in the 68000 program: `063uaa02.e8`/`063uaa03.g8` interleaved at 0, `063uaa04.e10`/`063uaa05.g10` at 0x40000.
"Seen" means drawn from the ROMs; "expected" means it follows from the level it's in, not yet drawn.

## Levels

| Level | Length (front layer, pixels) | List entries | Boss (object kind) |
| --- | --- | --- | --- |
| 1 Big Apple, 3 AM | 2560 | 146 | Baxter (`15`, seen) |
| 2 Alleycat Blues | 2560 | 284 | Metalhead (`16`, seen) |
| 3 Sewer Surfin' | 4096, repeats; 32768 in all | 472 | None: half a minute of Pizza Monsters (`74`, seen) |
| 4 Prehistoric Turtlesaurus | 2560 | 221 | Cement Man (`17`, seen) |
| 5 Skull and Crossbones | 2560 | 201 | Tokka and Rahzar (`1b`, `1c`, seen) |
| 6 Bury My Shell at Wounded Knee | 4352 | 231 | Leatherhead (`77`, seen) |
| 7 Neon Night-Riders | 512, repeats | 438 | Krang (`13`, `14`, seen) |
| 8 Starbase | 4352 | 283 | A pink saucer (`82`, seen; Krang's, expected) |
| 9 Technodrome | 768 | 1 | Super Shredder (`1d`, seen) |

## Data

- Current level `0x104121`, area `0x104120` (areas 0-8 are levels 1-9; area 9 is another picture).
- **Pictures**: 18 bytes an area, back layer `0x46ba2`, front layer `0x46c56`: map, blocks, how it scrolls (2 bytes),
  map changes, scroll changes. A map is two words (first row, bytes a row), then words that are offsets into the blocks.
  A block is 4x4 tile numbers and a color word. The front layer of levels 1, 2, 4, 5 and 8 has see-through parts
  over a back layer that moves at its own speed.
- **Walls**: the word after a block's color is an offset into `0x465d2`: 4x4 bytes, one a tile. 0 is floor, `4`, `8`, `c` and
  `10` are closed.
- **Tile banks and colors**: 8 bytes a level at `0x63fc`; bytes 5 and 6 are the banks. Colors: `0xa74c` has a list per
  level with eight groups: text, back, front, then sprites 0, 16, 96, 80, 112. Level 4's front layer turns to the second
  half of its list (loaded with the sprites, at 96) from the cave on: the desert is the jungle's tiles in other colors.
- **Tiles**: `063b12` + `063b11`, 8x8. **Sprites**: `063b09` + `063b07`, then `063b10` + `063b08`, 16x16, in rows of 8.
- **Enemy lists**: `0x35b40`, 8 bytes an entry: x, y, height, flags (`80` comes from the left, `60` which slots,
  `1f` lowest difficulty), kind, setting. Entries wait for the scroll position, as in the first game. How many soldiers
  may be out at once is by level and difficulty at `0x46e72`.
- **Object kinds**: `0x47684`, up to 0x91. Each has a table of states, with its start-up in the long before it.
  Objects are 0x60 bytes: kind +2, state +4, x/y/height +c/+e/+10, animation +20, shadow +24, player it's after +38.
- **Animation frames**: 8 bytes: time, pieces minus one, address of the pieces, end mark. A piece is tile, color and size, x, y.

## Object kinds, named from their pictures

| Kinds | What |
| --- | --- |
| `0`-`b`, `12` | Foot Soldiers by weapon and color |
| `c`-`11` | Stone warriors with different weapons (`c` none, `d` a girder, `e` a hammer, `f` a gun) |
| `18` | Soldiers on surfboards (level 3) |
| `19`, `1a` | Walking gun machines and hoverboard soldiers (level 7) |
| `35` | Tree trunks and rocks in front (level 4) |
| `37` | Pizza; with `80` in its setting a bomb pizza, that sets whoever takes it spinning |
| `45`, `47` | Lightning flash (left out) and a crate of fireworks (level 5) |
| `54` | Foot Soldier with a bow (level 5) |
| `38`, `46` | Wrecking ball, exploding barrel (level 1) |
| `39`, `3a` | Barrels |
| `4c`, `48` | Giant Krang and his eye beams (level 1) |
| `50` | Elevator door that lets soldiers out (level 1) |
| `7a`, `7b` | Cable that soldiers ride (level 1) |
| `30`, `31` | Hydrant and its water jets |
| `32`, `33` | Barricade and cone |
| `40`, `5c` | Planks over a hole, and the hole that takes whoever walks on them (level 2) |
| `58`, `59` | Boxing robots, on treads and on a skate |
| `81` | Door that lets out stone warriors two by two (level 2) |
| `3d`-`3f` | Sewer: pillars in front, spiked mines, spiked poles from the ceiling |
| `41`, `74` | Pizza Monster, and the last wave of them |
| `36` | Loose planks that spring up under a foot (level 5) |
| `3b`, `3c` | Ropes in front, and masts (level 5) |
| `42` | Stalactites that fall on whoever's under them (level 4) |
| `43`, `4a` | Pteranodon with an egg to drop, and the egg (level 4) |
| `53` | Fire-breathing dinosaur with a rider (level 4) |
| `7e`, `7f` | Pteranodon carrying a soldier in, and a soldier out of the swamp (level 4) |
| `27` | The lump Cement Man throws |
| `5e` | Horse (level 6) |
| `55`, `5a`, `5d` | Shredder statue and round robots (level 8) |

Not identified yet: `49`, `4b`, `56`, `73`, `7d`, `80`.

## Bosses and Shredder's Revenge sprites

SR has Baxter, Metalhead, Tokka, Rahzar, Leatherhead, Krang and Super Shredder.
It has **no Cement Man**. SR's Baxter is the fly with the fist gun, as here. The others' moves are not compared yet.

## What carries over from the first campaign

- As is: scroll-driven lists, slot limits, SR bodies for arcade objects, hits and scoring, area ends, the campaign menu.
- New reader needed (`tmnt2_rom.py`): different map, sprite and color formats, all worked out above.
- New in the engine: two background layers at different speeds, and levels that scroll by themselves (3 and 7).
- New in C: bosses, dinosaurs, sewer and hoverboard hazards. Throwing soldiers at the screen would be a new move.
