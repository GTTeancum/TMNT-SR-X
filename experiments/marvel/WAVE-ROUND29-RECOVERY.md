# R29 recovery, source-only

Recovery from c73df7b restored the original FXB interpreter's native exp2 path:
x87 F2XM1 plus FSCALE, instead of unimplemented NXDK exp2f. This is
mathematical equivalence, not a GPU bit-exactness claim. Host test covered
1,138,688 values, max 1 ULP against host exp2f, and actual all nine original
FXB / eighteen shader programs executed. Fresh native EFX1 reached LOAD
phase20, nine vertex and nine pixel executions; CRT 259 instructions.
No original full-frame GPU equivalence is claimed.

Original audio source: actual uploaded original bank contents only.
The existing rebuild script with --include-boot-logos --include-character-preview
recovered 43 private PCM files and byte-identical MAUD/MVCA/MLY/MCV/MPAR/
MAIO/MADP/MLGO envelopes; no media artifacts enter Git. The new product audio
owner and source boot message routing restore source class selection, source
worker LoadContent after bank registration, actual original logical event
carrier, ordered source global dispatch and one outer source Tick. Native
header syntax check passed for these sources and updated AudioInit owner;
normal boot occurrence and native runtime integration remain unverified.

Room producer: room16, enemy5, spawner7, pickup4 and exact v3 Shadow;
strict original source decoding, canonical original native keys, native
version descriptor and actual native host parser + texture decoder.
Run using restored actual source modules and official tex3ds:
```
PYTHONPATH=<repo>/experiments/marvel PATH=<tex3ds-dir>:$PATH \
python <repo>/experiments/marvel/marvel_stage01_recover_native_room_sets.py \
  <original-user-content> <new-private-output> <new-private-receipt.json> \
  <native-packer-tools> <actual-native-host-reader> \
  <repo>/experiments/marvel/owned-load-local/marvel_stage01_native_resource_preflight.c
```
Private conversion is underway; paired Stage, TLVL, MVIS/MART pending.
Class repeat visuals source restored separately, not linked or tested: native
syntax attempt blocked by missing SceneNativeMembership opt-in ABI in the
current recovery tree. Must integrate with Mission's actual same-scene
repeat wrapper, with native complete source patch stack, before claiming
any second Reset or source overlay proof.
