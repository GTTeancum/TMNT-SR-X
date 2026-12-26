# R53: actual completed custom output receipt (normal diagnostic)

Source-only native receipt correction for actual reached V18. This is
not a new render pass, source game behavior, screenshot-only detour, or
approval/user input change. V18 reached original VideoContext and two
real native custom frame reads/uploads/draws but qualifying first video
completed-frame receipt remained false. The diagnostic normal end
criterion explicitly needs a real first Video frame, real native
natural source EOF and actual Main title. Existing receipt logic
hard-coded the ordinary logical 480×270 display target, whereas selected
Wave R66/R67 original custom source route bypasses it.

The renderer's existing successful present computes and retains actual
latest output target pixel count and checksum, for either ordinary
logical display or direct custom output physical viewport. New
`original-completed-custom-frame-receipt.opt-in.patch` changes only the
read-only `marvel_product_paris_runtime_read_completed` function:

- Existing owner/current latest source outer frame and no-worker/no-open-
  frame/mutex guards preserved; backend must report exact completed
  target with no current open target.
- For genuine retained original_custom_pass, require separate actual
  custom_output target (not display/post), backend completed identity,
  freshly queried actual HAL scanout viewport exactly matching retained
  native device/viewport, actual
  `tmnxRenderCompletedOriginalCustomPixels` and actual dimensions.
- For ordinary source pass retain actual 480×270 display target proof.
- Both independently hash actual completed source target pixels and match
  renderer's existing retained checksum/count. Actual pixel count is
  returned (custom physical viewport, not fabricated129600). Invalid
  context/target/dimensions/proof fail closed; output parameters unchanged.

Exact actual V18 predecessor C SHA256
`262f331672709cac6fd9736bbd925581dc550f2aff87e6c9aec20da726f94db6`.
Apply separately after Wave R66/R67 custom source renderer. Zero-fuzz
dry-run PASS on native V18 stage; isolated NXDK actual i386 COFF C
compile PASS. No ABI change. Host exact extracted function fixture
`verify_completed_custom_frame_receipt_host.py` compiler UBSan PASS
for ordinary480×270 and custom640×360, with wrong target, pass kind,
geometry, pixel count/checksum, context, outer, native open and actual
worker negatives. Host arrays are explicit test fixtures, not native
frames, gameplay, or actual output proof. No new actual guest run in
this lane; Xbox is sole next builder and Wave owns actual stream fix.
