# R239 — original shared MenuContext class static metadata constructor

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact #13954 MenuContext::.cctor 17B. Source logical static references only, no actual logger I/O or logging setup, empty texture creation, graphics, resources, UI/input, native/root/held or interrupted lane.

- Original 0000 call NLog.LogManager.GetCurrentClassLogger (MemberRef0x118), actual current declaring-class source call in exact same genuine MenuContext static constructor occurrence, genuine source callback. No inferred logger name or replacement logger. Original 0005 store exact returned typed logger reference (including genuine null) to actual static log field 0x040020c4. No log output or I/O performed by source.
- Original 000a ldnull, 000b actual static _emptyPixelTxt field 0x040020c9 store null; original 0010 ret. This is initialization of a nullable source field, not a generated empty pixel texture, renderer or actual resource. R220's later constructor branch consumes the real static field and original resource provider separately. SecondaryTarget/RenderTarget not written by this body.
- Actual class static source occurrence, NLog.GetCurrentClassLogger and actual retained static field stores mandatory external providers. No actual CLR static initialization activation or claim of source-root integration. C false unavailable/failed source, preceding original logger static store may remain if later null field write fails, no retry/rollback. DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **7/7 O0 and O2**. Abstract source callback fixture verifies exact source static ownership/get/logger store/null pixel store order, returned nullable logger, every callback failure and partial-write boundary. No actual logger, pixel asset, graphics or native verification.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_static_metadata.c test_menucontext_static_metadata.c -o /tmp/r239-test && /tmp/r239-test
    done
