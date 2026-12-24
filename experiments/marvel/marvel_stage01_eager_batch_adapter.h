#ifndef MARVEL_STAGE01_EAGER_BATCH_ADAPTER_H
#define MARVEL_STAGE01_EAGER_BATCH_ADAPTER_H
#include "marvel_stage01_eager_session.h"
#include "marvel_stage01_native_class_batch.h"
bool marvel_stage01_eager_batch_construct(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
bool marvel_stage01_eager_batch_owns_shell(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
bool marvel_stage01_eager_batch_owns_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_eager_batch_init(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_eager_batch_verify_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_eager_batch_reset(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_eager_batch_verify_reset(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
/* Exact concrete source Enemy/Rusher/Shield.PostReset reached individually in a
 * qualified class diagnostic after original Reset; this never asserts a
 * complete layer PostReset. Existing real CamBlock/spawner registry required. */
bool marvel_stage01_eager_batch_post_reset(MarvelStage01EagerSession*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_eager_batch_verify_post_reset(MarvelStage01EagerSession*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
/* Exact source CamBlock ResetWave writes for actual plain Enemy only.
 * Original Enemy -> Character -> GameObject2d -> ParisObject chain
 * has no message35 handler, EnemyRusher override has 58/114/130 only,
 * TrooperShield has none. Direct initialized #35 ends without mutation. */
bool marvel_stage01_eager_wave_enemy_set_active(MarvelStage01EagerSession*,const MarvelStage01ClassAdmissionProof*,SceneObject*,bool);
bool marvel_stage01_eager_wave_enemy_message35(MarvelStage01EagerSession*,const MarvelStage01ClassAdmissionProof*,SceneObject*,SceneObject*);
#endif
