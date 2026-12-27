# R83 exact named original Main Confirm supporting PCM source

Private source-only recovery note; no package/runtime activation, gain
choice, source event reconstruction, playback, user input or guest.
Original Game.exe source Main #1849 follows authored GameMenu.Accept and
SelectionMenuControl.Accept #15427 for actual Main selection source;
Max actual MainMenuSelection ordinal4 has PlayConfirmSound true, actual
StoryMenuSelection14 false. Both source selection AllowSelectingDisabled
false, CanSelectionLoop true, ShowSelection true; actual authored ConfirmSound
and MoveSound empty. Source-level default audio callback is Wave's actual
original #15427/SFX owner. No new source event or arbitrary gain.

Wave original source actual Event `event:/SFX/UI/Confirm` GUID
`bcd3809c-6b7f-4ea5-9efd-cb3832d9e2a7`, original source SFX.bank
source row1687/opaque1584, exact two actual source waveform associations
subsounds1962 and181. Use existing exact pinned source readers/exporter,
not a new bank reader or arbitrary sample selection. Wave current actual
source test `verify_original_popup_confirm_projection_source.py` (round78)
qualifies original Pause controller/default0/property mapping and source
association identities, explicitly keeps effective event gain unresolved.
No change to that owner. Restore exact source at pin
`579d15ade48e9582a3382adebd5b9ff51cfc3453`:

- `marvel_fmod_source_pcm_export.py` blob `90c16134d69c03d8e332fe85ad54cae4b253e24e`
- `marvel_fmod_source_event_catalog.py` blob `39c504300a93c707d8fffb1a730611fdf8659c6f`
- `marvel_fmod_source_sample_graph.py` blob `a99f2dc23c5b7b1790d9d9dd5aad262af7b62ee0`
- `marvel_original_audio_pause_layout.py` blob `fdcaece79425262068b58a58964e47f56636f193`
- `marvel_original_audio_package.py` blob `4e9b73a4f444827b0f41a55c0eb17e31027a960c`

Original user-provided authorized source archive only, exact previously
verified full archive SHA; source bank `Content/Audio/Desktop/SFX.bank`
SHA `57e81668ce66a305c8f2b6f8c5a848672516bfad3f060950d2d70f7e0c15314d`,
ordinary clear FSB5 SHA `ce9235bacec7321be8f163aef974612ebb2b260ced97e5a0ccdd2f8d97adf9fc`.
No protected external game/audio fetched. Official open-source decoder
[vGMStream release r2168](https://github.com/vgmstream/vgmstream/releases/tag/r2168),
Linux ZIP [official release asset](https://github.com/vgmstream/vgmstream/releases/download/r2168/vgmstream-linux.zip)
published SHA `2dfdfddda68e0e36e62f20dc050a4e45f4bc3318c7efeadf8a063df646d57c84`
verified, one official CLI executable, version r2168. These are tool files,
not original source samples. No DRM/key/protection operation; the existing
source exporter rejects unknown/unresolved layout and nonclear bank.

Run existing Wave round78 source-only test on authorized Content first.
Then companion narrow `verify_export_original_confirm.py` with three
arguments: authorized Content root, actual verified CLI path, and a new
private output root (not under source checkout). Set PYTHONPATH to directory
containing exact five existing source exporter modules. It resolves only
the one canonical source event, requires exact original source graph and
clear FSB/source ID, invokes existing exporter with original qualified
Pause layout, verifies both exact prior output WAV SHA/geometry and exact
sample PCM. No native audio plan/manifest generation. Removes temporary
private FSB copy, keeps original user source bank unchanged. Receipt and
all generated WAVs remain private, not committed. Byte-identical prior
source sample results, no playback:

- exact `audio/Original/FSB/SFX/00181.wav` 4844B mono48k PCM16 2400 frames;
  SHA `cf6f4b2bfa8006bc90897ca94d57369f1020b7bce2689584f8199a95daaa87b5`.
- exact `audio/Original/FSB/SFX/01962.wav` 153644B stereo48k PCM16 38400 frames;
  SHA `ab8db64e8dd23fcbe4879d33666d5dda09df1efd632c03c977f95153cc03b63d`.

Actual data host verification only. No event execution, mixer, DSP,
physical audio endpoint, consent, Story or guest proof.

## Other named exact original callbacks only

Max source #1854 Story RightPanelDescription two exact original English
keys exist: mnuContinueDesc ordinal212 length28, mnuNewGameDesc ordinal213
length56; neither has non-ASCII/markup/newlines. Actual Dialog19 typed
source Box450×28, AverageJoe, center both, Case0, LineOffset(0,13),
IsInteractive true, LoopOnLastLine false, AutoAdvanceTimer0, TextSound
false, MoreArrowPath empty, TextSpeed.015, ResizeParentBoxVertical true;
source DropShadow black alpha70 offset(0,1), outline black255, white.
Actual source fields prior complete Main typed EOF38/479. No source font
line-count claim in current reset VM (native font package not restored).

High #16637/#16642 original TileLayer.Init named actual source references
verified available in authorized original: Editor/collisionkit.zxnb836,
Level/Tileset/tk_template.zxnb1878, Level/Tileset/Info/tk_template.zpbn142.
Parent approved exact three named original raw members; separately staged
private 2856 bytes and independently reread each original SHA/extent, strict
raw DEFLATE EOF (decoded extents16469/73301/1228 respectively). No typed
TilesetInfo or native decode/convert, no source root activation, no generic
asset lookup or conversion. Separate Prologue R79/R80 original raw
source supplements unchanged.
