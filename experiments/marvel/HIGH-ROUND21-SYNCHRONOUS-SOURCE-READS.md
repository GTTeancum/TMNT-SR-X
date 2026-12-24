# Round 21 – exact synchronous source registry/pool reads

## Purpose / original boundaries

The original source still owns GameObjectPoolManager, exact template names and
GUID uniqueness, physical per-body construction/Init, source disposed time,
oldest-disposed selection and the source SpawnObject lifecycle. These source
updates avoid repeated identical deep read proofs only inside one synchronous
native call. They never fabricate a pool, body, participant or selected input.

* A genuine isolated class-local no-extra-GUID domain (explicit hook flag;
  production callers and any opaque remaining GUID owner retain the existing
  independent callback) performs its full recognized current class/global
  dictionary proof and verifies that no Hero allocation exists in the actual
  CommonRuntime table. Immediately in that SAME call, the actual per-pool
  exact native dictionary and GUID/member scan runs. There is no arbitrary
  intervening callback or retained success cache. Loose bodies still have
  independent source GUID reads; detached clone IDs remain separate.
* CommonRuntime's structural array member test now directly checks bounded
  aligned exact actual sidecar address and registered flag. Actual source
  class, resource, member incarnation, physical body and GUID are still
  independently checked as before.
* One original Hero native list append/body registry publication has an exact
  same-body current typed lease/dispatch batch. The generic source registry
  still executes every current template, materialization, native allocation
  and disposal-time read in its established order. Full actual source
  BodyOwner and native lease checks bracket the operation. The material
  callback may use the batch only for the exact current body, generation
  and typed template row. No valid published row survives failed end proof.
* In the attached-hero class diagnostic, each individual candidate's
  original disposed-time read (and selected body final independent ownership
  read) has its own exact body/generation/type/native pool dictionary
  read-only bracket. Full independently verified current global pool class
  and source lease authority before and after; inner visits independently
  recheck current exact pool shape/unique dictionary key+generation and
  the actual body's allocation, source materialization and retirement time.
  All generic registry callback orders and oldest candidate order are
  unchanged. No authority is carried to the next candidate or frame.
  Detached standalone source tests without a global dictionary retain
  the previous generic path.
* Mission owns the independent actual source registry fresh physical proof and
  optional original detached-clone Init source-template transaction; these are
  not duplicated in this lane.

## Verification

Host native-header C11 -Wall -Wextra -Werror syntax checks passed for changed
pool/common/spawn source. verify_stage01_scoped_pool_read.c is an explicit
UNIT ONLY structural test (do not link into product); UBSan passed real
function checks of current exact dictionary shape/key/generation/unique row,
and negative controls for stale count/generation, persistence, same-key
duplicate, missing qualified scope and owner fault. Existing UNIT ONLY
verify_stage01_native_pool_registry.c also rebuilt and passed UBSan,
including duplicate member/native stale generation/source lease controls.

Actual prior guest evidence remains distinct: Camera175 all175 source classes,
100 real detached clones, full30/140 source cast receipt, original camera reset
and permission. CameraHero V4 actually reached all5 original native Nova
materializer READY, but its runner timed out before final native source pool
receipt and actual attachment. No scope SpawnObject, selected Story player,
movement or gameplay is reported from this source-only R21 change. V5 needs
sole Xbox helper native guest verification; these changes were sent to that
builder. Full412 actual source guest scope status likewise belongs to the
sole Xbox helper. Original collision source prior R19 numerical tests remain
separate (no fabricated source body Tick or selected input).

## Source manifest

Copy same-basename files into experiments/marvel/ source-only; the test file
is host-only. For actual source joint diagnostic, Mission sets
scoped_class_guid_domain=true ONLY in its already authenticated complete
local CLASS_PROOF no-extra-domain callback. Default is false and unchanged.

* marvel_stage01_instanced_pool_runtime.c
* marvel_stage01_instanced_pool_runtime.h
* marvel_stage01_common_runtime.c
* marvel_stage01_source_hero_pool.c
* marvel_stage01_source_hero_pool.h
* marvel_stage01_class_hero_spawn.c
* verify_stage01_scoped_pool_read.c
* HIGH-ROUND21-SYNCHRONOUS-SOURCE-READS.md

No original binaries, gameplay assets or converted assets are included.
