#include "marvel_stage01_native_enemy_spawner.h"
#include <math.h>
#include <string.h>
static const MarvelCookedRoleField *field(const MarvelStage01TypedCatalog *c,const MarvelStage01TypedActor *a,
    const char *o,const char *n,MarvelCookedRoleValueKind k,size_t width)
{
    const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(c,a,o,n);
    return f&&f->kind==k&&f->width==width?f:NULL;
}
bool marvel_stage01_enemy_spawner_source(const MarvelStage01TypedCatalog *c,size_t i,MarvelStage01EnemySpawnerSource *out)
{
    if(!c||!out||c->staged||!c->objects||!c->fields||!c->accepted_scene.data||i>=c->object_count)return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_ANIMATED_SPAWNER||a->field_count!=20||
       !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.AnimatedEnemySpawnerReadWriter"))return false;
    MarvelStage01EnemySpawnerSource s={.ordinal=i,.guid=a->common.id};
#define F(VAR,OWNER,NAME,K,N) const MarvelCookedRoleField *VAR=field(c,a,OWNER,NAME,K,N); if(!VAR)return false
#define B(VAR,NAME,K,N) F(VAR,"AnimatedGameObject",NAME,K,N)
#define A(VAR,NAME,K,N) F(VAR,"AnimatedEnemySpawner",NAME,K,N)
    B(color,"AnimationColor",MARVEL_ROLE_RGBA,4);
    B(set,"AnimationSet",MARVEL_ROLE_STRING,1);
    B(orientation,"AnimatorOrientation",MARVEL_ROLE_I32,1);
    B(audibility,"AudibilityZone",MARVEL_ROLE_I32,4);
    B(messages,"EnableAnimationMessagesOnStart",MARVEL_ROLE_BOOL,1);
    B(face,"FaceRightOnStart",MARVEL_ROLE_BOOL,1);
    B(reenable,"ReenableAnimationMessagesOnPlayAnimation",MARVEL_ROLE_BOOL,1);
    A(deactivate,"DeactivateOnAnimationFinished",MARVEL_ROLE_BOOL,1);
    A(freeze,"FreezeDuration",MARVEL_ROLE_F32,1);
    A(idle,"IdleAnim",MARVEL_ROLE_STRING,1);
    A(frame,"IdleStartingFrame",MARVEL_ROLE_I32,1);
    A(manage,"ManageEnemyAnimations",MARVEL_ROLE_BOOL,1);
    A(offset,"Offset",MARVEL_ROLE_F32,3);
    A(pause,"PauseAnimatorBeforeSpawning",MARVEL_ROLE_BOOL,1);
    A(post,"PostSpawnAnim",MARVEL_ROLE_STRING,1);
    A(overlay,"PostSpawnOverlayAnim",MARVEL_ROLE_STRING,1);
    A(shaked,"ShakeDuration",MARVEL_ROLE_F32,1);
    A(shake,"ShakeIntensity",MARVEL_ROLE_F32,2);
    A(spawn,"SpawnAnim",MARVEL_ROLE_STRING,1);
    A(duration,"SpawnDuration",MARVEL_ROLE_F32,1);
#undef F
#undef B
#undef A
    if(!set->value.text[0].size||orientation->value.intv[0]!=0||frame->value.intv[0]<0||
       !isfinite(freeze->value.floatv[0])||!isfinite(shaked->value.floatv[0])||
       !isfinite(duration->value.floatv[0]))return false;
    for(int k=0;k<3;++k)if(!isfinite(offset->value.floatv[k]))return false;
    for(int k=0;k<2;++k)if(!isfinite(shake->value.floatv[k]))return false;
    memcpy(s.color,color->value.rgba,4);memcpy(s.audibility_zone,audibility->value.intv,sizeof s.audibility_zone);
    s.animator=set->value.text[0];s.idle=idle->value.text[0];s.spawn=spawn->value.text[0];
    s.post_spawn=post->value.text[0];s.overlay=overlay->value.text[0];s.orientation=orientation->value.intv[0];
    s.idle_start=frame->value.intv[0];s.enable_messages=messages->value.flag;s.face_right=face->value.flag;
    s.reenable_messages=reenable->value.flag;s.deactivate=deactivate->value.flag;
    s.freeze=freeze->value.floatv[0];s.manage_enemy=manage->value.flag;
    s.pause_before_spawn=pause->value.flag;s.shake_duration=shaked->value.floatv[0];
    s.spawn_duration=duration->value.floatv[0];memcpy(s.offset,offset->value.floatv,sizeof s.offset);
    memcpy(s.shake,shake->value.floatv,sizeof s.shake);
    *out=s;return true;
}
static bool qualifies(void *owner,uint64_t tx,const MarvelStage01TypedActor *a,const MarvelStage01PlacedRoleEmission *r)
{
    const MarvelStage01PlacedWriter *w=owner;MarvelStage01EnemySpawnerSource s;
    return w&&w->conversion==tx&&a&&r&&
       marvel_stage01_enemy_spawner_source(w->catalog,(size_t)(a-w->catalog->objects),&s)&&
       r->packed_kind==LVL_OBJ_OTHER&&r->packed_data==-1&&r->native_kind==OBJ_MARVEL_ENEMY_SPAWNER&&
       !strcmp(r->carrier_type,"AnimatedEnemySpawner")&&!r->flags&&!r->box.x&&!r->box.y&&!r->box.w&&!r->box.h;
}
bool marvel_stage01_emit_native_enemy_spawner(MarvelStage01PlacedWriter *w,size_t i)
{
    MarvelStage01EnemySpawnerSource source;
    if(!w||!marvel_stage01_enemy_spawner_source(w->catalog,i,&source))return false;
    const MarvelStage01PlacedRoleEmission role={.carrier_type="AnimatedEnemySpawner",.packed_kind=LVL_OBJ_OTHER,
        .packed_data=-1,.native_kind=OBJ_MARVEL_ENEMY_SPAWNER};
    return marvel_stage01_emit_placed_row(w,i,&role,qualifies,w);
}
bool marvel_stage01_enemy_spawner_source_owner(const MarvelStage01TypedCatalog *c,size_t enemy,
                                               const MarvelStage01EnemySpawnerSource *sp)
{
    MarvelStage01EnemySpawnerSource witness;
    if(!c||!sp||enemy>=c->object_count||!marvel_stage01_enemy_spawner_source(c,sp->ordinal,&witness)||
       memcmp(witness.guid.identity,sp->guid.identity,sizeof sp->guid.identity))return false;
    const MarvelStage01TypedActor *a=c->objects+enemy;
    if(a->is_texture||(a->type!=MARVEL_COOKED_STAGE_ENEMY&&a->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER&&
       a->type!=MARVEL_COOKED_STAGE_TROOPER_SHIELD&&a->type!=MARVEL_COOKED_STAGE_BEETLE))return false;
    const MarvelCookedRoleField *h=field(c,a,"Enemy","SpawnerHandle",MARVEL_ROLE_GUID,1);
    return h&&!memcmp(h->value.guid[0].identity,witness.guid.identity,sizeof witness.guid.identity);
}
