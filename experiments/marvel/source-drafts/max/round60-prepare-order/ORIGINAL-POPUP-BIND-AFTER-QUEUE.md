# R60 V27 actual pre-StartInit registration order correction

Actual V27 terminal phase24 (App/Outer/Boot prepared 1/1/1, no StartInit
continuation/worker source receipt) and exact private V27 native root.

Root currently calls `marvel_product_paris_runtime_prepare_outer` then
PopupRuntime.prepare, BootOverlay.bind_popup_native, ContextModal.prepare,
then actual ParisRuntime.resume_startinit.

Two impossible prerequisites at that point:
1. BootOverlay.bind_popup_native -> popup_root -> live requires the exact
   shared boot manager's prepared flag, not the overlay storage's flag.
2. ContextModal.prepare -> root requires the exact boot FadeFX mutex.
   Both boot.manager.prepared and boot.fade_mutex originate only in
   NativeBootRuntime.setup (the latter actual SDL_CreateMutex) during
   g_visit(MARVEL_GLOBAL_INITIAL_CONTEXT).
No other source initialization writes those prerequisites. Popup's actual
ContextManager.Init/Reset was retained earlier; its owner is not replaced.

The verified source GlobalBootOrder.start resumes preloading and StageList,
then queues the actual initial source context and finishes source StartInit
tail before returning. BootContextManager.prepare at that real queue
sets prepared=true, queues real original Logo request, but no loader Tick
or modal Show occurs before the first outer. Original source order
(ContextManager.Init's Popup first; StartInit's initial context queue;
then outer ContextManager.Tick) remains unchanged. Move only the optional
Popup observation/registration block just after successful synchronous
resume_startinit, before stage receipt and outer loop. Do not fabricate
source manager state, make a fake fader, relax a guard, move a source
Popup.Init/Reset/Show, or perform actual input.

Existing Main-only regression word648 passive source phase markers before
handoff: 201 resume_startinit attempted; 202 actual PopupRuntime.prepare;
203 actual overlay native bind; 204 actual modal.prepare; 205 all complete.
Later original handoff diagnostics overwrite that slot as previously.
No changes to existing words0..647, source branch predicates, no-input
admission, EULA, input, source Save, or Story route.

Verification: exact no-fuzz1/1 patch against V27 root source
SHA4eaec74e8ec335d7c09d238e9acb3aa5465017a83ecd30ad1c8e122fb405c9a8;
patched SHA7970feba067e15017b9f7ab859c035eb093a154af835f042021ba18cdbe0cd4a.
Native NXDK i386 COFF compile PASS with actual Main-only/Modal/Title/
StageSaveProgress/normal-video source macros and native writer disabled.
No native link or independent guest.
