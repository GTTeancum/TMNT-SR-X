# Arcade Enhanced: Scene 1

This optional Xbox build uses **Shredder’s Revenge** as the game, not the 1989 arcade engine. Choose Arcade on its normal frontend, select an SR hero and costume, and the proposed route is the burning building, April’s apartment, then Rocksteady. Other modes are not the entry point. The experiment runs in a separate save slot and does not modify stock stage files. This is source only; neither the converter nor the game has been run.

## Inputs and output

* An owned, complete Konami TMNT **World four-player, version X** set, as a directory or ZIP. Other revisions are not interchangeable.
* A trusted checkout of [tmnt-port-x at 762dec8](https://github.com/GTTeancum/tmnt-port-x/tree/762dec84ce66ebde4a7b3612823af06d2b982dfd). Only its own `tools/tmnt_rom.py` and `tools/tmnt_graphics.py` utilities are imported, for identifying the set and reading its graphics. Source-table references: [arcade symbols](https://github.com/GTTeancum/tmnt-port-x/blob/762dec84ce66ebde4a7b3612823af06d2b982dfd/symbols.txt), especially area layers, scroll segments, palette banks, fire, and spawn records. The donor is BSD-3-Clause; its license does not convey rights to the game data.
* The ordinary SR **Arcade** export `extracted/level/Stage_02.json` and accompanying `extracted/anims/` from a locally owned game. This is the [normal exporter](../../tools/TMNTExtract), not a binary .lvl or a screenshot. Use its matching Xbox base data, including player, enemy and FX sheets, and the Python dependencies and tex3ds required by the stock stage packer.

Example, from the destination repository root (instructions for later use; no generated output is distributed):

```sh
python3 xbox/arcade-enhanced/import_scene1.py \
  --donor /path/to/tmnt-port-x --rom /owned/tmnt.zip \
  --sr-level /owned/extracted/level/Stage_02.json --output /private/new-pack
```

The importer writes only a **new** output directory. Keep `arc89/scene1.lvl`, `arc89/scene1.stg`, and all its `.t3x` sheets together under the data root. The accompanying `mapping.json` lists actual mapped actors, fallbacks, unmapped IDs, and encounter counts from that set. Do not distribute this generated folder, the ROM, or SR exports.

The opt-in switch is `make -C xbox LOCAL_COOP=1 ARCADE_ENHANCED=1 BUILD=/absolute/separate/build`, with the [normal nxdk prerequisites](../README.md). The experiment is branched from **main**, whose data root is **D:\TMN3DS\** and whose Xbox loader uses **loose base files**. It does **not** consume the newer production `TMNT/assets.zip` install. Do not replace a working hardware installation or unpack/edit that ZIP. A later source integration would need the production base reader plus a separate read-only `arc89` namespace.

## What is retained and adapted

* The two environments come from the cabinet’s own tile map, palettes, scroll limits and one static frame of its window/fire tiles. The rooms join in one native side-scroller. Not a re-creation of the arcade cutscene, fire animation, stair/hazard collision or exact camera timing.
* Ordered arcade entries feed native SR wave groups. Entry side, depth and approximate scroll distance come from the source; encounter spacing, a walkable lane, and a maximum of four active entries per wave adapt the fights to SR combat. The cabinet difficulty cutoff is separate from the SR seat count.
* `scene1.json` maps actor **roles**, not palette colors. An enemy must have a template in the owned SR host stage, otherwise a supported alternative or basic Foot is used. Unmapped kinds are reported instead of being quietly fabricated. Rocksteady is required and uses his own SR attacks; the cabinet’s drill-arrival cinematic is not reproduced.
* The selected SR heroes, classes, animations, controls, costumes, combat and four-seat party path remain original to the SR port. Four-player play, pacing, memory use, visuals, win/return flow, and even successful import/build are **not yet verified**. No tests, executable or gameplay capture accompany this source checkpoint.
