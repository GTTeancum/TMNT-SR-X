# Original shared ColorID and OptionalColorID logical source
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #17321/#17322 direct #9166/#9167 indexed StringID constructors. #17337 distinct actual ColorID default child before named field, actual Color.White, then Object ctor. #17331–34 retained properties; #17335 actual named field, direct shared #9675 IsEmpty, true uses raw fallback, false fresh named field then genuine virtual #17323 GetColor. No invented named resolution or renderer, settings, cache/asset lookup. Original typed packed XNA Color alias reused.

Strict C11 O2 UBSan PASS12 retained/nullable property, actual shared IsEmpty branches and missing actual constructor gates. No positive whole ctor or actual named-color provider. No actual UI/scene/assets/native/held.

Reproduce exact shared indexed/render/group header replay as recovery-shared-group-id; use replay dir C.
    P=marvel-drafts/character/recovery-shared-optional-color-id
    M=marvel-drafts/mission; X=marvel-drafts/max
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I "$C" -I "$M/round182-shared-original-collection-id" -I "$M/round160-shared-original-scene-get-player" $(for e in "$X"/recovery-*; do printf '%s ' "-I$e"; done) "$P/"*.c -o /tmp/root-optional-color && /tmp/root-optional-color
