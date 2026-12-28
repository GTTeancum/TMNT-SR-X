# Original shared GroupID direct StringID constructor

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #12836/#12837 call direct non-indexed String default #9156 or named #9157 on the same typed GroupID; both compose the extracted shared constructor source. Actual #12839 setter retains unconditional null cached group, direct #9673 and final property notification #9158. An actual GroupID cannot dispatch its virtual setter to the generic base instead. No actual group lookup or scene, registry, resource, or native/held operation.

Strict C11 O2 UBSan PASS218: 181 earlier regression checks, 37 new constructor and failure checks. No actual runtime object.

Reproduce the prior exact two-file chain documented in recovery-shared-render-priority-id/README.md, then:
    P=marvel-drafts/wave/recovery-shared-group-id
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/group-id.opt-in.patch"
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I marvel-drafts/mission/round160-shared-original-scene-get-player "$R/verify-original-collection-string-raise.c" -o /tmp/root-groupid && /tmp/root-groupid
