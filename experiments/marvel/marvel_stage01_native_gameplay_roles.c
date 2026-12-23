#include "marvel_stage01_native_gameplay_roles.h"
#include <math.h>
#include <string.h>
static const MarvelCookedRoleField *field(const MarvelStage01TypedCatalog *c,const MarvelStage01TypedActor *a,
    const char *o,const char *n,MarvelCookedRoleValueKind k,size_t width)
{
    const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(c,a,o,n);
    return f&&f->kind==k&&f->width==width?f:NULL;
}
static Rect rectangle(const MarvelCookedRoleField *f)
{ return (Rect){f->value.intv[0],f->value.intv[1],f->value.intv[2],f->value.intv[3]}; }
static bool text_field(const MarvelStage01TypedCatalog *c,const MarvelStage01TypedActor *a,
                       const char *owner,const char *name,MarvelCookedBytes *out)
{
    const MarvelCookedRoleField *f=field(c,a,owner,name,MARVEL_ROLE_STRING,1);
    if(!f)return false;
    *out=f->value.text[0];return true;
}
bool marvel_stage01_gameplay_role_source(const MarvelStage01TypedCatalog *c,size_t i,MarvelStage01GameplayRoleSource *out)
{
    if(!c||!out||c->staged||!c->objects||!c->fields||!c->accepted_scene.data||i>=c->object_count)return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    if(a->is_texture||a->first_field>c->field_count||a->field_count>c->field_count-a->first_field)return false;
    MarvelStage01GameplayRoleSource s={.ordinal=i,.guid=a->common.id,.type=a->type,
        .fields=c->fields+a->first_field,.field_count=a->field_count};
    if(a->type==MARVEL_COOKED_STAGE_PARTICLE_FX) {
        if(a->field_count!=6||!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.ParticleFXReadWriter"))return false;
        const MarvelCookedRoleField *d=field(c,a,"ParticleFX","Definitions",MARVEL_ROLE_LIST_COUNT,0);
        const MarvelCookedRoleField *a_scroll=field(c,a,"ParticleFX","StartWithAutoScroll",MARVEL_ROLE_BOOL,1);
        const MarvelCookedRoleField *time=field(c,a,"ParticleFX","TimeLimit",MARVEL_ROLE_F32,1);
        if(!d||d->value.count!=1||!a_scroll||!time||!isfinite(time->value.floatv[0]))return false;
        const MarvelCookedRoleField *p=s.fields+1;
        if(p[0].depth!=1||p[1].depth!=1||p[2].depth!=1||p[0].index[0]||p[1].index[0]||p[2].index[0]||
           strcmp(p[0].owner,"ParticleFXSystemDefinition")||strcmp(p[1].owner,p[0].owner)||strcmp(p[2].owner,p[0].owner)||
           strcmp(p[0].name,"Delay")||strcmp(p[1].name,"Path")||strcmp(p[2].name,"TimeLimit")||
           p[0].kind!=MARVEL_ROLE_F32||p[1].kind!=MARVEL_ROLE_STRING||p[2].kind!=MARVEL_ROLE_F32||
           !p[1].value.text[0].size||!isfinite(p[0].value.floatv[0])||!isfinite(p[2].value.floatv[0]))return false;
        s.source_particle=p[1].value.text[0];s.particle_delay=p[0].value.floatv[0];s.particle_limit=p[2].value.floatv[0];
        s.particle_autoscroll=a_scroll->value.flag;s.limit=time->value.floatv[0];
    } else if(a->type==MARVEL_COOKED_STAGE_BREAKABLE||a->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE) {
        bool cube=a->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE;
        if(a->field_count!=(cube?157u:156u)||!marvel_cooked_string_equals(a->common.reader_name,
           cube?"ParisSerializer.CosmicCubeBreakableReadWriter":"ParisSerializer.BreakableReadWriter")||
           !marvel_stage01_project_catalog_wire_charclass(c,i,&s.character)||
           !text_field(c,a,"AnimatedGameObject","AnimationSet",&s.animator)||!s.animator.size||
           !text_field(c,a,"Character","IdleAnim",&s.idle)||!text_field(c,a,"Character","BlobAnimation",&s.blob))return false;
        s.body_box=(Rect){s.character.serialized.collisionBox.x,s.character.serialized.collisionBox.y,
           s.character.serialized.collisionBox.w,s.character.serialized.collisionBox.h};
    } else {
        const char *tag=NULL;size_t expected=0;
        if(a->type==MARVEL_COOKED_STAGE_HEALTH_PICKUP){tag="ParisSerializer.HealthPickupReadWriter";expected=32;}
        else if(a->type==MARVEL_COOKED_STAGE_ENERGY_PICKUP){tag="ParisSerializer.EnergyPickupReadWriter";expected=31;}
        else if(a->type==MARVEL_COOKED_STAGE_CUBE_PICKUP){tag="ParisSerializer.CosmicCubePickupReadWriter";expected=30;}
        if(!tag||a->field_count!=expected||!marvel_cooked_string_equals(a->common.reader_name,tag))return false;
        const MarvelCookedRoleField *body=field(c,a,"Actor2d","CollisionBox",MARVEL_ROLE_I32,4);
        const MarvelCookedRoleField *zone=field(c,a,"Pickup","PickupZone",MARVEL_ROLE_I32,4);
        if(!body||!zone||body->value.intv[2]<=0||body->value.intv[3]<=0||zone->value.intv[2]<=0||zone->value.intv[3]<=0||
           !text_field(c,a,"AnimatedGameObject","AnimationSet",&s.animator)||!s.animator.size||
           !text_field(c,a,"Pickup","IdleAnim",&s.idle)||!text_field(c,a,"Pickup","CollectAnim",&s.collect)||
           !text_field(c,a,"Pickup","BlobAnimation",&s.blob)||!text_field(c,a,"Pickup","PickupSound",&s.sound))return false;
        s.body_box=rectangle(body);s.zone=rectangle(zone);
    }
    *out=s;return true;
}
static const char *type(MarvelCookedStageType t,ObjectKind *kind)
{
    switch(t){
    case MARVEL_COOKED_STAGE_BREAKABLE:*kind=OBJ_BREAKABLE;return "Breakable";
    case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:*kind=OBJ_BREAKABLE;return "CosmicCubeBreakable";
    case MARVEL_COOKED_STAGE_HEALTH_PICKUP:*kind=OBJ_PICKUP;return "HealthPickup";
    case MARVEL_COOKED_STAGE_ENERGY_PICKUP:*kind=OBJ_PICKUP;return "EnergyPickup";
    case MARVEL_COOKED_STAGE_CUBE_PICKUP:*kind=OBJ_PICKUP;return "CosmicCubePickup";
    case MARVEL_COOKED_STAGE_PARTICLE_FX:*kind=OBJ_PARTICLEFX;return "ParticleFX";
    default:return NULL;
    }
}
static bool qualify(void *ctx,uint64_t tx,const MarvelStage01TypedActor *a,const MarvelStage01PlacedRoleEmission *r)
{
    const MarvelStage01PlacedWriter *w=ctx;MarvelStage01GameplayRoleSource s;
    ObjectKind kind;
    if(!w||!a||!r||w->conversion!=tx||!marvel_stage01_gameplay_role_source(w->catalog,(size_t)(a-w->catalog->objects),&s))return false;
    const char *t=type(s.type,&kind);
    return t&&r->native_kind==kind&&r->packed_kind==LVL_OBJ_OTHER&&r->packed_data==-1&&
        !strcmp(r->carrier_type,t)&&!r->flags&&r->box.x==s.body_box.x&&r->box.y==s.body_box.y&&
        r->box.w==s.body_box.w&&r->box.h==s.body_box.h;
}
bool marvel_stage01_emit_native_gameplay_role(MarvelStage01PlacedWriter *w,size_t i)
{
    MarvelStage01GameplayRoleSource s;ObjectKind kind;
    if(!w||!marvel_stage01_gameplay_role_source(w->catalog,i,&s))return false;
    const char *t=type(s.type,&kind);if(!t)return false;
    const MarvelStage01PlacedRoleEmission r={.carrier_type=t,.packed_kind=LVL_OBJ_OTHER,
        .packed_data=-1,.native_kind=kind,.box=s.body_box};
    return marvel_stage01_emit_placed_row(w,i,&r,qualify,w);
}
