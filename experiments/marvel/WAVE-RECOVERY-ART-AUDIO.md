# New York source-only recovery
This note records reproducible Stage and audio artifact recovery after the cloud VM reset. The original user assets and all derived files remain private, outside Git. No generated native binary is a source commit.

## Source prerequisites
- Use the original user-supplied `Content` folder from the approved archive.
- Build the stock native tools with the actual original v4 Animator message/loop opt-in patch where required. Keep no-message/loop-zero authored sets in the strict v3 envelope, using the independent original no-message producer. The existing 28-entry native resource descriptor table is the authority; do not relax it to accept mismatched versions.
- Independently compile the native Animator and static sheet readers against actual native `animDataParse`, Xbox `tmnxTextureDecompress`, and the actual source terrain reader `verify_stage01_terrain.c`. The static sheet reader uses the existing `check_sheet` logic (arguments: native root, exact relative key, indexed flag 0/1).
- Use official open-source tex3ds v2.1.2; source texture assets are decoded only from the approved archive.
- Native Stage01 canonical root has 28 TANM files and 51 native sheets; all source paths are exact. The 16 Stage material sets and actual global Shadow material are independently checked again by the Stage producer.

## Rebuild actual paired Stage inputs
Run from repository root, setting variables to private local paths:

```sh
export PYTHONPATH="experiments/marvel:$WRITER_TOOLS"
export TEX3DS="$TEX3DS_EXECUTABLE"
python experiments/marvel/marvel_stage01_rebuild_private_art.py \
  "$CONTENT" "$CANONICAL_NATIVE_ART_ROOT" "$NEW_PRIVATE_OUTPUT" \
  "$WRITER_TOOLS" "$NATIVE_ANIM_READER" "$NATIVE_STATIC_SHEET_READER" "$NATIVE_TERRAIN_VERIFIER"
```

The output must not exist before the command. The tool directly invokes the actual native terrain verifier and independently verifies actual source Stage rows, 8 real static sheets, actual native materials, exact 417 append identities, and original camera route. The command emits `native-art/stage/Level/Scene2d/Level01/Level01.stg`, `native-art/manifest/Level01.visual.mvis`, `native-art/manifest/Level01.art.mart`, and `paired-inputs/` (the actual 30 referenced cinematic source payloads, Scene, Engine, Playfield, priorities and source-ordered ASCII append receipt). These inputs feed the separate original source Level writer `verify_stage01_product_metadata_level.c`. Its 12 arguments are decoded Scene, Engine, Playfield, priorities, canonical native root, cinematic directory, actual Stage path, append receipt, decoded GameSettings, decoded StageData, decoded AttackList and private output TLVL path.

The recovery run produced:
- TSTG 68,021 bytes, SHA256 `4458634ff6f98f63e1720f104b8b2845fd74f15c744ce7207204e78966bb2827`
- MVIS 13,536 bytes, SHA256 `49a9da5e150a193e88e304e278910ad5f635a121c01a20fb21c73f9ec3840e59`
- MART 4,734 bytes, 54 actual artifacts, SHA256 `9aa807967f260a0b4cdc10e6570d630ee68a8c772e86957d6130d63262fb38fe`
- Native terrain 44,484 bytes (702x102 scale8; 214,812 source/native comparisons).
- Mission separate paired Level writer regenerated identical TLVL SHA256 `9a673b7ddedbb57c734695026d7a5d66feab1fab342e6c8ba5387d899c31a822`.

A second full Stage rebuild produced the same TSTG/MVIS/MART bytes and all native reader checks passed. A matching digest proves source conversion identity, not gameplay.

## Rebuild original private audio
Use official vgmstream r2168 (release Linux ZIP SHA256 `2dfdfddda68e0e36e62f20dc050a4e45f4bc3318c7efeadf8a063df646d57c84`). Only reads original user-provided ordinary clear source audio banks. No generated music, unknown protected formats, guessed waveform identity, or DRM work.

```sh
PYTHONPATH=experiments/marvel python experiments/marvel/marvel_stage01_rebuild_private_audio.py \
  "$CONTENT" "$NEW_PRIVATE_AUDIO_OUTPUT" "$VGMSTREAM_CLI"
```

Output `PCM/` contains the actual original selected 37 canonical PCM files and four manifests. The tested repeated rebuild gave byte-identical:
- MAU1 183,669 B, SHA256 `1902148a2cf93f38573901e2718d0e658a7202774170d9e2dcd287d7f5a8ebc7`
- MVCA 1,752 B, SHA256 `2a26f245b4a8a48f6de9f57ff9e61b20cdd2a58173e0be4c5dac70c002dd4122`
- MLY1 2,508 B, SHA256 `993a7ff8c4476137c9f3d3965fed226120dd85105de7ae940c532c86968fe803`
- MCV 860 B, SHA256 `0b2a13383fd6f57766ada92c509531ca3665d52b86c3995ed67885c51f198ac7`

The current native scoped guest audio probe uses authentic selected music loop and all four simultaneous PressAnyButton source layers, exact source playback diagnostics and the standard Xbox filesystem wrapper. Apply existing `stage01-engine-original-volume-fields.opt-in.patch` and recompile dependent ABI objects. Actual physical callback/output proof still requires a fresh guest; no title input, legal acceptance, game event or complete original FMOD DSP claim.

## Combined scope
The optional `MARVEL_JOINT_HERO_CLASS_FRAME_BUILD` uses an actual shared native Scene and CommonRuntimeOwner, not previously detached HRO art. It requires real selected additional source class callbacks and exact source mask; use explicit lifecycle-only mode when omitted source wave/Intro owners prevent lawful PostReset/visual completion. Camera Reset's actual fade-to-black remains in force; raw world rendering is only a pre-fader diagnostic. A hero must be physically appended by the actual High source SpawnObject owner, have actual current source Animator and source render state, and cause an incremental native framebuffer difference without changing its actual position. No user/PlayerInfo selection, EULA consent or gameplay session may be inferred from these class proofs.
