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
#endif
