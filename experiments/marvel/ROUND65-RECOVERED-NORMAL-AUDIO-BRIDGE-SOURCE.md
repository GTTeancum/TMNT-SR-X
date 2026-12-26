# Exact recovered direct normal boot audio bridge/source ABI

Pinned pre-reset source e7bcb6a115949f23cc9d215592717901aa5f43a1 had
raw bridge C/H, with later normal source deferred and occurrence patches
separately committed. Current actual recovered Xbox candidate had already
selected direct R43 native BootRuntime C, R45 FrontendAudio C/H hunks and
other actual source-owner patches, but raw bridge C/H and missing deferred
`NativeBootRuntimeConfig.audio_init` header field/signature. Applying all
of R45 blindly would double-stack the frontend hunks or require fuzzy
bridge context. Instead use these exact direct three source snapshots.

Private reconstruction from actual co-builder source before the bridge
selection applied `original-boot-deferred-audio-source-prefix.opt-in.patch`
**bridge C/H hunks only**, then
`original-native-logo-audio-occurrence-receipt.opt-in.patch` **bridge C/H
hunks only**, exact no fuzz. Also applied exact deferred-prefix **runtime.h
only**, preserving all the actual current other source header fields.
Existing direct native BootRuntime C already calls the actual
`config.audio_init` path; do not reapply its older deferred source patch.
R45 FrontendAudio C/H were already selected; do not reapply. Fresh actual
bridge native i386 COFF and direct native BootRuntime C syntax both passed
using coherent current stage headers. Current co-builder selected actual
stage C/H and runtime.h independently SHA/byte-compared identical to these
three snapshots. All exact previous source behavior, no new source gate
or fake observation.

Source scope: real original SoundID negative cache retry until actual
published source list index, source Master direct index, exact Logo
Play/Stop source dispatch counts and actual native endpoint when reached,
source Video media owner/phase; no artificially earlier Audio.Init wait,
playback event, source EULA/selection or fake current context. Preserve
R62 PCM changes and R63 separately selected source EOF patch. This
manifest records direct source recovery integration, not a fresh native
link, guest screen or normal Video/Title progress.
