# Original Stage01 shared resource owners and exact font metadata (8:45 PM ET)

Source-only checkpoint. Private original/cooked/converted assets, MANB files and
receipts stay outside Git. These checks do not claim a playable level, user
selection, EULA consent, or actual source-context navigation.

## Actual room dependency closure

The complete typed original Scene contains 417 original source rows. The strict
host UBSan source census in `verify_stage01_room_animator_closure.c` finds 304
nonempty AnimatedGameObject/BasicAnimatedGameObject Animator key occurrences,
32 unique exact authored keys, zero empty Animator keys. Every exact key is in
the native 33-set **nonhero** shared owner; the sole extra key is the shared
Shadow Animator. This is source metadata closure, not physical actor admission.

The exact original Beetle is source ordinal 28; original concrete clone template
Enemy rows 345–350 all use the actual BugFlyingRank01 Animator, not a synthetic
clone art key. Their resources and Shadow are in the shared existing native
set. The sole original camera trigger point 2 (IgnoreWaypoints) is source ordinal
14 Camblock_Intro. Its first authored wave has StartActive=true and resolves
exact activation group 184, #Intro_Cutscene01_Wave_0, with one actual source
member ordinal 74 IntroCutscene. No invented marker/controller. Verified through
full typed original Scene read and original group/handle joins in
`verify_stage01_boss_start_resource_closure.c`.

## Unique resource ownership

Generated from independently qualified source and native receipts with exact raw
original decoded SHA, actual native file SHA, exact canonical physical sheet
identity, actual host native parse and full native texture decoder readback:

| Private scope | Unique native sets | Sheets | Native ANM bytes | Logical decoded texture bytes |
|---|---:|---:|---:|---:|
| JNT324 shared (room16 + Shadow + eight Eager187 resources) |21|41|451,723|15,560,704|
| Complete source nonhero Scene + Shadow |33|66|545,211|16,646,144|
| Frontend 18 + all15 HUD + all15 full body (unique) |46|84|1,275,225|40,760,320|
| Exact frontend + room shared master |82|154|1,828,007|57,474,560|

The separate previous JNT324 visual/class owners duplicated Beetle,
BugFlyingRank01, Newspaper, Shadow (25 master occurrences), totaling 19,283,968
logical decoded texture bytes +550,861 ANM bytes. The exact 21-set unique master
removes 3,723,264 logical texture bytes +99,138 ANM bytes. These are artifact
logical sizes, not actual guest RAM or physical texture allocator readings.
Measure actual native memory with `marvel_native_memory_snapshot` and original
owner's `marvel_retained_anim_residency` at actual lifecycle/frame boundaries.
Actual shared21 V1 guest resource admission pre-scope measured 3,722 available
physical pages (~14.54 MiB) and native texture allocation 21.49 MB, then stopped
at exact Shadow canonical-path source mismatch. Corrected V2 subsequently
passed actual native guest **324 construct / 324 Init / 324 reverse Reset**,
17 true source material/Shadow masters and 60 tracked Basic actor draw views,
with 3,721 available physical pages (~14.54 MiB) and 21,493,760 actual texture
allocated bytes, zero OOM/invalid. Prior separate-owner JNT324 measured 2,473
available pages (~9.66 MiB) and 23,119,872 allocated texture bytes. Measured
actual improvement 1,248 physical pages = 4.875 MiB available, 1,626,112 fewer
allocated texture bytes. This is real guest class scope, not a mounted playable
level or original HeroInfo selection.

All 21/33 original Animator decoded sources have maximum extent 50,733 bytes
(BugRank01, compressed 7,733), total decoded 232,734/284,022. Frontend46 and
combined82 maximum decoded extent 54,526 bytes, max compressed 7,777 bytes,
total decoded 555,010/840,857. Retain exact returned source extents rather than
fixed per-asset scratch capacity. The complete combined master is a manifest,
NOT instruction to eagerly load all sets into 64MiB.

`marvel_retained_anim_union.py` requalifies each existing exact receipt from
original content/native paths; accepts a duplicated canonical key only when
complete source/native identity and host readback agree, rejects conflicting
aliases/cross-owner physical paths. Keep generated private manifests and assets
outside Git. Use actual source context/reached class scope to load rows.
Runtime MANB reader validates exact numbered native sheet filenames rather than
a mere shared prefix. Original actual 21/33/46/82 manifests passed host UBSan
runtime manifest parser, truncated and mutated first native sheet index
negative cases. Source `verify_retained_anim_union_manifest.c` is structural
metadata only and creates no fake host GPU resources.

Wave shared material owner must keep true OriginalAnimator/VisualPackage
identity, exact native master and actual actor allocation view, with stable
tracked views until actual renderer/consumer retirement. No active source
resource is pruned by key alone. `marvel_retained_anim_promote_paged` permits
promotion from a true existing frontend paged master to strict full native
residency ONLY with exact same retained original source pointer/extent/gen/SHA,
actual content/context transition authority, actual completed renderer frame,
and no tracked views nor raw old-context consumers. It reauthenticates missing
files, uses the existing native sheet decoder but no generic stock evictor,
preserves actual source/resource/parse IDs on full success and rolls back only
new attempted page allocations on an authorized failure. If ContextManager
retired/replaced the original source buffer, retire old master and create a new
actual source owner instead. Actual native i386 compile passed; promotion
requires future genuine guest context proof.

## Exact full original FontManager memory

All eight original FontList rows, 14 source pages, 229,778 source glyph rows
and 585 actual source-derived native slice files are retained/verified by the
stream owner. The former compact format used a 36-byte row and int32 BMP
index, 10,369,160 bytes for rows+indexes alone.

The new source owner computes each original int32 glyph field's actual minimum
and unsigned span width from the complete accepted source rows. It writes a
lossless bytewise delta-bitpacked row in exact original declaration order,
authenticates every reconstructed full typed glyph before releasing original
expanded rows, and retains exact original fallback lookup via uint16 BMP index
where source ordinal count permits. No omitted, substituted or blanked source
glyph. The actual source font row strides are 7–17 bytes. Actual new retained
packed rows total 3,150,384 bytes plus 1,048,576 bytes indexes = 4,198,960
bytes: 6,170,200 bytes less than the prior format, before path/receipt shrink.
The constant-width dense index remains for a hypothetical 65,536-row source
font instead of losing ordinal 65,535. Source decoded scratch is shrunk before
any borrowers; exact ordered font-list paths and immutable source receipt
capacity are shrunk after actual qualification.

Actual host UBSan independently reopened each original FontSettings raw
DEFLATE source, performed strict original typed read and compared every original
glyph row byte-for-byte against retained packed source read; additionally
compared all 65,536 BMP effective lookup/fallback values for each of eight fonts
(524,288 comparisons). All 585 actual native slice files authenticated; host
GPU deletion callback asserts if reached, and no native texture residency
claimed. Coherent actual i386 NXDK compile of native paged font, native font
manager and stream owner passed. A genuine native guest font render plus memory
sample remains required. Rebuild all dependent native sources with the updated
physical `marvel_native_paged_font.h`: quoted same-directory includes must not
silently point to an older struct header. Existing source manifests unchanged.

Actual original ASCII 33–126 source glyph rectangle census (all three
layers) touches 512-square slice counts 5/1/6/6/3/3/8/6 in original FontList
order (NutshellNews, HUDNumbers, AverageJoe, Groundhog, PommeTilt,
PommeTiltThin, Rivet, Virtue). For uppercase+digits alone the actual counts
are 3/1/2/4/2/2/5/4. The host metadata test's 2 MiB per-font cache budget is
not a rendered-frame proof; size a real render's pin closure from reached
actual text/layers, do not evict pinned slices before GPU completion.

Use actual source completed-frame FontManager trimming before true source
context switch, retaining original global font identity/metadata and lazy
native slice resource ownership; do not unload a live renderer slice or
simulate the user's legal acceptance. Original ContextManager Uninit/Dispose
and ContentManager Unload/Dispose determine which resources are genuinely
retired, not guessed global versus context key names.
