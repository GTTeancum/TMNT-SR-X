# R40 — source synchronous initial Loc0 frontend text read

SIP2 actual native source read all 13 Loc tables, selected actual English
0, actual Japanese-mode setter/source loc_serial1. Original Message0
delivery failed before source notification completion. Exact current
frontend adapter required finalized loc_ready and nonzero loc_receipt,
although original CurrentLanguage setter sends synchronously before those
source writes. Original lower-level Loc reader already has strict
notification_current source proof. Actual MultiDash DialogControl.ResetText
calls the frontend adapter, and its source pre-Loc INVALID STRING fallback
explicitly refuses whenever any source language table is populated.

This narrow patch admits only actual reached initial LOC_INIT,
same original complete source tables, current synchronously in-flight
selector/notification and first true source serial1, with ordinary
lower-level typed source text lookup. No partial data, new language
selection, fabricated final receipt, or post-Init fallback. Existing
finalized Loc path unchanged. Actual pre-font Dialog still executes the
independently source-proved FontCount0 parsing branch, not fake glyphs.

No-fuzz application and native NXDK syntax PASS on actual recovered
normal boot stage, Xbox notified. Actual notification/normal startup
after this source correction not claimed until guest run. No source
audio, user acceptance, or gameplay inferred from this source patch.
