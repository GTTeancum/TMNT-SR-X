#include "marvel_stage01_native_common_character.h"
#include <math.h>
#include <string.h>

static const MarvelCookedRoleField *field(const MarvelStage01CommonCharacterFields *d,
    const char *owner,const char *name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField *found=NULL;
    if (!d || !d->ctx || !d->read || !d->count) return NULL;
    for (size_t i=0;i<d->count;++i) {
        const MarvelCookedRoleField *f=d->read(d->ctx,i);
        if(!f)return NULL;
        if (!f->depth && f->owner && f->name &&
            !strcmp(f->owner,owner) && !strcmp(f->name,name)) {
            if (found || f->kind!=kind || f->width!=width) return NULL;
            found=f;
        }
    }
    return found;
}
static bool exact_key(char *out,size_t cap,MarvelCookedBytes key)
{
    if (!out || !cap || key.size>=cap || (key.size &&
        (!key.data || memchr(key.data,0,key.size))))
        return false;
    if (key.size) memcpy(out,key.data,key.size);
    out[key.size]=0; return true;
}
static bool flag(const MarvelStage01CommonCharacterFields *d,const char *name,bool *out)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_BOOL,1);
    if (!f || f->wire_type.size) return false;
    *out=f->value.flag; return true;
}
static bool i32(const MarvelStage01CommonCharacterFields *d,const char *name,int *out)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_I32,1);
    if (!f || f->wire_type.size) return false;
    *out=f->value.intv[0]; return true;
}
static bool f32(const MarvelStage01CommonCharacterFields *d,const char *name,float *out,size_t width)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_F32,width);
    if (!f || f->wire_type.size || width>3) return false;
    for (size_t i=0;i<width;++i) {
        if (!isfinite(f->value.floatv[i])) return false;
        out[i]=f->value.floatv[i];
    }
    return true;
}
static bool key_field(const MarvelStage01CommonCharacterFields *d,const char *name,
                      const char *tag,char *out,size_t cap)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_STRING,1);
    if (!f || (tag ? !marvel_cooked_string_equals(f->wire_type,tag) : f->wire_type.size))
        return false;
    return exact_key(out,cap,f->value.text[0]);
}
static bool impulse(const MarvelStage01CommonCharacterFields *d,const char *name,Impulse *out)
{
    float v[2];
    if (!f32(d,name,v,2)) return false;
    *out=(Impulse){v[0],v[1]}; return true;
}
static bool range(const MarvelStage01CommonCharacterFields *d,const char *name,Range *out)
{
    float v[2];
    if (!f32(d,name,v,2)) return false;
    *out=(Range){v[0],v[1]}; return true;
}
bool marvel_stage01_project_wire_charclass(const MarvelStage01CommonCharacterFields *d,
    MarvelStage01WireCharClass *out)
{
    if(!d||!out||!d->ctx||!d->read||!d->count)return false;
    CharClass c={0};
    const MarvelCookedRoleField *box=field(d,"Actor2d","CollisionBox",MARVEL_ROLE_I32,4);
    const MarvelCookedRoleField *mx=field(d,"Actor2d","CollisionCameraBoundsOffsetHorizontal",MARVEL_ROLE_I32,1);
    const MarvelCookedRoleField *my=field(d,"Actor2d","CollisionCameraBoundsOffsetVertical",MARVEL_ROLE_I32,1);
    if(!box||!mx||!my||box->wire_type.size||mx->wire_type.size||my->wire_type.size||
       box->value.intv[2]<=0||box->value.intv[3]<=0||
       !f32(d,"WalkSpeed",&c.walkSpeed,1)||!f32(d,"RunSpeed",&c.runSpeed,1)||
       !f32(d,"WalkAcceleration",&c.walkAcceleration,1)||!f32(d,"RunAcceleration",&c.runAcceleration,1))
        return false;
    c.collisionBox=(BodyBox){box->value.intv[0],box->value.intv[1],box->value.intv[2],box->value.intv[3]};
    c.cameraMarginX=mx->value.intv[0];c.cameraMarginY=my->value.intv[0];
#define BOOL(name,member) flag(d,#name,&c.member)
#define INT(name,member) i32(d,#name,&c.member)
#define FLOAT(name,member) f32(d,#name,&c.member,1)
#define KEY(name,tag,member) key_field(d,#name,tag,c.member,sizeof c.member)
#define SOUND(name,member) KEY(name,"ParisSerializer.SoundIDReadWriter",member)
#define ANIM(name,member) KEY(name,"ParisSerializer.AnimationIDReadWriter",member)
    if (!ANIM(IdleAnim,idleAnim) || !ANIM(RunAnim,runAnim) || !ANIM(TurnAnim,turnAnim) ||
        !BOOL(FlashOnHurt,flashOnHurt) || !BOOL(ShakeOnHurt,shakeOnHurt) ||
        !BOOL(CanKnockdown,canKnockdown) || !BOOL(KnockdownGrantInvulnerability,knockdownGrantInvulnerability) ||
        !BOOL(CanBeGrabbed,canBeGrabbed) || !BOOL(ApplyPushbackOnKO,applyPushbackOnKO) ||
        !BOOL(CanCollideWithCamera,canCollideWithCamera) || !BOOL(HasPermanentArmor,hasPermanentArmor) ||
        !INT(MaxHP,maxHP) || !INT(KnockdownThreshold,knockdownThreshold) ||
        !FLOAT(KnockdownImpulseScale,knockdownImpulseScale) ||
        !FLOAT(KnockdownPostRecoveryIgnoreDuration,knockdownPostRecoveryIgnoreDuration) ||
        !FLOAT(PushbackSpeedFactor,pushbackSpeedFactor) || !FLOAT(HurtDurationFactor,hurtDurationFactor) ||
        !FLOAT(PreDeathDuration,preDeathDuration) ||
        !impulse(d,"GroundHorizontalBounce",&c.groundHorizontalBounce) ||
        !impulse(d,"GroundVerticalBounce",&c.groundVerticalBounce) ||
        !impulse(d,"ThrownBounceHorizontalBounce",&c.thrownBounceHorizontalBounce) ||
        !impulse(d,"ThrownBounceVerticalBounce",&c.thrownBounceVerticalBounce) ||
        !range(d,"VulnerabilityBoxDepth",&c.vulnerabilityBoxDepth) ||
        !f32(d,"GrabVictimOffset",c.grabVictimOffset,2) ||
        !KEY(PreDeathFXPath,NULL,preDeathFXPath) || !KEY(DeathFXPath,NULL,deathFXPath) ||
        !BOOL(PreDeathFXInheritFlip,preDeathFXInheritFlip) || !BOOL(DeathFXInheritFlip,deathFXInheritFlip) ||
        !SOUND(HurtSound,hurtSound) || !SOUND(KnockdownSound,knockdownSound) ||
        !SOUND(BounceSound,bounceSound) || !SOUND(DeathSound,deathSound) || !SOUND(BlockSound,blockSound))
        return false;
#undef BOOL
#undef INT
#undef FLOAT
#undef KEY
#undef SOUND
#undef ANIM
    c.hasPreDeathFX=c.preDeathFXPath[0]!=0;
    c.hasDeathFX=c.deathFXPath[0]!=0;
    *out=(MarvelStage01WireCharClass){.serialized=c,.source=*d,.accepted=true};return true;
}
static const MarvelCookedRoleField *enemy_field(const void *ctx,size_t i)
{
    const MarvelStage01EnemyInput *e=ctx;
    return i<e->field_count?&e->fields[i].original:NULL;
}
bool marvel_stage01_project_enemy_wire_charclass(const MarvelStage01EnemyInput *e,MarvelStage01WireCharClass *out)
{
    if(!e||!e->fields||!e->field_count||!e->source.source_generation||!e->source.scene_owner||
       (e->type!=MARVEL_COOKED_STAGE_ENEMY&&e->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER&&
        e->type!=MARVEL_COOKED_STAGE_TROOPER_SHIELD&&e->type!=MARVEL_COOKED_STAGE_BEETLE))return false;
    const MarvelStage01CommonCharacterFields fields={e,enemy_field,e->field_count};
    return marvel_stage01_project_wire_charclass(&fields,out);
}
static const MarvelCookedRoleField *catalog_field(const void *ctx,size_t i)
{
    return ((const MarvelCookedRoleField *)ctx)+i;
}
bool marvel_stage01_project_catalog_wire_charclass(const MarvelStage01TypedCatalog *c,size_t i,
    MarvelStage01WireCharClass *out)
{
    if(!c||c->staged||!c->objects||!c->fields||!c->accepted_scene.data||i>=c->object_count)return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    if(a->is_texture||a->first_field>c->field_count||a->field_count>c->field_count-a->first_field||
       (a->type!=MARVEL_COOKED_STAGE_ENEMY&&a->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER&&
        a->type!=MARVEL_COOKED_STAGE_TROOPER_SHIELD&&a->type!=MARVEL_COOKED_STAGE_BEETLE&&
        a->type!=MARVEL_COOKED_STAGE_BREAKABLE&&a->type!=MARVEL_COOKED_STAGE_CUBE_BREAKABLE))return false;
    const MarvelStage01CommonCharacterFields fields={c->fields+a->first_field,catalog_field,a->field_count};
    return marvel_stage01_project_wire_charclass(&fields,out);
}
bool marvel_stage01_complete_common_charclass(const MarvelStage01WireCharClass *wire,
    const MarvelStage01NativeCharClassInputs *in,CharClass *out)
{
    if(!wire||!wire->accepted||!in||!in->globals||!out||!in->game_settings_owner||
       !in->extras.original_class_owner||!isfinite(in->globals->gravity_acceleration)||
       !isfinite(in->globals->gravity_max_speed)||!isfinite(in->globals->jump_gravity_acceleration))return false;
    const MarvelStage01NativeCharClassExtras *x=&in->extras;
    if(!isfinite(x->hit_spark_wall_offset_z)||!isfinite(x->height))return false;
    for(unsigned i=0;i<2;++i)if(!isfinite(x->grab_reach[i])||!isfinite(x->grab_zone[i]))return false;
    MarvelStage01WireCharClass live;
    if(!marvel_stage01_project_wire_charclass(&wire->source,&live)||
       memcmp(&live.serialized,&wire->serialized,sizeof wire->serialized))return false;
    CharClass c=wire->serialized;
    c.gravityAcceleration=in->globals->gravity_acceleration;c.gravityMaxSpeed=in->globals->gravity_max_speed;
    c.jumpGravityAcceleration=in->globals->jump_gravity_acceleration;c.ownGravity=x->own_gravity;
    c.canGrab=x->can_grab;c.juggleHitLimit=x->juggle_hit_limit;c.hitSparkWallOffsetZ=x->hit_spark_wall_offset_z;
    c.height=x->height;c.ignoreAutoScrollWithoutVehicle=x->ignore_auto_scroll_without_vehicle;
    c.vehicleStartingType=x->vehicle_starting_type;
    memcpy(c.grabReach,x->grab_reach,sizeof c.grabReach);memcpy(c.grabZone,x->grab_zone,sizeof c.grabZone);
    if(!exact_key(c.vehicleRunStartAnim,sizeof c.vehicleRunStartAnim,x->vehicle_run_start)||
       !exact_key(c.vehicleRunAnim,sizeof c.vehicleRunAnim,x->vehicle_run)||
       !exact_key(c.vehicleRunToIdleAnim,sizeof c.vehicleRunToIdleAnim,x->vehicle_run_to_idle))return false;
    *out=c;return true;
}
