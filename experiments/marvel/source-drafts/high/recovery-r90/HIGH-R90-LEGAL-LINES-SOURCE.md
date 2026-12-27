# High R90: original LegalLines recursive Dialog source

Source-only successor to final High R89 manifest
aef0b1534158c8cf1445de7eecfe84e810011b6cfab659605ed9e39ccc247d84.
Four-path optional patch, exact frozen R89 recursive reader C/H and
existing native ordinary Dialog C SHA
ad34da042615969066744041ae6d62b947bd12b4002302e47928fca9bddaa9eb,
H SHA 326e476ba1f20706fe59891fe7a63989d93e9e92c2752c7c5817a6be1d9d6463.
Existing TMNX_MARVEL_MAIN_GAMEMENU_SOURCE scope. Apply with fuzz zero
after R89; no new class root or independent asset conversion.

## Exact original source

Actual authorized original MainMenu typed row34 LegalLines under source
row32 TitleScreen, source Text=mnuTitleLegal, TextFont=AverageJoe,
BoxSize 440x40. BoxTexturePath, MoreArrowPath, TextSound and
OverrideString empty. Independent Asset R109 raw-source metric
verification (source-only): actual English loc ordinal453, 73 UTF8
bytes/71 UTF16 units including newline and two U+00A9 characters.
Original FontList8 ordinal0 NutshellNews and ordinal2 AverageJoe;
actual named source Debug is distinct ninth font. No source text
copied into code or logs.

Original ParisEngine #14661 and serializer #2111 (28 fields) reach
seven actual ResetText operations. R89 supported the early empty Stop
branch; R90 handles actual nonempty LegalLines at Text setter then
TextFont and TextOffset. Important original source distinction:

* #11572/#11573 LocID and #9166/#9167 source cached index initial -1.
  #11576 first nonempty GetString calls Loc.Singleton #11547 then
  GetStringIndex #11565, stores actual ordinal on same source LocID.
  Then a distinct Loc.Singleton and GetString(int) #11566. Later
  resets reuse the actual cached ordinal but read actual current
  selected language table again; no cached English literal or
  key-only bypass. This named source exists in complete current
  original Loc tables; missing row or unsupported source text fails
  closed, not a synthesized string.
* #16192 FontID ctor and #16194 GetFontIndex: empty source ID returns
  ordinal0 without setting cached field or Renderer.Singleton.
  Original Text at field21 therefore uses default source FontID.
  Serialized TextFont at field23 is a distinct actual source FontID
  object from real FontID reader, initially index -1. Its first
  character measurement uses original Renderer.Singleton null check
  then separate Renderer.Singleton and real FontManager.GetFontIndex
  #16156 dictionary lookup; cache actual ordinal. TextOffset at
  field24 retains exact same serialized ID and cached ordinal.
* Original #14726 ResetText actual ContextManager.EditorMode,
  DefaultController and PlayerManager getters retained from R89.
  Real controller owner if present, then source localized Play,
  GoToEndOfBlock, finally UpdateParentSize #14728. No actual
  input, acceptance, title action or physical gameplay here.
* #18169 Play resets wait/advance/cursor, actual done false,
  choice/callback null, delay from source TextSpeed, current
  line/letter/block zero and actual controller, initialized/wait flags.
  #18171 ParseText calls actual Renderer.Singleton, FontManager.FontCount,
  then actual ButtonRender.CurrentController setter BEFORE clearing
  the same retained mutable dialogue line list and end-line color
  dictionary. Source Main is after actual complete original fonts:
  no artificial FontCount=0 early return. The ordinary source
  parser measures current StringBuilder at each original source
  character iteration, including newline rewind; source end-of-text
  branch appends line before measuring it. #15596 MeasureString
  obtains actual ButtonRender.CurrentController for each source
  measurement, then #16153 returns zero for empty or actual font
  measurement. Internal native baseline/draw metric derivation
  is not falsely counted as extra original source measurement.
  EndLineColor for these actual ordinary lines is null; same
  retained dictionary receives actual line ordinal/null entries.
* #18179 UpdateRenderPositions gets actual Renderer.Singleton
  at Play tail and at #18176 GoToEndOfBlock tail, computes start
  Position+Offset+TextOffset, source vertical centering/baseline
  and original per-line offset/autopad and last baseline. Source
  #18167 UpdateTextWidth also updates CurrentLine before ResetText
  if actual prior Play is waiting. Original GoToEndOfBlock with
  ClearOnDone true still stores WaitForNext=true, not Done;
  original MoreArrow has null AnimationData, #16854 CurrentAnimationID0
  setter returns, #16904 still writes actual position. No fabricated
  animation or source action. Actual source TextSpeed setter later
  writes property only, previous Play retained delay value.

## Concrete source API / root boundaries

The optional source reader uses the very same native DialogOwner and
retained typed row from R89. It preserves new LocID/FontID object
identities and cached indexes, real source-owned line list and
dictionary identities, source strings borrowed from the actual
retained Loc current selected table, same actual font pointer from
the complete retained original frontend font manager, and mutable
Dialog state on the actual native class. It does not normalize source
text or republish GameMenu.

Three new trailing R90 root callbacks in MarvelRecursiveMenuOps:
read_dialog_loc_singleton, read_dialog_renderer_singleton,
read_dialog_button_controller. The provided source occurrence
marvel_recursive_menu_owns_dialog_source_visit checks the same
actual row/current original ResetText source phase and distinct
getter visits, not root context alone. Actual Loc pointer must be
the same globals/frontend Loc owner with original full13 actual
source receipt. Actual renderer pointer must equal actual process
source_pixel_renderer from earlier source renderer construction,
same global services, actual prefix/tail ready. FontManager pointer
must equal the actual retained frontend font manager with original
authored8+Debug and full independent source/native resource
authority. The existing real DialogOps.set_actual_button_render_controller
must write the actual source ButtonRender controller at the exact
MRDV_BUTTON_SET occurrence; each original measure reads that same
actual retained controller (not physical input). No generic raw-only
or subset font/cache fallback.

Asset additionally verified actual earlier #16174 GameFont.Init creates
distinct ReloadableTexture per numbered page directly (not manager
cached wrapper), with genuine nested plain Texture2D source load under
#15449; authored8 then actual Debug Add. Those earlier source
ownership/typed cache roots remain necessary before actual R90 use.
Current full native font/content root is unbound. The separate actual
source provider for Main/Main and original prior Popup/renderer typed
cache and other unsupported class readers still blocks complete
normal recursive root. Later realized DialogControl.Init/Reset and
language-change runtime visits must retain these same existing
cached source IDs, with independent actual runtime occurrence
authority; R90 covers source constructor/Read/EndRead only, no later
runtime adoption claim.

## Verification

1. Exact 4-path no-fuzz apply and byte comparison after R89 + existing
   ordinary parser. Native i386 COFF 2/2 actual sources with R81/R88
   staged header graph and pinned NXDK, plus ordinary parser native
   legacy macro-off COFF. No full native link or guest.
2. Host UBSan verify_recursive_legal_lines_source.c takes actual supplied
   Content root; strict raw DEFLATE EOF and typed parse all 13 original
   loc files, raw FontList8 plus actual distinct Debug font, raw9
   source glyph metadata and full actual Main38/479 tree. Uses exact
   actual original row34 read event subrange only in a deliberately
   isolated host class fixture. Its explicit mock singleton/renderer/
   native-liveness callbacks authenticate host raw source objects,
   not actual native tiles or a complete root. Fixture English
   selection is test state only; parents/prior Main events not
   executed; no ROOT_ADD or published Main.
   - Negative actual C path refuses first Loc.Singleton at Text,
     before any Play, render, or EndRead.
   - Positive explicit unit callbacks: Loc index453 cached once,
     3 value reads, 4 actual source getter visits; source fonts
     default0 then authored2 cached once, Renderer.Singleton11,
     ButtonRender set3 and original source MeasureString237
     (75 ParseText and 4 position measurements per each of three
     source resets); Play3/GoEnd3, 6 source position updates, actual
     two original source lines. Default widths76/296, baseline10;
     authored widths68/273, baseline9, exact UTF8/UTF16 line extents.
     Independently verified actual source start/end positions from
     typed source row and actual glyph measures. Same list/dict
     identities, original clearOnDone/WaitForNext state, exact source
     EndRead writer body+size byte comparison. No native tile/typed
     cache publication or complete Main.
3. Host previous R89 Popup empty Dialog/Selection source ordering
   regressions passed with abort-only unused nonempty callbacks,
   unchanged R89 source writer snapshot 5+5+5 passed against R90 ABI.
   Optional MARVEL_VERIFY_LEGACY_DIALOG_ORDINARY builds exact
   predecessor ordinary parser under distinct function names in
   the host test; legacy vs successor default path source metrics/
   line bytes equivalent for actual supplied LegalLines and the
   two original Popup localized layouts. No UI or legal response.

No assets/binaries/receipts included, no stock fallback, no user
Save access, consent/selection, gameplay, or independent guest.
