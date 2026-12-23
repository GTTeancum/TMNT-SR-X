# Stage01 source/resource owner preparation (source-only)

## AttackList

The actual authored Attacks source resolves to 576 ordered typed rows. The
native owner projection emits real TATK v1 records, observes exact append
relations, mounts separate identical retained bytes as the actual native
AttackList, and verifies every emitted native pointer, final source GUID and
class. This is identity/initialization preparation only. Stock LvlAttack cannot
represent all source behavior: its DamageType enum, armor-no-grab, six contextual
animation groups, projectile step list, signed energy and other owned facts
must not be replaced by same-looking stock fields. The original typed row is
retained. Two actual names exceed the native fixed string buffer; native
unrepresentable name slots are empty, and full original names resolve through
the typed catalog. No TATK is an approved stock combat input. Source and native
identity remain valid only for the retained owner generation.

AttackID final GUID is serialized GUID 2; DerivedAttackID sets GUID 3 after
base. First source lookup precedes typed cast. EnemyAttackID.GetAttack #2859
is not global: it searches actual source actor MeleeAttacks then RangedAttacks
ordered settings GUID. Global AttackStats.Init #983 resolves last matching
DamageType source row and adds SlowedFX then CosmicHoldFX when paths exist.
Non-editor AttackList.Init #896 visits every row. Existing same-key pool with
enough bodies is skipped by AddPool #12987. Original AddPoolInternal #12991
loads real GameObjectData, names the instance, marks pool object, invokes
virtual Init, then marks Disposed and inactive before publishing non-saveable
object. All actual global pool dependencies are still required, not simulated;
the three actor source models plus exact native animator candidates now exist.

## Font and menu

The original empty FontID returns index zero. Global/Fonts retains actual
ordered rows; the first authored font resolves to exact full typed default
font. LoadFonts and GameFont.Init preserve source page identity. Its two
actual large source pages cannot be flattened into stock one-texture TFNT.
The source parser preserves all original glyph keys, main/outline/gradient
texture IDs and zones, kerning, offset and size. The private conversion
splits physical source pages into 512x512 RGBA8 native slices without
downsampling, checks exact native unswizzle pixels, and keeps source page/tile
coordinate relation. The draw geometry partitions original glyph rectangles
without dropping cross-boundary pixels. Real lazy native slice ownership,
shader/effect behavior and actual original controller ButtonRender markup
still must be supplied by product owners. Menu candidate host native reader
proof is not an actual menu render or original Init lease.

## Enemy and retained animation resources

All supported direct Enemy/Rusher/Shield/Beetle rows in the actual flattened
Scene are decoded in place, not replaced with similarly named loose actor
templates. Full typed field order and original wire wrapper components
are retained, with explicit source-reference classification. Exact global
and local attack reference projections do not imply live behavior.
Five newly prepared canonical native v4 sets join existing room assets.
Actual native parser and sheet decoder readback establishes data/sheet
provenance, not actor-specific authored message receiver, Init or Scene
admission. Body native resource gate additionally verifies real native
C3D texture backing, exact artifact key and extent against independently
owned original-source receipt. Data-only host parse remains insufficient;
a diagnostic guest residency observation does not mint a live product lease.
