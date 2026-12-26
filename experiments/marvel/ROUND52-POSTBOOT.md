# R52 source-only future postboot predicate

Separate optional source correction for the genuine future actual Main→
MissionSelect→CharacterSelect→Illustration→Stage path; not integrated
into active V18 preboot native guest. This is the same original
ParisEngine ContextManager.Tick MethodDef #20065 0x29c..0x2ac (Mission
R52 main correction). Nonzero loading state passes that gate; zero skips
the old subtype. Existing actual postboot async suppression, real worker,
popup/debug/freeze, actual fixed source visit, registered subtype dispatch,
pause and DLC callbacks are unchanged. No selected Story, roster, user
input/legal acceptance, or source switch is invented.

- `original-postboot-context-tick-loading-state-source.opt-in.patch`
  exact zero-fuzz on the current recovered postboot loader C.
- Private native syntax verification: actual recovered headers plus
  historical source-only `original-product-postboot-threaded-context-entry`
  and `original-product-postboot-shared-context-state` prerequisites.
  The latter header applies exactly; its C snapshot append hunk in
  private test copy was rebased to preserve the later original
  `s->handed_off||gContextLoading==loading` backing guard. This is not a
  full production postboot link/run or a new context owner. The one
  corrected postboot loader C produced actual native i386 COFF PASS.
  Current V18 root still lacks genuine postboot provider registration.
- `verify_postboot_loading_gate_host.py` exact expression fixture, UBSan
  PASS for source states0..5 and each existing guard. Not guest/actual
  postboot transition proof.
- Apply the new patch separately when integrating actual postboot source
  prerequisites (do not double apply preboot R52). Existing High future
  Stage pool/lifetime sources still require genuine selected Stage and
  actual postboot native loader context.
