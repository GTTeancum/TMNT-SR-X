#include "marvel_stage01_native_enemy_carrier.h"
#include <string.h>
static const char *source_type(MarvelCookedStageType t,const char **reader)
{
    switch(t) {
    case MARVEL_COOKED_STAGE_ENEMY:*reader="ParisSerializer.EnemyReadWriter";return "Enemy";
    case MARVEL_COOKED_STAGE_ENEMY_RUSHER:*reader="ParisSerializer.EnemyRusherReadWriter";return "EnemyRusher";
    case MARVEL_COOKED_STAGE_TROOPER_SHIELD:*reader="ParisSerializer.TrooperShieldReadWriter";return "TrooperShield";
    case MARVEL_COOKED_STAGE_BEETLE:*reader="ParisSerializer.BeetleReadWriter";return "Beetle";
    default:return NULL;
    }
}
bool marvel_stage01_enemy_carrier_source(const MarvelStage01TypedCatalog *c,size_t i,MarvelStage01EnemyCarrier *out)
{
    if(!c||!out||c->staged||!c->accepted_scene.data||!c->objects||!c->fields||i>=c->object_count)return false;
    const MarvelStage01TypedActor *a=c->objects+i;const char *reader=NULL;
    if(a->is_texture||!source_type(a->type,&reader)||!marvel_cooked_string_equals(a->common.reader_name,reader)||
       a->first_field>c->field_count||a->field_count>c->field_count-a->first_field||!a->field_count)return false;
    MarvelStage01EnemyCarrier s={.catalog=c,.ordinal=i,.guid=a->common.id,.type=a->type,
        .fields=c->fields+a->first_field,.field_count=a->field_count};
    const MarvelCookedRoleField *anim=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject","AnimationSet");
    const MarvelCookedRoleField *spawner=marvel_stage01_typed_scalar(c,a,"Enemy","SpawnerHandle");
    if(!anim||anim->kind!=MARVEL_ROLE_STRING||!anim->value.text[0].size||!spawner||
       spawner->kind!=MARVEL_ROLE_GUID||spawner->width!=1||!marvel_stage01_project_catalog_wire_charclass(c,i,&s.wire))return false;
    s.animator=anim->value.text[0];s.spawner=spawner->value.guid[0];
    *out=s;return true;
}
static bool qualify(void *ctx,uint64_t tx,const MarvelStage01TypedActor *a,const MarvelStage01PlacedRoleEmission *r)
{
    const MarvelStage01PlacedWriter *w=ctx;MarvelStage01EnemyCarrier s;const char *reader=NULL;
    if(!w||!a||!r||w->conversion!=tx||!marvel_stage01_enemy_carrier_source(w->catalog,(size_t)(a-w->catalog->objects),&s))return false;
    const BodyBox b=s.wire.serialized.collisionBox;
    return r->packed_kind==LVL_OBJ_OTHER&&r->packed_data==-1&&r->native_kind==OBJ_ENEMY&&
        !strcmp(r->carrier_type,source_type(s.type,&reader))&&!r->flags&&
        r->box.x==b.x&&r->box.y==b.y&&r->box.w==b.w&&r->box.h==b.h;
}
bool marvel_stage01_emit_native_enemy_carrier(MarvelStage01PlacedWriter *w,size_t i)
{
    MarvelStage01EnemyCarrier s;const char *reader=NULL;
    if(!w||!marvel_stage01_enemy_carrier_source(w->catalog,i,&s))return false;
    const BodyBox b=s.wire.serialized.collisionBox;
    const MarvelStage01PlacedRoleEmission r={.carrier_type=source_type(s.type,&reader),.packed_kind=LVL_OBJ_OTHER,
        .packed_data=-1,.native_kind=OBJ_ENEMY,.box={b.x,b.y,b.w,b.h}};
    return marvel_stage01_emit_placed_row(w,i,&r,qualify,w);
}
