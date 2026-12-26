# R80 – actual native Popup binding first-failed subgate telemetry

Actual V27 normal guest terminal phase24 after App/Boot/Outer prepared,
before original resumed StartInit. Actual source root phase24 contains
outer prepare, Eula Popup aggregate preparation, actual overlay bind,
Modal owner preparation and actual StartInit resume. Record does not
identify which returned false. Exact current source binding audit does
not demonstrate premature Loc/Fonts absence: actual Popup/DLC source
constructor/reset/presenter state are already required at original
ContextManager/DLC Init, but the bind checks full retained runtime
owner and same actual manager. The observed V27 terminal is insufficient
to weaken any predicate or claim a cause.

Optional C-only patch against exact private V27 source adds only
SDL_atomic_t marvel_popup_bind_diagnostic; normal live and popup checks
evaluate the identical predicates in same order. Actual native Popup
storage binding only writes the observed subgate:

- 0 not entered
- 1 actual bind entry
- 10 basic overlay runtime identity
- 11 actual native Boot manager prepared and owned
- 12 actual SavingHUD/Popup source context owner including original
  SavingHUD message link0
- 13 actual DLC source owner
- 14 exact Popup/DLC context identities
- 15 actual complete Popup menu owner
- 16 actual complete DLC menu owner
- 17 actual SavingHUD presenter's retained source tree and readiness
- 20 actual native overlay storage
- 21 same actual global/overlay/BootManager ownership
- 22 exact Popup/DLC MenuContexts
- 23 actual application owner epoch
- 24 actual prepared EULA native/request owner bound to same Popup
- 30 previously unbound and actual native queue0/request not queued
- 100 genuine completed storage bind

Read atomic variable on root observed phase24 failure alongside actual
per-call entry/return markers. No source diagnostic playback, fake
context or input, accepted consent, source behavior or current guest
changes. No proof of a specific failed subgate until actual native run.

Verification: exact V27 private source no-fuzz dry-run and actual native
i386 COFF compile PASS. No link or new native run.
