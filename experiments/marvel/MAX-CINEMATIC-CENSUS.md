# Complete Stage01 source CutscenePlayer eager dependency census

Original ParisEngine.dll CutscenePlayer.set_CutscenePath MethodDef #19721 validates its nonempty source path and calls ContextManager.LoadContent immediately at the serializer property read, before Initialized/Active checks, then SetCutscene. CutscenePlayerReadWriter #1643 reaches this property in its original typed row. CutscenePlayer.Init #19774 initializes the selected Cutscene. All thirty original first-room source controllers have nonempty authored CutscenePath; these programs are eager dependencies, not optional or lazy later wave effects.

Host verification read original Level01 typed scene and actual private original .zpbn resources. Fourteen exact programs passed complete typed EOF and source-only native metadata projection / copied section verification (including genuine row343 with zero casts but three actual actions). Sixteen have unsupported source readers/executor variants. No omitted row, placeholder, stock cutscene substitution, runtime mount or playable result.

| Original source ordinal | Controller | Authored CutscenePath | Typed source/projection result |
|---:|---|---|---|
| 70 | Taxi Stomp | `Cutscenes\Level01Spawn\Level01_TaxiStomp` | BLOCKED: ShakeCamera @1075 (first refusal offset) |
| 74 | IntroCutscene | `Cutscenes\Level01\Level01_IntroCutscene` | 21 casts / 29 actions; projected |
| 129 | BeetleBankHeist | `Cutscenes\Level01\Level01_BeetleBankHeist` | 2 casts / 12 actions; projected |
| 132 | BeetleEscape | `Cutscenes\Level01\Level01_BeetleEscape` | BLOCKED: ShakeCamera @3680 (first refusal offset) |
| 165 | BeetleBeforeBankHeist | `Cutscenes\Level01\Level01_BeetleBeforeBankHeist` | 10 casts / 35 actions; projected |
| 172 | Swarm | `Cutscenes\Level01\Level01_Swarm` | 3 casts / 5 actions; projected |
| 175 | Boss Intro | `Cutscenes\Level01\Level01_BossIntro` | BLOCKED: Hop @3310 (first refusal offset) |
| 176 | PostBoss | `Cutscenes\Level01\Level01_PostBoss` | BLOCKED: CameraFade @3250 (first refusal offset) |
| 180 | BossIntroEnd | `Cutscenes\Level01\Level01_BossIntroEnd` | 1 casts / 5 actions; projected |
| 236 | CS_SwarmerShake | `Cutscenes\Event_CameraShakeLonger_LowerIntensity` | BLOCKED: ShakeCamera @210 (first refusal offset) |
| 250 | CameraShakeShort02 | `Cutscenes\Event_CameraShake_Short` | BLOCKED: ShakeCamera @210 (first refusal offset) |
| 284 | SwarmOverlay | `Cutscenes\Level01\Level01_SwarmOverlay` | BLOCKED: Despawn @869 (first refusal offset) |
| 331 | CS_NewspapersActive02 | `Cutscenes\Level01\Level01_Newspaper02` | 2 casts / 4 actions; projected |
| 333 | CS_NewspapersDeactivates | `Cutscenes\Level01\Level01_Newspaper02b` | 1 casts / 3 actions; projected |
| 334 | CS_NewspapersActive01 | `Cutscenes\Level01\Level01_Newspaper01` | 1 casts / 3 actions; projected |
| 335 | CS_NewspapersActive03 | `Cutscenes\Level01\Level01_Newspaper03` | 2 casts / 4 actions; projected |
| 338 | CS_NewspapersDeactivateFailsafe | `Cutscenes\Level01\Level01_NewspaperDeactivatesFailsafe` | 1 casts / 1 actions; projected |
| 343 | CS_Passive01_SpidermanTrouble | `Cutscenes\Level01\Level01_SpidermanTrouble` | 0 casts / 3 actions; projected |
| 351 | VO_HintShielded | `Cutscenes\Level01Hints\Level01_Shielded` | BLOCKED: VO typed action sink @149 (first refusal offset) |
| 352 | VO_HintFlying | `Cutscenes\Level01Hints\Level01_FlyingEnemies` | BLOCKED: VO typed action sink @149 (first refusal offset) |
| 358 | Hint_Level01_webbings | `Cutscenes\Level01Hints\Level01_webbings` | BLOCKED: VO typed action sink @149 (first refusal offset) |
| 360 | CutscenePlayer_001 | `Cutscenes\Level01\Level01_EnviroSpideyMJ` | BLOCKED: VO typed action sink @149 (first refusal offset) |
| 361 | Enviro_Level01_EnviroSSCity | `Cutscenes\Level01\Level01_EnviroSSCity` | BLOCKED: VO typed action sink @149 (first refusal offset) |
| 362 | Enviro_Level01_EnviroIMmoney | `Cutscenes\Level01\Level01_EnviroIMmoney` | BLOCKED: VO typed action sink @236 (first refusal offset) |
| 363 | Enviro_EnviroSMnopaper | `Cutscenes\Level01\Level01_EnviroSMnopaper` | BLOCKED: VO typed action sink @149 (first refusal offset) |
| 379 | CS_Level01_CrowdIntro | `Cutscenes\Level01\Level01_CrowdIntro` | 17 casts / 69 actions; projected |
| 388 | CS_Level01_CrowdAlley | `Cutscenes\Level01\Level01_CrowdAlley` | 3 casts / 13 actions; projected |
| 399 | CS_Level01_CrowdBank | `Cutscenes\Level01\Level01_CrowdBank` | 13 casts / 61 actions; projected |
| 409 | CS_Level01_Van | `Cutscenes\Level01Spawn\Level01_Van` | BLOCKED: ShakeCamera @376 (first refusal offset) |
| 410 | CS_Event_CameraShake_Short | `Cutscenes\Event_CameraShake_Short` | BLOCKED: ShakeCamera @210 (first refusal offset) |

Actual runtime dependencies remain source-faithful actor/cast/resource providers and original Init/Reset/Tick dispatch; a native metadata projection is not runtime proof. The 16 blocked programs need real original ShakeCamera, Hop, CameraFade, Despawn and typed voice/audio payload/read/dispatcher support. Scene actor ordinal 250 and 410 share an original camera-shake key but separate source occurrences and actual native controllers.
