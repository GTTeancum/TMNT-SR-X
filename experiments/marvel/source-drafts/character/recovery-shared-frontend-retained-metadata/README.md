# Original shared frontend retained metadata queries

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58, ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original Engine #14071 MenuObject.Visible: own field false short circuit; true uses actual nullable parent guard, fresh parent read and actual virtual body #14071; genuine object/visit qualification. #14058 parent and #15117 retained Animator getter. Original #1696 panel nullable underlying control direct base query; #1698 actual Animator getter, #1684/#1688/#1699 retained booleans, #2091 nullable panels array and #2092 Int32 max players, #1629 retained modifiers flag. No actual CharacterManager/roster/Save/input/render or selection. Logical query source only.

Strict C11 O2 Werror UBSan PASS16 isolated abstract cases fresh parent, virtual identity, nullable controls/Animator, direct property types and failure/no output. No native or held work.

    P=marvel-drafts/character/recovery-shared-frontend-retained-metadata
    M=marvel-drafts/max; C=marvel-drafts/character
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in "$M"/recovery-* "$C"/recovery-*; do printf '%s ' "-I$d"; done) "$P/"*.c -o /tmp/root-frontend-meta && /tmp/root-frontend-meta
