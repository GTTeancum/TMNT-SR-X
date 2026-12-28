# R206 — original Player constructor post-base logical suffix / reusable Character MaxHP setters

Read-only Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9581 Player::.ctor 545B, exact tail [0202,0221) only after actual full Character::.ctor #4989 returns at IL0202. R204/R205 finish prior source fields, but Character agent's #4989 complete body is **not yet qualified**. Suffix must not be activated or reported as completed. Actual complete base same source occurrence receipt external; no positive base-return fixture.

- Source first actual GameSettings.Singleton → #3020 StartingMaxHP Int32 → Character.set_MaxHP #5317 nonvirtual, then #4997 ShakeOnHurt=false, then #5170 CanGrab=true. Actual same Character receiver identity. Last two source methods each store exact backing field only. Source call order after real complete parent receipt preserved; no earlier duplicate HP/grab behavior, no fabricated stat.
- Actual #5317 reads Character._damageTaker and calls actual Engine DamageTaker.set_MaxHP #20134. That method reads actual retained DamageTaker.HealthStat #20127 and obtains original virtual IHealthStat setter. Reuses existing Character damage-state provider MARVEL_DAMAGE_FIELD_CHARACTER and health_stat for exact retained identity, no aggregate role or replacement default HealthStat. Null actual references stop before callvirt.
- Actual Engine HealthStat.set_MaxHP #20170 complete source: store Math.Max(0,value) to actual _maxHP; then independently read _hp, _minHP, _maxHP in order; source ParisMath.Clamp Int32 #12377 clamps upper to lower if upper<lower; store actual _hp. No guessed current HP, feedback or damage application. Stored max remains zero even if min>max, source clamped HP becomes min. Actual source Math.Max and integer Clamp semantic behavior preserved.
- Original .PlayerHealthStat #11228 is genuinely distinct virtual implementation (same GamePlayerInfo.Heroes[index] MaxHP then actual own HP getter/setter). This source owner does not flatten to base HealthStat. Actual resolved method #11228 requires a complete external genuine source callback, receives exact supplied Int32 unchanged; unknown resolved method stops. DamageTaker ctor #20126 originally creates default HealthStat and actual #4989 contains no reassignment; nevertheless actual virtual provider must qualify genuine receiver, no inferred class. No new real holder, selected player or live stats.
- Source adapter reuses R177 original object occurrence type and Character existing damage-state retained actor/taker/stat types. No actual source actor, HP effects, input/asset/network/native/root/held execution. Original binaries unexecuted. Actual Character helper notified to reuse shared #5317 when completing its own source suffix, no duplicate source.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **22/22 O0 and O2**: shared actual setter chain order, every reached callback failure, negative MaxHP/min>max original clamp, Int32 extremes, base vs genuine resolved derived external setter, unknown resolution, null taker/stat, direct bool setters. Player ctor suffix test **only** missing real complete Character parent stops before any suffix getter/setter; no fake completed parent or successful whole-ctor test. Opaque local tokens/scalars only.

Reproduce:

    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    D=../../character/recovery-shared-damage-state
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" -I "$D" \
        marvel_original_player_constructor_postbase.c test_player_constructor_postbase.c -o /tmp/player-ctor-postbase-test && /tmp/player-ctor-postbase-test
    done
