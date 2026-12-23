#include "marvel_stage01_native_charclass.h"
#include <math.h>
#include <string.h>

static const MarvelCookedRoleField *field(const MarvelStage01BodyInput *d,
    const char *owner,const char *name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField *found=NULL;
    if (!d || !d->decoded || !d->fields || !d->field_count) return NULL;
    for (size_t i=0;i<d->field_count;++i) {
        const MarvelCookedRoleField *f=d->fields+i;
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
static bool flag(const MarvelStage01BodyInput *d,const char *name,bool *out)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_BOOL,1);
    if (!f || f->wire_type.size) return false;
    *out=f->value.flag; return true;
}
static bool i32(const MarvelStage01BodyInput *d,const char *name,int *out)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_I32,1);
    if (!f || f->wire_type.size) return false;
    *out=f->value.intv[0]; return true;
}
static bool f32(const MarvelStage01BodyInput *d,const char *name,float *out,size_t width)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_F32,width);
    if (!f || f->wire_type.size || width>3) return false;
    for (size_t i=0;i<width;++i) {
        if (!isfinite(f->value.floatv[i])) return false;
        out[i]=f->value.floatv[i];
    }
    return true;
}
static bool key_field(const MarvelStage01BodyInput *d,const char *name,
                      const char *tag,char *out,size_t cap)
{
    const MarvelCookedRoleField *f=field(d,"Character",name,MARVEL_ROLE_STRING,1);
    if (!f || (tag ? !marvel_cooked_string_equals(f->wire_type,tag) : f->wire_type.size))
        return false;
    return exact_key(out,cap,f->value.text[0]);
}
static bool impulse(const MarvelStage01BodyInput *d,const char *name,Impulse *out)
{
    float v[2];
    if (!f32(d,name,v,2)) return false;
    *out=(Impulse){v[0],v[1]}; return true;
}
static bool range(const MarvelStage01BodyInput *d,const char *name,Range *out)
{
    float v[2];
    if (!f32(d,name,v,2)) return false;
    *out=(Range){v[0],v[1]}; return true;
}
bool marvel_stage01_native_charclass_project(const MarvelStage01BodyInput *d,
    const MarvelStage01NativeCharClassInputs *in,CharClass *out)
{
    if (!d || !d->decoded || !in || !in->globals || !out ||
        !in->game_settings_owner || !in->extras.original_class_owner ||
        !isfinite(in->globals->gravity_acceleration) ||
        !isfinite(in->globals->gravity_max_speed) ||
        !isfinite(in->globals->jump_gravity_acceleration) ||
        !isfinite(d->walk_speed) || !isfinite(d->walk_acceleration) ||
        !isfinite(d->run_speed) || !isfinite(d->run_acceleration) ||
        d->collision_box[2]<=0 || d->collision_box[3]<=0)
        return false;
    const MarvelStage01NativeCharClassExtras *x=&in->extras;
    /* Source Player constructor sets Character.CanGrab=true; neither
     * scoped subtype overrides this nor serializes another value. */
    if (!x->can_grab || !isfinite(x->hit_spark_wall_offset_z) || !isfinite(x->height))
        return false;
    for (unsigned i=0;i<2;++i)
        if (!isfinite(x->grab_reach[i]) || !isfinite(x->grab_zone[i]))
            return false;

    CharClass c={0};
    c.gravityAcceleration=in->globals->gravity_acceleration;
    c.gravityMaxSpeed=in->globals->gravity_max_speed;
    c.jumpGravityAcceleration=in->globals->jump_gravity_acceleration;
    c.ownGravity=x->own_gravity;
    c.walkSpeed=d->walk_speed; c.walkAcceleration=d->walk_acceleration;
    c.runSpeed=d->run_speed; c.runAcceleration=d->run_acceleration;
    c.collisionBox=(BodyBox){d->collision_box[0],d->collision_box[1],
                              d->collision_box[2],d->collision_box[3]};
    c.cameraMarginX=d->camera_offset_horizontal;
    c.cameraMarginY=d->camera_offset_vertical;
    c.canGrab=x->can_grab; c.juggleHitLimit=x->juggle_hit_limit;
    c.hitSparkWallOffsetZ=x->hit_spark_wall_offset_z;
    c.height=x->height;
    c.ignoreAutoScrollWithoutVehicle=x->ignore_auto_scroll_without_vehicle;
    c.vehicleStartingType=x->vehicle_starting_type;
    memcpy(c.grabReach,x->grab_reach,sizeof c.grabReach);
    memcpy(c.grabZone,x->grab_zone,sizeof c.grabZone);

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
        !SOUND(BounceSound,bounceSound) || !SOUND(DeathSound,deathSound) || !SOUND(BlockSound,blockSound) ||
        !exact_key(c.vehicleRunStartAnim,sizeof c.vehicleRunStartAnim,x->vehicle_run_start) ||
        !exact_key(c.vehicleRunAnim,sizeof c.vehicleRunAnim,x->vehicle_run) ||
        !exact_key(c.vehicleRunToIdleAnim,sizeof c.vehicleRunToIdleAnim,x->vehicle_run_to_idle))
        return false;
#undef BOOL
#undef INT
#undef FLOAT
#undef KEY
#undef SOUND
#undef ANIM
    c.hasPreDeathFX=c.preDeathFXPath[0]!=0;
    c.hasDeathFX=c.deathFXPath[0]!=0;
    *out=c; return true;
}
bool marvel_stage01_native_charclass_from_live_source(const MarvelStage01BodyLease *lease,
    const MarvelStage01NativeCharClassInputs *in,const MarvelStage01NativeCharClassProof *proof,
    CharClass *out)
{
    CharClass c;
    if (!lease || !lease->input || !in || !proof || !proof->owns_effective_class_inputs ||
        !out || in->game_settings_owner!=lease->globals.game_settings_owner ||
        !marvel_stage01_body_input_lease_matches(lease,lease->input,
            lease->input->source.template_id,lease->template_lease,
            lease->input->source.actor_template_key) ||
        !proof->owns_effective_class_inputs(proof->ctx,lease,in) ||
        !marvel_stage01_native_charclass_project(lease->input,in,&c) ||
        !proof->owns_effective_class_inputs(proof->ctx,lease,in) ||
        !marvel_stage01_body_input_lease_matches(lease,lease->input,
            lease->input->source.template_id,lease->template_lease,
            lease->input->source.actor_template_key))
        return false;
    *out=c; return true;
}
