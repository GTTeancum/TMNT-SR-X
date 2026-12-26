# R66 exact original Main RightPanel recursive Position source correction
Independent optional successor to R62 Main Story slide source. Current
V31 sole native regression not changed. No source action, user input,
consent, Save write or actual Story selection.

ParisEngine #9383 GameObject2d.set_Position2D builds Vector3(X,Y,
existing virtual Position.Z) then invokes virtual set_Position at0x1e.
#9385 base writes actual position when different, sets Dirty, and only
when uninitialized also virtual InitialPosition. #14066 MenuObject
override computes new Position minus old Position (Vector3, float
source), calls base setter, then if Initialized and !_ignoreChildPositioning
iterates actual Children in source list order. Each actual initialized
child receives its own old Position + parent delta via virtual setter
at0x53..60. Each child recursively recomputes its own delta (important
native f32 rounding), rather than a single flattened/global delta.
#14064 NonRecursivePosition temporarily sets ignore=true, calls virtual
setter then restores false; original #1843/#1877 Main right-panel
position setter is ordinary Position2D/Position, not NonRecursive.
Exact field census in MenuObject identifies that only #14064 writes
_ignoreChildPositioning, not a persistent source property.

Actual verified V30 physical original MainMenu typed 38/479 and source
tree ordinal7 RightPanel with actual 12 descendants ordinals8..19:
ExtrasGroup and child selection/cursor/animated heading/text; StoryGroup
and child selection/cursor/animated heading/text; right description
NinePatch + Dialog. Native source tree nodes have actual absolute
source positions, not reparent-relative offsets. Every original
native Presenter control owner must independently be live/initialized.
AnimatedObjectControl virtual #15122 Position override calls base
then Animator2d.SetPosition(actual Position2D+RenderOffset); DialogControl
#14709 calls base then actual Dlg.SetPosition(actual Position2D).
In current native presenter draw paths the corresponding actual
Animator/native ordinary Dialog pose is derived from the same actual
node x/y; the source initial renderer offset is the supported zero
scope, not a separate fake child transform.

R62 previous direct position only changed parent, causing future
original right panel child geometry to stay stale. New narrow exact
source-typed recursive function uses same actual retained native Main
MenuContext/tree/current panel owner, actual art setter per initialized
source child in authored tree order. Parent then child recursive,
per-axis finite true float arithmetic with each child's own delta;
preserves actual Z on #1843 Position2D and zero source Z on #1877
Position Vector3. Source original gate skips uninitialized children
and includes hidden-but-initialized children. No generic stock fallback
or movement of unrelated roots. Other source control position paths
unchanged.

Verification exact R62 one-file no-fuzz dry-run and native NXDK i386
COFF PASS actual V30 headers with R63/R64/R65 optional source ABI.
Independent strict actual V30 physical typed source tree readback
(Asset R66). No full link/guest/input.
