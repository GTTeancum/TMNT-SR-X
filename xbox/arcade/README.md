# Bonus arcade campaigns

The arcade games' levels, enemy lists and boss behavior, with Shredder's Revenge (SR) characters, sprites and combat.
Everything runs as native C in the shared engine: no emulation. Everything taken from the arcade comes from the
player's own ROM sets (`tmnt.zip`, World 4-player version X; `tmnt2.zip`, Turtles in Time, UK 4-player); nothing from
them is in this repository. TMNT Arcade is complete, all ten areas. So is Turtles in Time, all nine levels.

The Manhattan Project (TMNT III on the NES, USA) is added the same way, from its `.nes` file, with places drawn
anew in SR's manner. All eight levels are in.

| File | What it does |
| --- | --- |
| `tmnt_rom.py` | Reads level art, walls, enemy lists and sprites from the ROMs |
| `areas.py` | The ten areas as levels: picture, floor, camera path, music |
| `tmnt2_rom.py`, `time_areas.py` | The same two for Turtles in Time |
| `sprites.py` | The arcade objects' animations, found by the addresses `hazards.c` and `bosses.c` name |
| `build_campaign.py` | Turns it all into the port's stages (Stage 21 to 30; Turtles in Time's from 41, The Manhattan Project's from 61) |
| `boss_colors.py` | The bosses' arcade colors, for the campaigns' stages only |
| `hero_colors.py` | More colors for the heroes at the character select; run it after the game's conversion |
| `arcade.c` | The arcade's level logic: scroll-driven lists, slot limits, difficulty rank, when an area ends |
| `bossrush.c` | Boss Rush: each level begun at its boss, for all three campaigns |
| `actors.c` | The arcade's objects: animation steps, hits, damage, and the engine bodies that show them |
| `hazards.c`, `bosses.c` | What each hazard and boss does, frame by frame, as the arcade's own code has it |
| `time.c` | Turtles in Time's hazards and bosses, the same way |
| `manhattan.py`, `manhattan_art.py` | The Manhattan Project: its enemy lists from the ROM, and its places, drawn by the script out of SR's own textures |
| `manhattan_places.py`, `manhattan_figures.py` | The same from level 3 on: places, and whoever and whatever SR doesn't have |
| `manhattan_story.py` | Its story pictures and words, read from the ROM |
| `manhattan.c`, `manhattan_levels.c`, `manhattan_bosses.c` | Its scenery, soldiers and bosses, the same way |
| `modpack.py` | Other art for it from a separate pack, blank sheets for one, and a check |
| `scenes.py`, `film.c` | The scenes without players: the intro, the pictures between areas and both endings, drawn from the ROMs, and what plays them |
| `arcade-test.c` | PC check: every area played through by one to four stand-in players |
| `playtest.c` | A test build that plays the campaigns by itself, with one to four players |
| `TURTLES-IN-TIME.md` | How the second arcade game is laid out, for its campaign |
| `../patches/arcade.patch` | The engine's hooks, the campaign choice under Arcade Mode, Boss Rush in the main menu, areas that run on without a score screen |

Rule: arcade behavior is kept; SR sprites are used where a move fits, the arcade's own where none does.

## Boss Rush

In the main menu, under Arcade: a campaign's bosses one after another, for one player or up to four.

| Campaign | Fights |
| --- | --- |
| Shredder's Revenge | All 16 episodes' last bosses, and General Traag in episode 13 and the Statue of Tyranny in 16 on the way |
| TMNT Arcade | The areas that have a boss: 2 to 5 and 8 to 10 |
| Turtles in Time | All nine levels; level 3's is its last wave of Pizza Monsters, as in the arcade |
| The Manhattan Project | Every boss, Rocksteady to Super Shredder |

- Lives, score and continues are Arcade Mode's and carry over. Health is full again at each boss.
- A game over that's continued starts at the same boss.
- The only score screen is after the last boss; its time is the whole run's.
- Then the credits, or the arcade campaign's own ending. Arcade Mode's achievements for finishing it aren't given.
- The bosses are as in their levels, with whoever they bring along. Only episode 3's first meeting with the Turtle
  Tenderizer is left out: it comes back at the end.

## Colors

Shredder's Revenge's own sprites, with other palettes. The sets follow the look of well-known color mods, but are made
here: no mod's files are used.

| Set, in the order the character select has them after the game's own | Who has it |
| --- | --- |
| Turtles in Time Colors (the SNES game's, a green for each turtle) | The turtles |
| Mirage Comic Colors | The turtles, April, Splinter, Casey |
| Mirage Comic Colors, own masks | The turtles |
| 1987 Cartoon Colors | The turtles, Casey |
| Arcade Colors (read from `tmnt.zip`) | The turtles |
| Turtles in Time Colors, arcade (read from `tmnt2.zip`) | The turtles |

    python xbox/arcade/hero_colors.py tmnt.zip tmnt2.zip --game <PC game dir> --work <converter work dir> --data <TMN3DS data dir>

The bosses have their arcade colors in the two campaigns; SR's own story keeps its own. Granitor's boots stay the color of
his helmet (one color in SR's palette, two in the arcade), and TMNT Arcade's Krang is SR's as he is.

## Art packs for The Manhattan Project

Its pictures can come from a separate pack, a folder or a zip with a `pack.json` and PNG sheets. No pack is included, and
what a pack leaves out keeps the campaign's own picture. Timing, movement and hit boxes never change.

- `modpack.py names --game <PC game>`: the sprites a pack can replace, and how many frames each has
- `modpack.py template <folder> --game <PC game>`: blank sheets with each frame's size, origin and body marked
- `modpack.py check <pack> --game <PC game>`: everything that's wrong with a pack
- `build_campaign.py ... --pack <pack>`: converts with it

Panels (400x240) can be shown before any stage from 61 to 75, or after the last one (76). Soldiers and bosses that use SR's
own sprites can't be replaced, nor can levels 1 and 2's objects. Whoever makes a pack needs the rights to its art.

## The gap list: where SR falls short

Shown with the arcade's own sprites, because SR has no match:

| Arcade | Where |
| --- | --- |
| Baxter Stockman's flying pod | Area 3 (sewer) |
| Krang's loose head as he escapes, Shredder's fourth and later doubles | Area 9 |
| Soldiers coming out of doors, manholes, windows and water (SR soldiers once they're out) | Everywhere |
| Soldiers on skateboards | Area 6 |
| Choppers and their shots and bombs | Area 6 |
| Foot Soldiers driving by in open cars | Area 5 |
| Flying bugs with guns | Area 7 |
| Splinter, tied up or carried by Mousers, then free | Area 7 |
| April against the desk, and Shredder carrying her off | Area 1 |
| April tied up by the lift, then free; the Party Wagon | Area 4 |
| Every hazard and prop: fire, Rocksteady's drill, giant balls, elevator doors, lamps, hydrants, signs, cones, drums, presses, mines, tires, wall guns, laser gates, freezing hands, jets | Everywhere |
| All bullets, bolts, missiles and explosions | Everywhere |

Characters to redraw in SR's style later (the arcade's own until then; SR's nearest poses were looked at and don't fit):

| Character | Frames |
| --- | --- |
| April in her apartment | 2 |
| Shredder carrying April off (and his walk in, to change with it) | 10 |
| April tied up in the car park, then waving | 4 |
| Splinter tied up, carried by Mousers and set free | 12 |
| Baxter Stockman in his pod | 10 |
| Krang out of his body | 8 |
| Choppers and their pilots | 2, in two colors |

SR sprites used, with a stand-in for one move:

| Boss | Stand-in |
| --- | --- |
| Rocksteady | His punch is shown as his kick |
| Bebop | Nothing missing |
| Granitor | His flamethrower is shown as a punch pose |
| Tragg | Nothing missing |
| Krang | His missile launch is shown as his ground slam |
| Shredder | Nothing missing |

Not the arcade's yet:

| What | Now |
| --- | --- |
| Foot Soldiers, Mousers and Roadkill Rodneys once in the fight | SR's own fighting behavior |
| Arcade music and voices | SR's |
| Area 3's object `a4` | Not identified, left out |
| Soldiers in hiding (doors, corners, windows, manholes, water) | The arcade's sprites in the colors of the Shredder's Revenge soldier each becomes; the dynamite thrower stays one, where the arcade's turns ordinary |
| Boss sizes | Shredder's Revenge's own: Rocksteady stands 116 pixels tall, the arcade's 74; the turtles match |
| How low anyone walks in the two burning rooms | The flames' edge; the arcade lets them wade in, hidden to the waist |
| The intro, April's capture and the story picture after it | In, with SR's music and voices |
| Area 7: Splinter carried off, the drill and its flying bugs, his rescue and the picture after it | In, with SR's music and voices |
| Moving scenery: the shop's television, the cars, the bridge, the factory's girders, the platform down the shaft | In, from the arcade's own pictures |
| The bend at the end of area 6's road | Left out |
| Speech bubbles during play (April's "help", the television's, the bosses' lines) | Left out |
| April's captors after area 3, the Party Wagon and her thanks after area 4, the crash after area 6 | In, from the arcade's own pictures, with SR's music and voices |
| Her thanks go to the best score | If that's not one of the turtles, Leonardo gets them |
| The other players looking on as she does | Left out |
| The ending: the way out, the Technodrome's end, the epilogue, the staff | In, from the arcade's own pictures, after SR's score screen |
| How the players leave areas 2, 5 and 6 (a leap, a run, into the van) | They stop where they are and the next area starts |

### Turtles in Time, level 1 (Big Apple)

| Arcade | Now |
| --- | --- |
| Cones, barrel, wrecking ball, giant Krang, cable riders, elevator door, pizza | The arcade's own sprites |
| Baxter's bullets, fist lightning and dropped gun | The arcade's own sprites |
| Baxter walking on the ground | SR's Baxter only flies, so he hovers low instead |
| Baxter without his gun | SR's sprite still holds it |
| Foot Soldiers once in the fight, and how each comes in | SR's own fighting behavior |
| Throwing soldiers at the screen | Not in: it would be a new move |
| Arcade music and voices | SR's |

### Turtles in Time, level 2 (Alleycat Blues)

| Arcade | Now |
| --- | --- |
| Barricades, hydrants and their water, planks over a hole, boxing robots, barrel, cone, pizza | The arcade's own sprites |
| Falling through the planks | SR's own fall into a manhole and climb out |
| The hole goes after two seconds | It stays in sight, since it can still be fallen into |
| Stone warriors with a hammer or a gun, out of the doors | SR's Stone Warriors, charging from in front of the door |
| Soldiers walking down the fire escape | SR's drop from it |
| Metalhead's laser from the chest | The arcade's laser, from SR's missile launcher pose |
| Metalhead's jabs, and his combination up close | SR has none: its kick |
| Metalhead's stretched kick, and his fist up at an angle | SR's stretched punch, straight ahead |
| Metalhead's shorting out when beaten | SR's fall, with the arcade's flicker and explosions |

### Turtles in Time, level 3 (Sewer Surfin')

| Arcade | Now |
| --- | --- |
| Surfboards | SR's hover boards, for turtles and soldiers |
| Spiked mines, ceiling spikes, pillars in front, pizza | The arcade's own sprites |
| Foot Soldiers on boards, and how each comes in | SR's own fighting behavior |
| Pizza Monsters, and the last wave of them (there is no other boss) | The arcade's behavior with SR's sprite |
| Pizza Monster's claw swipe out of the water | SR has none in the air: its leap |
| The water's changing colors | Left out |

### Turtles in Time, level 4 (Prehistoric Turtlesaurus)

| Arcade | Now |
| --- | --- |
| Cement Man | The arcade's own sprites: SR has no match, so he needs redrawing in SR's style |
| Cement Man growing out of his puddle, and shrinking away when beaten | He rises and sinks at one size |
| Dinosaurs with riders, Pteranodons with eggs or soldiers, stalactites, swamp splashes, trunks and rocks in front | The arcade's own sprites, the soldiers in SR's colors |
| Stone warriors with bare fists or a hammer | SR's Stone Warriors |
| Foot Soldiers once off a dinosaur or a Pteranodon | SR's own fighting behavior |
| Bomb pizza (levels 2, 4 and 5) | SR's whirlwind, for as long as SR's own pizza gives |

### Turtles in Time, level 5 (Skull and Crossbones)

| Arcade | Now |
| --- | --- |
| Tokka and Rahzar, with the arcade's moves | SR's sprites. SR's Tokka has no jump and no kick (he stands and slashes), its Rahzar no run (he walks fast) and no claw swipe (he kicks) |
| One picture of the two tangled up when they run into each other | Both of them, hit |
| The beaten one shrinks into a baby turtle or a wolf cub | It flashes at one size, then the arcade's own cub |
| Loose planks, masts, ropes, crates of fireworks | The arcade's own sprites |
| The screen flashing as a crate burns, and the lightning near the end | Left out |
| The start at the ship's bow | The view starts at the stairs, where the deck begins |
| The masts' feet are in the way | Everyone walks past them: SR's soldiers can't find their way around things |
| Foot archers | SR's crossbow soldiers |

### Turtles in Time, level 6 (Bury My Shell at Wounded Knee)

| Arcade | Now |
| --- | --- |
| Leatherhead, with the arcade's moves | SR's sprites. SR's Leatherhead has no knife, no kick and no run on all fours: he bites for the stab and the run, opens his mouth for the throw and uses his tail for the kick |
| Leatherhead taking his hat off before the fight | SR's never takes it off: he laughs, thumb up |
| Leatherhead's knife in the air, the horses, barrels, crates of fireworks | The arcade's own sprites |
| Foot Soldiers climbing up from their horses | SR's drop over the car's edge |
| Hooves and whinnies | SR has no such sounds: silent |
| Stone warriors with bazookas | SR's Stone Warriors with grenades |

### Turtles in Time, level 7 (Neon Night-Riders)

| Arcade | Now |
| --- | --- |
| Krang flying with a cape and jets in his boots | SR's Krang has neither: his jump pose while he flies, his kick for the charge and the double punch |
| Krang far off over the city, his missiles and shots, the road signs, the helicopters, the boxing robots | The arcade's own sprites |
| Krang out of his body at the end | SR's Krang on his hover disc |
| The boards on the hover road, each soldier by weapon | SR's hover boards and SR's soldiers |
| Bits falling off beaten machines | Explosions only |

### Turtles in Time, level 8 (Starbase: Where No Turtle Has Gone Before)

| Arcade | Now |
| --- | --- |
| Krang's saucer, the robots, guns, bolts, floor lights and the blue balls | The arcade's own sprites and moves |
| A bubble shuts a turtle in for a moment | It knocks him down |
| The saucer goes flat as it teleports | It shrinks as a whole |
| Stone warriors with flamethrowers and shock guns | SR's Stone Warriors with grenades |
| Shredder on the bridge's screen, and the way through time | There, without their words |

### Turtles in Time, level 9 (Shredder's Technodrome)

| Arcade | Now |
| --- | --- |
| Shredder with a sword of light, without his cape | SR's Shredder has no sword and keeps his cape: his claws, his flying kick and his fire, with the arcade's moves and reach |
| Throwing his cape off | Not there |
| What his sword and his hand throw | The arcade's own sprites |
| The ending: the Statue of Liberty's return, the staff, the last card | In, from the arcade's own pictures, after SR's score screen |

### The Manhattan Project, level 1 (Key West)

Everything is one and a half times the NES's size and speed. Waves come a few at a time and the screen waits for each, as
there: three soldiers in at once for one player, one more for each other player.

| NES | Now |
| --- | --- |
| The beach, the boardwalk and the pier | Drawn anew, laid out as the NES has them |
| Purple, red, orange and sand-throwing Foot Soldiers | SR's soldiers, kunai, katana and boomerang Foot |
| Soldiers off the posts, out of the hut, from behind the boards and up through the pier | In; only the soldiers' own leaps are SR's |
| The holes in the pier | Scenery only, as there |
| Rocksteady: kick, harpoons ahead and up, shoulder charge | The NES's behavior and colors with SR's sprite; the harpoons are drawn for this |
| The turtles leaving on surfboards | Left out: the level ends with Rocksteady |
| The story pictures before and after | The NES's own, see below |
| Music | SR's |

### The Manhattan Project, level 2 (the sea and the battleship)

| NES | Now |
| --- | --- |
| Surfing out to the ship | On SR's hover boards, the sea drawn for this |
| Surfing Foot Soldiers | SR's, on SR's boards |
| Foot Soldiers leaping out of the water | In, with the NES's four patterns and SR's sprite |
| Mines out of the water | In, drawn for this |
| The two flying craft near the end of the surf | Left out |
| The turtle riding off to the ship | Left out: the ship comes up on the horizon and the stretch ends |
| The gun domes, the guns under the deck, the hatches and the tower's doors | In, drawn for this |
| Purple, white and knife-throwing Foot Soldiers | SR's soldiers, katana and kunai Foot |
| Groundchuck: the shutter, three charges in a row, the pipe off the wall, two swings of it | The NES's behavior and colors with SR's sprite; the pipe is drawn for this. He has no swing of his own, so he strikes with the pose SR ends his charge with |
| Music | SR's |

### The Manhattan Project, levels 3 to 8 (the bridge to Super Shredder)

| NES | Now |
| --- | --- |
| All twelve stages, from the bridge to the last fight | Drawn by the script out of SR's textures, laid out as the NES has them |
| Foot Soldiers and stone warriors | SR's, by what each one does |
| Slash, Bebop, Dirtbag, Leatherhead, Rahzar, Shredder, Tokka, Krang, Super Shredder | The NES's behavior and colors with SR's sprites |
| When someone's knocked down | From Slash on, a boss waits until they're up again, and half a second more. This is ours, not the NES's |
| Mother Mouser | A Foot Soldier with jaws drawn for this: SR's machine is another one |
| Fugitoid, the gold cyborg | The NES's own sprite, from the ROM; a pack can replace it |
| Soldiers in flying pods | SR's jetpack Foot |
| Dirtbag riding in his mine cart | The cart passes by itself, and he climbs out as it stops |
| The rolling robot, the drone, the egg, trains, helicopter, doors, beams, barrels and every other hazard | Drawn for this |
| Music | SR's |

### The Manhattan Project, story

The opening, each level's card and the end (the city comes down, "Congratulations") are the NES game's own stills and words,
read from the ROM and shown twice as large. Left out: the bridge, the blimp, the short scenes after levels 2, 3 and 6, the cast and
the staff.
