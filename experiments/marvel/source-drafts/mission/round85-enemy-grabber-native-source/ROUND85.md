# R85 distinct actual EnemyGrabber virtual source leaf
 
After R84 complete actual typed source read, this standalone source
adapter requires real already-constructed native Enemy base, exact
same accepted typed distinct EnemyGrabber row, source context/Scene/
actor/incarnation, independent actual class and original source visit
authority. No actor creation, clone, generic fallback, or source root
activation. Actual physical factory/native subtype remains pending.
 
Original Game.exe #7839 virtual GetGrabMultiHit uses CurrentEnemyAttack,
actual AttackList Count and step+1, independently repeats current list
and current step before actual AttackID.GetAttack and castclass
MeleeAttackStats. Inherited #7446 IsThrow reads actual Name (twice only
if nonempty) and case-sensitive Contains("Throw"). If next attack is
throw, return null immediately, never configured base fallback. If
no next step, reference compare actual CurrentAttack and actual
GrabMultiHitAttack.GetAttack, only equal reads CurrentAttack again and
returns same pointer. All callbacks distinguish genuine null result
from absent source provider.
 
Inherited #7449 exact Enter tail from IL00c6 after actual StartGrab and
multihit/animation prior branch: GameInfo.CurrentStageData, IsPrologue,
actual PlayerManager.LocalHostPlayer, Hero1 literal Disabled=false.
Actual setter only reached on real original grab, no Save unlock or
user consent/selection mutation. Tick scope #7449 IL010e–0151:
actual GrabTarget null -> StopGrab(3), return; actual StageData.Prologue
and actual GrabTarget read twice, castclass Player/IsActivePlayerObject
true -> return without original virtual GetGrabMultiHit/update. Else
CONTINUE tells existing genuine inherited StateGrab runtime to execute
remaining real source body. No synthetic timer, state, grab or attack.
Root must authenticate exact phase, actual native target/actor, actual
HeroInfo owner and real source getter/message boundaries. This leaf is
not the complete inherited Enemy state runtime.
 
Native restored NXDK i386 COFF 1/1. Host UBSan explicit callback identity
fixture PASS (next melee result, next throw null, no next mismatched/null,
equal reference, invalid source visit, source actual Prologue-conditioned
Hero1 setter, active target early-return, nonactive continue, null target
StopGrab3, invalid source owner). Host fixture uses opaque test identities,
not actual player/body or gameplay. No actual R80 roster mutation,
runtime activation, guest or push.
