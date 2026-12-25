# Recovered native original effect-program fixture

Use only authorized user original source Content and source-only private
branch snapshot. This is not a product renderer frame or normal boot.

The recovered native guest uses a tiny NXDK source executable that reads
original FXB from D:\Marvel\Shaders and source MSFX from
D:\MarvelNative\manifest. Native WinAPI file opens, exact sizes, strict
EOF and SHA-256 are verified. Compile the recovered
`marvel_original_effect_scope_main.c` as main.c, current corrected
`marvel_original_effect_program.c/.h` (Wave native exact mathematical
exp2 x87 correction, avoiding actual unimplemented NXDK exp2f assert),
`marvel_source_sha256.c/.h` and `cooked_scene_read.h`, with official
pinned NXDK/LLVM19.1.7. Minimal Makefile:

```make
XBE_TITLE = Marvel\ source\ effect\ fixture
SRCS = $(CURDIR)/main.c $(CURDIR)/marvel_original_effect_program.c $(CURDIR)/marvel_source_sha256.c
CFLAGS += -DTMNX_XBOX
NXDK_LDFLAGS += -map:$(CURDIR)/effect-scope.map
include $(NXDK_DIR)/Makefile
```

Stage exact nine original FXB: IndexedEffect, SimpleShaderEffect,
GradientFontEffect, InnerOutlineFontEffect, InnerGlowFontEffect,
TintedFlashEffect, IndexedTintedFlashEffect, OutlineEffect, CRTFilterEffect.
Generate MSFX via `marvel_original_effect_source_manifest.py`; actual
expected source hash d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e.
Pack only these source files, manifest and XBE. Re-extract XISO independently
and compare every source-relative path, extent and SHA. Use existing
`run_native_guest_receipt.py` with actual link map, exact user authorized
Xemu files, actual XISO and 128 record words. No synthetic screenshot.

Actual recovered Dec24 source EFX1 V2 Xemu guest LOAD terminal phase20:
9 independently exact original FXB decoded, all 9 vertex shader and 9
pixel shader CPU mathematical program executions, 9 malformed envelope
rejections, 3 point-clamp checks. Source bytes25080. Actual CRT pixel
program259 source instructions, fixture result RGBA
0.2155533135,0.3138201237,0.4799521565,1. Native mathematical interpreter,
not original GPU rasterization, source Renderer.Init or user navigation.
Record SHA b6f13924911117153e4028bac6a3adb664d26d4b8f03817eb246572c9a38614b.
XBE SHA 2b1cde3d5c50a883a32d91cb9dee22126589b48a2a4231f0c3b0c3f91998fbfa;
ISO SHA 256a8ffa6d7970dfdd923871150a233c2d881abbe3a8a67e849f801b4bebc27d.
11 exact source/native disc readback files. Previous reported CRT native
exp2f assertion conclusively fixed in this independent source scope.

The newly provisioned cloud VM has restored exact public NXDK commit
848bc0e9b4cfbc07905b95acd63d7a08f82f89dc and all eleven exact recursive
gitlinks; official signed Debian package index via trusted sqv keyring,
20 verified user-local packages including LLVM/Clang/LLD19.1.7, CMake3.31.6,
bison3.8.2, flex2.6.4. Actual SDK 19 native library outputs and official
sample source XBE compile/link complete. Official Xemu0.8.141 AppImage
vendor public release digest verified; blank official HDD source and actual
user-supplied boot archive reverified from authorized share. Actual offscreen
GL4.5 Mesa host and this native guest record now verified. Source snapshot was
restored in the writable scratch workspace; lost former private generated
artifacts are not asserted to still exist.
