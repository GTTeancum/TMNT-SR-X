# Distinct EnemyGrabber source class, full strict Prologue Scene host read
 
Fresh Game.exe original EnemyGrabber extends Enemy (which extends
NonPlayerCharacter -> Character -> Actor2d). Declares exactly two
methods: #7840 ctor literal calls Enemy ctor #7465; #7839 GetGrabMultiHit
virtual override (newslot=false, base Enemy #7444 newslot=true).
No derived Init/Reset/Tick/ProcessMessage/AddMessageLinks/StartGrab/
StopGrab/Release override. Therefore actual runtime class must retain
exact inherited Enemy lifecycle (#7239 Init, #7247 Reset, #7258 Tick,
#7261 AddMessageLinks, #7262 ProcessMessage), Character/NonPlayerCharacter
base and derived virtual GetGrabMultiHit. No new pool or base fallback.
 
Exact #7839:
- 000d actual CurrentEnemyAttack nonnull test, repeated 0015 getter,
  actual AttackList.Count, CurrentAttackStep+1; if Count > next,
  independent 002f CurrentEnemyAttack getter, AttackList and next step,
  AttackID.GetAttack #871, actual castclass MeleeAttackStats.
- 0058 virtual IsThrow #7446 (nonnull/nonempty actual Name,
  Name.Contains("Throw") case-sensitive); if false return same actual
  next attack reference, else null immediately. Unlike base #7444,
  a next throw does NOT fall back to configured GrabMultiHitAttack.
- If no next step, 0064 read actual CurrentAttack, 006a configured
  GrabMultiHitAttack property, 006f actual GetAttack; reference compare;
  only if same reference, independent 0077 CurrentAttack getter returned,
  otherwise null. Do not invent fallback for inherited zero GUID ID.
 
Original inherited Enemy.StateGrab #7449 Enter actual GrabTarget guard,
StartGrab and virtual GetGrabMultiHit, increment CurrentAttackStep only
if genuine multihit then StartGrabMultiHitAttack; actual grab duration/
animation. Actual Prologue StageData.IsPrologue branch gets real
PlayerManager.LocalHostPlayer, Hero1.Disabled=false (IL0107/0108).
Original Tick reads actual target and Prologue, if actual target Player
IsActivePlayerObject then returns at0151 before multihit update. Only
actual source grab triggers this authored hero enable. Inherited
StopGrab #7451 restores target vertical flip, conditional abort state,
actual body displacement speed/accel/max speed, calls Character.StopGrab.
StateThrow #7452 actual GetThrowAttack, true DamageInfo,
StartThrown/Message/animation/attack-step, actual authority and
animator completion. These source methods are not implemented by the
typed reader. No fabricated grab, target, hero unlock or input.
 
Original ParisSerializers EnemyGrabberReadWriter #311 if null constructs
actual distinct EnemyGrabber then directly calls EnemyReadWriter #269
(no derived typed Read calls). Optional distinct role enum appended after
R82 BREAKABLE_SPAWNER under TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT; exact
inherited NPC/Character/Enemy reader, role is not MARVEL_COOKED_STAGE_ENEMY.
No broad parser relaxation or stock runtime mapping.
 
Actual recovered authorized LevelPrologue decoded220321 SHA256
b3982ecce2792ea1edc48349e832d25a7f2896f4fd5b83208874cd9400e222a4.
R82 then R84 exact no-fuzz on pinned source. Host UBSan actual complete
bounded row50 (5760 at offset130087), rows51–53 same distinct type.
Actual AnimationSet Animations\Enemies\BugGrabber\BugGrabberRank01,
GrabMultiHitAttack/ThrowAttack inherited zero GUID. Final strict full
typed Scene EOF PASS: 67 rows, 9577 fields, 66 groups, 58 group members,
4 distinct EnemyGrabber, actual accepted_scene exact original buffer.
Original source BaseScene Level\Scene2d\LevelPrologue\LevelPrologueArt
already flattened in cooked source; actual Playfield
Level\Playfield\LevelPrologue\LevelPrologue, HUD Paris.Game.HUD.MainHUD,
music 00_Prologue, intro empty. No further unsupported row.
 
Host command same four original reader C files as R83, with R82 and
R84 source patches and -DTMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT. This is
typed source host read only; no runtime class Init/Reset, actual
native level mount/render, source selection, guest, asset output or
repository push.
