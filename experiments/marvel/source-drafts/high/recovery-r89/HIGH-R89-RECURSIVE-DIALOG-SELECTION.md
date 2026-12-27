# High R89: source recursive Dialog and GameSelection constructor / Read

Source-only successor to frozen High R88 manifest
537bf12d276653c7d2bc2da407d00b3dddcbe19a7c1f81459d5986a7fde673a4.
The optional two-file patch applies with fuzz zero after the R88
marvel_recursive_menu_reader.[ch] modules are installed; use the
same existing TMNX_MARVEL_MAIN_GAMEMENU_SOURCE opt-in. Native i386
COFF verified using the original R81 staged include graph with R88's
exact parser headers and pinned NXDK; no full native startup build,
guest or new physical resource lease in this scope.

## Original source authority

The original authorized Game.exe, ParisEngine.dll and ParisSerializers.dll
were independently inspected from managed MethodDef bodies, not guessed
from filenames:

* ParisEngine #14661 DialogControl ctor constructs LocID, override empty,
  player input type 11, Dialog #18092, then MenuObject #14049. Only
  after base construction does original set_BoxSize(208,48) #14663
  invoke ResetText. Dialog #18092 allocates independent MoreArrow
  Animator2d, dialog lines, end-line color dictionary, choices,
  TextSound and TextFont IDs; inner Dialog initialized/done and
  clearOnDone true do not imply actual DialogControl.Init.
* ParisSerializers #2111 then recursively invokes the inherited
  source reader, reads 28 derived fields in exact order. The six
  subsequent ResetText occurrences are BoxSize, LineOffset,
  OverrideString, Text, TextFont, TextOffset. BoxSize and TextOffset
  run actual width/lines calculation #18167; LineOffset #18138
  itself merely writes the field. FontID #344 and SoundID #212
  are genuine distinct typed source reader occurrences, not string
  substitutes. The Text LocID is a new source value object even when
  empty. #18129 (BoxTexture) empty sets null, #18140 (MoreArrow)
  calls Animator.AnimationSetPath empty without source data load.
* #14726 non-editor path first obtains DefaultController, then actual
  PlayerManager.Singleton count and (if nonzero) obtains the same
  actual singleton again for row0 Controller. Override/Loc empty
  follows actual Dlg.Stop #18172, not font measurement or Play.
  Actual UpdateParentSize #14728 follows; if resize true it reads
  EditorMode again, GetSelectionZone then actual _parent getter,
  which must be authenticated as still unattached by the root.
  Source #1961 appends to Children only after nested Read/EndRead;
  the native typed parent ordinal is not the managed _parent field.
  This source leaf deliberately supports the actual four early
  empty-text Dialogs (Main rows3/19, Popup rows3/4).
  Main row34 LegalLines has real Text=mnuTitleLegal and needs the
  nonempty actual localization/Font/Dialog.Play/GoToEndOfBlock source
  owner. It fails at that actual Text setter here, not an invented
  empty source Stop.
* Game.exe #2199 GameSelection ctor sets Left/Right padding16,
  Top/Bottom6 before base ParisEngine #15327. That source creates four
  actual native Animator2d carriers, two lists, four AnimationIDs,
  two SoundIDs and scalar defaults before MenuObject base. At
  #15327 0x165 EngineSettings.Singleton and 0x16a get_GameCursor,
  then 0x16f actual default Animator.AnimationSetPath, before
  inherited source #1961 starts children. Default cursor/off cursor
  then hidden and cursor AlignScreen=true.
* ParisSerializers #983 invokes #2256 inherited source Read before
  its final four padding setters. #2256 emits actual child reads,
  their EndRead and Children.Add, then parent base and 30 selection
  fields. CursorAnim setter at 0xa0 is reached only after actual
  child completion and parent base and six preceding fields.
  It calls original #15349 on the same native cursor animator,
  path replacement and visible true. Both actual typed source
  Animator2dData cache objects are distinct: source default
  Animations/HUD/Cursor/Cursor versus authored
  Animations/Menu/Common/Cursor/Cursor. Native drawable view retention
  is separate from logical source typed cache object. #16842 saves
  AudioMessageEnabled, disables, sets path, actual typed Load and
  SetAnimationData (#16901), restores old. Empty off/scroll source
  paths do not load any resource. No early AnimatorData.Init,
  selection.Init/Reset, items setup, button input or UI choice here.

R89 uses the actual MarvelProductMenuControlRuntimeRow.dialog and
.selection pointers consumed later by normal source Init, not an extra
native menu runtime per class. Distinct retained logical constructor
objects/list identities and authored value ID reader receipts are
recorded beside those same native objects in the existing recursive
root. marvel_recursive_menu_owns_dialog_visit proves the actual
constructor/field reset occurrence (1 initial editor read, 2
DefaultController/PlayerManager and Stop, 3 resize second editor, 4
parent query). marvel_recursive_menu_owns_default_cursor_getter
proves actual constructor getter before physical child read.
The existing typed load_anim/owns_anim callbacks must handle
separate exact MRMV_SELECTION_DEFAULT and MRMV_SELECTION_CURSOR
and retain actual typed manager cache object/identity plus valid
native lease; marvel_recursive_menu_owns_asset_visit checks exact
source key and source current phase. Actual authored replacement
releases the old native view only after actual new typed data and
native animation binding/SetData; underlying prior source object
remains manager-owned. No callback may provide a raw file or a
fabricated cache receipt in place of the actual two source objects.
The root source getter must authenticate actual EngineSettings;
the retained original typed EngineSettings cursor is also compared.

The native source EndRead writer (#9724, #10504) now supports
FontID/SoundID and the two larger actual derived sets; it reads
critical setter-backed live source values (geometry, color, cursor
path, selection offsets, source padding etc.) rather than copying
the original raw object body. Unsupported child classes stop the
actual recursively ordered source path rather than synthesize an
incomplete parent. Native root still requires the real source
callbacks and actual prior typed cache history independently.

## Verification / boundaries

* Exact frozen R88 two-file predecessor, no-fuzz patch and byte-cmp
  result. Native actual i386 COFF source compilation passed, no link
  or run claim.
* Host UBSan verify_recursive_dialog_selection_writer.c actual
  supplied MainMenu raw2814 to 19220 and Popup raw1194 to 3452 strict
  DEFLATE/source parser: five independent Dialog live field writer
  snapshots, five GameSelection parent snapshots and five nested
  supported child snapshots byte-equal to original typed body plus
  size. Actual Main row9's unsupported nested MenuText is explicitly
  not claimed. Main LegalLines nonempty writer snapshot is an
  independent typed snapshot only, not native runtime support.
* Host UBSan verify_recursive_dialog_selection_order.c uses actual
  supplied Popup source and actual EngineSettings raw687 to 1457 typed
  getter. Explicit unit-test placeholder callbacks only, no
  original/native texture or Animator cache owner claimed. Two real
  recursive C source control-flow cases: both earlier Dialogs
  complete their seven ordered source ResetText operations and
  exact source EndRead body writer, total 14 DefaultController/
  PlayerManager gets; first case refuses default cursor typed
  callback before row6 child creation (5 completed C source rows,
  5 root adds); second explicitly mocked default receipt reaches
  actual ordered child NinePatch EndRead/append, then authored
  Common Cursor typed callback refuses (6 completed C source rows,
  still 5 root adds and no complete selection or Popup). No art,
  no native resource or underlying cache claim in either fixture.
* Asset R106 separately restored named private historical MMTX4
  backing exactly, source typed cache authority still mandatory.
  Asset R107 actual source HUD/Common Cursor typed source data
  verified; actual native Cursor physical lease still unavailable.
  Earlier Main/Main Animator typed source and real early Popup
  ContentManager prior cache/root registration still need binding.
  No converted assets included, no new formats, no actual source
  selection/Story/Stage, guest, legal acceptance, or user Save access.

Only the source/doc/test files in this manifest are eligible for the
coordinator's source-only backup.
