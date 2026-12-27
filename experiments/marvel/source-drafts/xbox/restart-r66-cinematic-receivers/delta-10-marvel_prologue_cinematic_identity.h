#ifndef MARVEL_PROLOGUE_CINEMATIC_IDENTITY_H
#define MARVEL_PROLOGUE_CINEMATIC_IDENTITY_H
#include "marvel_scene_identity.h"
/* No implicit registration or pointer-to-handle casting. Actual already
   registered native source controller and exact lifetime in same scene. */
static inline bool marvel_prologue_cinematic_controller_identity(const MarvelSceneIdentityOwner*o,SceneObject*b,uint64_t incarnation,MarvelSceneIdentity*out){
 if(!o||!o->slots||!out||!b||!incarnation)return false;MarvelSceneIdentity id=0;
 for(size_t i=0;i<o->capacity;++i)if(o->slots[i].id&&o->slots[i].body==b){if(id||o->slots[i].owner_lifetime!=incarnation)return false;id=o->slots[i].id;}
 SceneObject*actual=NULL;if(!id||!marvel_scene_identity_resolve(o,id,&actual)||actual!=b)return false;*out=id;return true;
}
#endif
