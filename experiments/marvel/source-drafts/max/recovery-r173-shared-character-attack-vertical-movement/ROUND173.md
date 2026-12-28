# R173 — shared original Character.ApplyAttackVerticalMovement

Source-only shared original Game.exe #5453, exact 165-byte method, Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; exact ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. No physical simulation or per-hero/room values.

Original reads CurrentAttack once into local; genuine null returns. Original #5454 StartAttack can invoke it before writing CurrentAttack, so the reached current row must not be replaced by StartAttack's input argument. This is the shared body also called by #5462 OnAttackAnticEnd. Each of the following three operations independently reads BodyComponent.Displacement for setter receiver followed by a second BodyComponent.Displacement for getter, on same retained actual displacement:
- Speed: actual getter then local row #1020 AttackerVerticalSpeedZ, actual WithZ, setter.
- Acceleration: actual getter then GameSettings.Singleton, #3076 GravityAcceleration, local row #1022 AttackerVerticalGravityFactor, Single multiplication, actual WithZ, setter.
- MaxSpeed: actual getter then independent fresh GameSettings.Singleton, #3078 GravityMaxSpeed, local row #1022 AttackerVerticalGravityFactor again, Single multiplication, actual WithZ, setter.

Original Engine #12438 Vector3 overload WithZ copies X and Y, supplies Z; #12444 different Vector4 overload excluded. Source property backing fields directly confirmed, no invented defaults, no sign clamps or normalization. Exact actor and visit proof, actual local typed row retained, fresh body/displacement and settings getters. Missing or mismatched actual receiver fails; no default body, settings, row or gravity. C false means unavailable/failed provider, possibly after earlier effects; not source no-op or retry. Reuses R170 current attack getter and R167/R168 actual typed row, body component, displacement, speed/max setters, vector type. New generic Character callbacks for acceleration and GameSettings/method properties; not Player-only settings owner or remembered stage. Actual #5453 provider may be wired into R167/R172 callbacks only when qualified; no active integration made.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **35/35 O0 and O2**. Abstract host fixture: genuine null early return, full order and independent six body/displacement visits/two settings/two factors, distinct source values and Z math, X/Y signed zero preservation, NaN factors preserved, failure at every callback and mismatched displacement/null body/settings. No actual actor, model, world, physics, user input, root or gameplay. No native compile/guest/held work or original executable execution.

Reproduce from this folder:

    C=/path/to/R168-corrected-R167
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$C" -I ../recovery-r169-shared-character-stop-attack \
        -I ../recovery-r170-shared-character-update-attack \
        marvel_original_character_attack_vertical_movement.c test_character_attack_vertical_movement.c \
        -o /tmp/attack-vertical-test && /tmp/attack-vertical-test
    done
