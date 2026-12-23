#include "marvel_stage01_product_cast_owner.h"
#include <math.h>
#include <string.h>

typedef struct Subject {
    SceneObject *object;
    MarvelStage01Id actor;
    const MarvelStage01TypedActor *source;
    const MarvelStage01BasicReceipt *basic_receipt;
    BasicAnim *basic;
    MarvelStage01NativeCommonActor *common;
    MarvelStage01DetachedBody *body;
} Subject;
static bool fail(MarvelStage01ProductCastOwner *o){if(o)o->failed=true;return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool text(MarvelCookedBytes src,char *out,size_t n)
{
    if(src.size>=n||(src.size&&(!src.data||memchr(src.data,0,src.size))))return false;
    if(src.size)memcpy(out,src.data,src.size);
    out[src.size]=0;return true;
}
static bool live(const MarvelStage01ProductCastOwner *o)
{return o&&o->bound&&!o->failed&&o->room&&!o->room->failed&&o->room->scene&&o->room->plan&&
    o->animator_count<=o->animator_capacity&&o->room->identities.scene==o->room->scene;}
static bool active_scene(void *ctx,MarvelStage01Id *out)
{
    MarvelStage01ProductCastOwner *o=ctx;
    return live(o)&&out&&o->room->ops->read_active_scene(o->room->ops->ctx,out);
}
static bool actual_room(MarvelStage01ProductCastOwner *o)
{MarvelStage01Id id=0;return active_scene(o,&id)&&id==o->room->scene_id;}
static bool subject(MarvelStage01ProductCastOwner *o,MarvelStage01Id actor,SceneObject *expected,Subject *out)
{
    SceneObject *obj=NULL;
    if(!actual_room(o)||!out||!actor||!marvel_scene_identity_resolve(&o->room->identities,actor,&obj)||
        (expected&&expected!=obj))return false;
    Subject a={.object=obj,.actor=actor};
    if(obj->kind==OBJ_PLAYER) {
        if(!marvel_stage01_native_materialized_body(o->body_owner,(Player*)obj,&a.body)||
            a.body->phase!=MARVEL_NATIVE_BODY_READY||a.body->player.c.scene!=o->room->scene||
            !a.body->plan||!a.body->plan->lease||!a.body->plan->lease->input)return false;
    } else {
        const MarvelStage01RoomPlan *plan=o->room->plan;
        if(o->room->storage.receipt_capacity<plan->join_count)return false;
        size_t found=SIZE_MAX;
        for(size_t i=0;i<plan->join_count;++i)if(o->room->storage.receipts[i].actor_id==actor) {
            if(found!=SIZE_MAX)return false;
            found=i;
        }
        if(found==SIZE_MAX)return false;
        const MarvelStage01ActorJoin *j=plan->joins+found;
        const MarvelStage01ActorReceipt *r=o->room->storage.receipts+found;
        if(j->source_ordinal>=plan->catalog->object_count||j->emitted_index!=found||
            !marvel_stage01_room_verify_actor_join(o->room,o->room->scene,found,r->admitted_row,obj))return false;
        a.source=plan->catalog->objects+j->source_ordinal;
        if(obj->kind==OBJ_BASICANIM) {
            if(!o->basics||o->basics->catalog!=plan->catalog||r->admitted_row->data<0||
                (size_t)r->admitted_row->data>=o->basics->count||
                (a.source->type!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&a.source->type!=MARVEL_COOKED_STAGE_BASIC_SHADOW))return false;
            a.basic=(BasicAnim*)obj;a.basic_receipt=o->basics->receipts+r->admitted_row->data;
            if(a.basic_receipt->source_ordinal!=j->source_ordinal||a.basic_receipt->emitted_index!=found||
                a.basic->scene!=o->room->scene||!o->ops->basic_ready(o->ops->ctx,actor,a.basic,a.basic_receipt))return false;
        }
    }
    if(a.body||(a.source&&a.source->type==MARVEL_COOKED_STAGE_BEETLE)) {
        if(!o->ops->common_actor(o->ops->ctx,actor,obj,&a.common)||
            !a.common||a.common->character!=(Character*)obj||!marvel_stage01_common_actor_is_live(a.common)||
            !a.common->initialized||a.common->animated.animator!=&((Character*)obj)->anim)return false;
    }
    *out=a;return true;
}
static bool authenticate(void *ctx,const MarvelCookedCutsceneCast *cast,const Scene *s,const SceneObject *obj,MarvelSceneIdentity actor)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    return (cast&&s==o->room->scene&&subject(o,actor,(SceneObject*)obj,&a)&&a.source&&
        same(a.source->common.name,cast->game_object_name))||fail(o);
}
static bool camera_geometry(MarvelStage01ProductCastOwner *o)
{
    const MarvelStage01NativeContent *source=o->room->plan->original;
    StageCamera *c=o->room->scene->camera;
    float zoom;bool locked,editor;
    return source&&source->has_collision&&source->scene.offset_x==0.f&&source->scene.offset_y==0.f&&c&&
        source->collision.width>0&&source->collision.height>0&&source->collision.tile_scale>0&&
        c->mapW==source->collision.width*source->collision.tile_scale&&
        c->mapH==source->collision.height*source->collision.tile_scale&&
        o->ops->camera_geometry(o->ops->ctx,o->room->camera_id,&zoom,&locked,&editor)&&zoom==1.f&&locked&&!editor;
}
static MarvelCookedBytes ctext(const char *s)
{return (MarvelCookedBytes){(const uint8_t*)s,s?strlen(s):0};}
static bool capture(void *ctx,MarvelStage01Id id,SceneObject *obj,MarvelStage01IntroNativeBindingView *out)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    if(!out||!subject(o,id,obj,&a))return fail(o);
    MarvelStage01IntroNativeBindingView v={.position=obj->pos,.flipped=obj->flipped};
    if(a.basic) {
        const MarvelCookedRoleField *set=marvel_stage01_typed_scalar(o->room->plan->catalog,a.source,"BasicAnimatedGameObject","AnimationSet"),
            *tex=marvel_stage01_typed_scalar(o->room->plan->catalog,a.source,"BasicAnimatedGameObject","AnimationTexture");
        if(!set||!tex||set->kind!=MARVEL_ROLE_STRING||tex->kind!=MARVEL_ROLE_STRING)return fail(o);
        v.animator=&a.basic->anim;v.animated_gameobject=true;v.animation_set=set->value.text[0];
        v.texture_path=tex->value.text[0];v.current_animation=ctext(animatorName(v.animator));
    } else if(a.common) {
        v.animator=a.common->animated.animator;v.animated_gameobject=true;v.has_body=a.common->body_present;
        v.animation_set=a.common->animated.input->animator_key;v.current_animation=ctext(animatorName(v.animator));
    } else if(obj->kind==OBJ_CAMERA) {
        if(obj!=&o->room->camera->obj||id!=o->room->camera_id||!camera_geometry(o))return fail(o);
        v.position=(Vec3){o->room->scene->camera->x,o->room->scene->camera->y,0.f};
    } else if(a.source&&a.source->type==MARVEL_COOKED_STAGE_PARTICLE_FX) {
        if(!o->ops->particle_capture||!o->ops->particle_capture(o->ops->ctx,id,obj,&v))return fail(o);
    } else if(!a.source||(a.source->type!=MARVEL_COOKED_STAGE_CUTSCENE_NODE&&
        a.source->type!=MARVEL_COOKED_STAGE_CURVE&&a.source->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT))return fail(o);
    *out=v;return true;
}
static bool position(void *ctx,MarvelStage01Id id,SceneObject *obj,Vec3 p)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    if(!subject(o,id,obj,&a)||!isfinite(p.x)||!isfinite(p.y)||!isfinite(p.z))return fail(o);
    if(a.common)return marvel_stage01_common_actor_set_position(a.common,p)||fail(o);
    if(obj->kind==OBJ_CAMERA) {
        if(id!=o->room->camera_id||!camera_geometry(o))return fail(o);
        /* Original GameCamera2d.set_Position #12911, BeatEmUpCamera clamp
         * #4126. Native existing position path was source-derived with
         * same viewport, no editor, zoom1 and zero original scene offset. */
        cameraSetPosition(o->room->scene->camera,p.x,p.y);
        obj->pos=(Vec3){o->room->scene->camera->x,o->room->scene->camera->y,0.f};return true;
    }
    if(a.basic)return o->ops->basic_position(o->ops->ctx,a.basic,p)||fail(o);
    if(a.source->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT||
        a.source->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE||a.source->type==MARVEL_COOKED_STAGE_CURVE) {
        obj->pos=p;return true;
    }
    return (a.source->type==MARVEL_COOKED_STAGE_PARTICLE_FX&&o->ops->particle_position&&
        o->ops->particle_position(o->ops->ctx,id,obj,p))||fail(o);
}
static bool initial_position(void *ctx,MarvelStage01Id id,SceneObject *obj,Vec3 p)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    if(!subject(o,id,obj,&a)||!isfinite(p.x)||!isfinite(p.y)||!isfinite(p.z))return fail(o);
    if(a.common)return marvel_stage01_common_actor_set_initial_position(a.common,p)||fail(o);
    /* Source GameObject2d.InitialPosition setter writes only retained
     * initial position; no physical pose mutation. */
    obj->initialPos=p;return true;
}
static bool flipped(void *ctx,MarvelStage01Id id,SceneObject *obj,bool f)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    if(!subject(o,id,obj,&a))return fail(o);
    if(a.common)return marvel_stage01_common_actor_set_flipped(a.common,f)||fail(o);
    if(a.basic)return o->ops->basic_flip(o->ops->ctx,a.basic,f)||fail(o);
    if(a.source->type==MARVEL_COOKED_STAGE_PARTICLE_FX)
        return (o->ops->particle_flip&&o->ops->particle_flip(o->ops->ctx,id,obj,f))||fail(o);
    obj->flipped=f;return true;
}
static bool visible(void *ctx,MarvelStage01Id id,SceneObject *obj,bool value)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    if(!subject(o,id,obj,&a))return fail(o);
    if(a.common)return marvel_stage01_common_actor_set_visible(a.common,value)||fail(o);
    if(a.basic){a.basic->anim.visible=value;return true;}
    return fail(o); /* called only on source IAnimatedGameObject */
}
static bool rgba_get(MarvelStage01ProductCastOwner *o,const Subject *a,uint8_t out[4])
{
    if(a->basic)return o->ops->basic_rgba(o->ops->ctx,a->basic,out);
    if(a->common){memcpy(out,a->common->animated.current_rgba,4);return true;}
    return false;
}
static bool rgba_set(MarvelStage01ProductCastOwner *o,Subject *a,const uint8_t rgba[4])
{
    if(a->basic)return o->ops->basic_set_rgba(o->ops->ctx,a->basic,rgba);
    if(a->common) {
        memcpy(a->common->animated.current_rgba,rgba,4);
        return o->ops->common_rgba_publish(o->ops->ctx,a->common,rgba);
    }
    return false;
}
static bool alpha(void *ctx,MarvelStage01Id id,SceneObject *obj,float value)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;uint8_t rgba[4];
    if(!subject(o,id,obj,&a)||!isfinite(value)||!rgba_get(o,&a,rgba))return fail(o);
    float scaled=value*255.f;rgba[3]=scaled<=0.f?0:scaled>=255.f?255:(uint8_t)scaled;
    return rgba_set(o,&a,rgba)||fail(o);
}
static bool prediction(void *ctx,MarvelStage01Id id,SceneObject *obj)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    return (subject(o,id,obj,&a)&&a.common&&a.common->body_present&&
        a.common->ops->visit(a.common->ops->ctx,a.common,MARVEL_COMMON_BODY_RESET_PREDICTION,0.f,false))||fail(o);
}
static bool base_active(MarvelStage01ProductCastOwner *o,SceneObject *obj,bool value)
{
    bool collision;
    if(!o->ops->active_collision_manager(o->ops->ctx,&collision))return false;
    if(collision) {
        Scene *s=o->room->scene;
        if(s->invalidatedCount<0||s->invalidatedCount>SCENE_MAX_OBJECTS)return false;
        sceneInvalidate(s,obj);
        bool found=false;for(int i=0;i<s->invalidatedCount;++i)if(s->invalidated[i]==obj)found=true;
        if(!found)return false;
    }
    obj->active=value;return true;
}
bool marvel_stage01_product_cast_actor_active(void *ctx,MarvelStage01Id id,SceneObject *obj,bool value)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    if(!subject(o,id,obj,&a))return fail(o);
    if(a.body)return marvel_stage01_native_body_active(o->body_owner,&a.body->player,value)||fail(o);
    if(a.common)return marvel_stage01_common_actor_set_active(a.common,value)||fail(o);
    if(a.source->type==MARVEL_COOKED_STAGE_PARTICLE_FX)
        return (o->ops->particle_active&&o->ops->particle_active(o->ops->ctx,id,obj,value))||fail(o);
    return base_active(o,obj,value)||fail(o);
}
bool marvel_stage01_product_cast_actor_despawn(void *ctx,MarvelStage01Id id,SceneObject *obj)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    /* GameObject2d.Despawn #9454 calls actual virtual Active=false;
     * source actual Despawn action reached for SwarmOverlay01 (Basic).
     * Later subclass-specific overrides require source owner, not stock. */
    return (subject(o,id,obj,&a)&&a.basic&&base_active(o,obj,false))||fail(o);
}
static Animator *actual_animator(const Subject *a)
{return a->basic?&a->basic->anim:a->common?a->common->animated.animator:NULL;}
static bool register_animator(MarvelStage01ProductCastOwner *o,MarvelStage01Id actor,Animator *an,MarvelStage01Id *id)
{
    for(size_t i=0;i<o->animator_count;++i) {
        MarvelStage01LiveAnimatorIdentity *r=o->animators+i;
        if(r->actor==actor||r->animator==an) {
            if(r->actor!=actor||r->animator!=an||!r->id)return false;
            *id=r->id;return true;
        }
    }
    if(!o->animator_serial||*o->animator_serial==UINT64_MAX||o->animator_count>=o->animator_capacity)return false;
    *id=++*o->animator_serial;o->animators[o->animator_count++]=(MarvelStage01LiveAnimatorIdentity){*id,actor,an};
    return true;
}
static bool animator_view(void *ctx,MarvelStage01Id id,Animator *an,MarvelStage01IntroAnimatorView *out)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;MarvelStage01IntroAnimatorView v={0};
    if(!out||!subject(o,id,NULL,&a)||an!=actual_animator(&a)||!an->set||
        !rgba_get(o,&a,v.rgba)||!register_animator(o,id,an,&v.animator_id))return fail(o);
    /* BasicAnimatedGameObject extends GameObject2d, not AnimatedGameObject.
     * It implements the animator interface but PlayAnimation uses direct
     * Animator2d Replay/CurrentAnimationID, exactly source #18949. */
    v.animated_actor_class=a.common!=NULL;*out=v;return true;
}
bool marvel_stage01_product_cast_animator_resolve(void *ctx,MarvelStage01Id id,MarvelStage01Id *actor,Animator **animator)
{
    MarvelStage01ProductCastOwner *o=ctx;
    if(!live(o)||!id||!actor||!animator)return fail(o);
    for(size_t i=0;i<o->animator_count;++i) {
        const MarvelStage01LiveAnimatorIdentity *r=o->animators+i;Subject a;
        if(r->id!=id)continue;
        if(!subject(o,r->actor,NULL,&a)||r->animator!=actual_animator(&a))return fail(o);
        *actor=r->actor;*animator=r->animator;return true;
    }
    return fail(o);
}
bool marvel_stage01_product_cast_animator_ready(void *ctx,MarvelStage01Id actor,Animator *an)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;
    return (subject(o,actor,NULL,&a)&&actual_animator(&a)==an&&an&&an->set&&an->set->hdr&&
        an->set->marvelClipMeta&&!animatorMarvelMessageFault(an))||fail(o);
}
bool marvel_stage01_product_cast_prepare_clip(void *ctx,MarvelStage01Id id,Animator *an,int32_t clip)
{
    MarvelStage01ProductCastOwner *o=ctx;MarvelStage01Id actor;Animator *actual;Subject a;
    if(clip<0||!marvel_stage01_product_cast_animator_resolve(o,id,&actor,&actual)||actual!=an||
        !subject(o,actor,NULL,&a)||clip>=an->set->hdr->animCount||!animatorRequireMarvelClip(an,(unsigned)clip))return fail(o);
    /* Actual source Basic direct Animator2d path; request its original
     * native view/variant clip before any reached Replay/Select. */
    return (a.basic&&o->ops->basic_prepare_clip(o->ops->ctx,a.basic,(unsigned)clip))||fail(o);
}
bool marvel_stage01_product_cast_bind_animation_id(void *ctx,MarvelStage01Id id,Animator *an,MarvelCookedBytes key,bool read,int32_t *index)
{
    MarvelStage01ProductCastOwner *o=ctx;MarvelStage01Id actor;Animator *actual;char name[128];
    if(!index||!marvel_stage01_product_cast_animator_resolve(o,id,&actor,&actual)||actual!=an||
        !marvel_stage01_product_cast_animator_ready(o,actor,an))return fail(o);
    if(!read)return true; /* source fallback branch retains source binding, no GetAnimID */
    if(!text(key,name,sizeof name))return fail(o);
    *index=animFind(an->set,name);return *index>=0||fail(o);
}
bool marvel_stage01_product_cast_actor_play(void *ctx,MarvelStage01Id actor,SceneObject *co,MarvelCookedBytes key,bool keep,float speed)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;char name[128];
    if(!subject(o,actor,co,&a)||!text(key,name,sizeof name)||!isfinite(speed))return fail(o);
    if(a.body)return marvel_stage01_first_live_play_animation(a.body,name,keep,speed)||fail(o);
    if(a.common)return marvel_stage01_common_actor_play(a.common,name,keep,speed)||fail(o);
    return fail(o); /* Basic is not the original virtual AnimatedGameObject PlayAnimation receiver */
}
bool marvel_stage01_product_cast_animator_rgba(void *ctx,MarvelStage01Id id,Animator *an,const uint8_t rgba[4])
{
    MarvelStage01ProductCastOwner *o=ctx;MarvelStage01Id actor;Animator *actual;Subject a;
    return (rgba&&marvel_stage01_product_cast_animator_resolve(o,id,&actor,&actual)&&actual==an&&
        subject(o,actor,NULL,&a)&&rgba_set(o,&a,rgba))||fail(o);
}
static MarvelNYCutSpawnVisit spawn_visit(void *ctx,MarvelStage01Id room,MarvelStage01Id seat,MarvelNYPosition p,bool at,bool force)
{
    MarvelStage01ProductCastOwner *o=ctx;
    if(!actual_room(o)||room!=o->room->scene_id)return MARVEL_NY_CUT_SPAWN_UNAVAILABLE;
    return marvel_stage01_native_owner_visit_spawn(o->placement,room,seat,p,at,force);
}
static size_t player_count(void *ctx){MarvelStage01ProductCastOwner *o=ctx;return o->ops->player_count(o->ops->ctx);}
static bool player_at(void *ctx,size_t i,MarvelStage01Id *out){MarvelStage01ProductCastOwner *o=ctx;return o->ops->player_at(o->ops->ctx,i,out);}
static bool player_id(void *ctx,MarvelStage01Id id,int32_t *out){MarvelStage01ProductCastOwner *o=ctx;return o->ops->player_id(o->ops->ctx,id,out);}
static bool current_hero(void *ctx,MarvelStage01Id id,unsigned *out){MarvelStage01ProductCastOwner *o=ctx;return o->ops->current_hero_index(o->ops->ctx,id,out);}
static MarvelStage01DetachedBody *actual_player(MarvelStage01ProductCastOwner *o,MarvelStage01Id id,const Player *p)
{Subject a;return subject(o,id,(SceneObject*)p,&a)?a.body:NULL;}
static bool player_active(void *ctx,MarvelStage01Id id,const Player *p,bool *out)
{MarvelStage01DetachedBody *b=actual_player(ctx,id,p);if(!b||!out)return false;*out=b->player.c.obj.active;return true;}
static bool state0(void *ctx,MarvelStage01Id id,const Player *p,bool *out)
{MarvelStage01DetachedBody *b=actual_player(ctx,id,p);if(!b||!out)return false;*out=b->player.c.state==0;return true;}
static bool player_info(void *ctx,MarvelStage01Id id,const Player *p,MarvelStage01Id *out)
{MarvelStage01DetachedBody *b=actual_player(ctx,id,p);if(!b||!out)return false;*out=b->player_info;return true;}
static bool fixed_index(void *ctx,MarvelStage01Id id,const Player *p,unsigned *out)
{MarvelStage01ProductCastOwner *o=ctx;return actual_player(o,id,p)&&marvel_stage01_native_owner_fixed_index(o->placement,id,out);}
static bool hp(void *ctx,MarvelStage01Id id,const Player *p,int32_t *out)
{MarvelStage01DetachedBody *b=actual_player(ctx,id,p);int32_t max;return b&&marvel_stage01_first_live_health_read(b,out,&max);}
bool marvel_stage01_product_player_dead(void *ctx,MarvelStage01DetachedBody *b,bool *out)
{
    MarvelStage01ProductCastOwner *o=ctx;MarvelStage01DetachedBody *actual=NULL;int32_t hp_value,max;
    if(!live(o)||!b||!out||!marvel_stage01_native_materialized_body(o->body_owner,&b->player,&actual)||actual!=b||
        !marvel_stage01_first_live_health_read(b,&hp_value,&max))return fail(o);
    *out=hp_value<=0;return true; /* original DamageTaker.IsDead #20136 */
}
static bool dead(void *ctx,MarvelStage01Id id,const Player *p,bool *out)
{MarvelStage01DetachedBody *b=actual_player(ctx,id,p);return b&&marvel_stage01_product_player_dead(ctx,b,out);}
static bool ready(void *ctx,MarvelStage01Id id,const Player *p,bool *out)
{
    MarvelStage01ProductCastOwner *o=ctx;Subject a;bool ko,ground,jumping;
    if(!out||!subject(o,id,(SceneObject*)p,&a)||!a.body||!a.common||
        !o->ops->player_is_ko(o->ops->ctx,a.body,&ko))return false;
    /* Source #9467 IsKO || IsInStateKO || state2 || state1 => ready;
     * otherwise IsOnGround && !IsJumping, in that order. */
    const unsigned state=a.body->player.c.state;
    if(ko||marvel_stage01_first_live_is_ko(&a.body->player.c)||state==1||state==2){*out=true;return true;}
    if(!marvel_stage01_common_actor_is_on_ground(a.common,&ground))return false;
    if(!ground){*out=false;return true;}
    if(!o->ops->player_is_jumping(o->ops->ctx,a.body,&jumping))return false;
    *out=!jumping;return true;
}
static bool find_player(void *ctx,uint8_t player,MarvelStage01Id *out)
{MarvelStage01ProductCastOwner *o=ctx;return marvel_stage01_intro_find_player_info(&o->roster,player,out);}
static bool read_flag(void *ctx,MarvelStage01Id actor,MarvelScenePlayerProperty prop,bool *out)
{MarvelStage01ProductCastOwner *o=ctx;return marvel_stage01_intro_read_player_flag(&o->roster,actor,prop,out);}
static bool can_do(void *ctx,MarvelStage01Id actor,bool *out)
{MarvelStage01ProductCastOwner *o=ctx;return marvel_stage01_intro_player_can_do(&o->roster,actor,out);}
bool marvel_stage01_product_cast_scene_ready(void *ctx,MarvelStage01Id scene,bool *out)
{MarvelStage01ProductCastOwner *o=ctx;return marvel_stage01_intro_scene_ready(&o->roster,scene,out);}
bool marvel_stage01_product_player_authority(void *ctx,MarvelStage01DetachedBody *b,bool *out)
{MarvelStage01ProductCastOwner *o=ctx;return live(o)&&b&&out&&o->ops->player_authority(o->ops->ctx,b,out);}
static bool body_identity(MarvelStage01ProductCastOwner *o,MarvelStage01DetachedBody *body,MarvelStage01Id *out)
{
    if(!live(o)||!body||!out)return false;
    const MarvelSceneIdentityOwner *ids=&o->room->identities;
    for(size_t i=0;i<ids->capacity;++i) {
        const MarvelSceneIdentitySlot *slot=ids->slots+i;SceneObject *actual=NULL;
        if(slot->body==&body->player.c.obj&&slot->id&&marvel_scene_identity_resolve(ids,slot->id,&actual)&&
            actual==&body->player.c.obj){*out=slot->id;return true;}
    }
    return false;
}
bool marvel_stage01_product_player_visible(void *ctx,MarvelStage01DetachedBody *body,bool *out)
{
    MarvelStage01ProductCastOwner *o=ctx;MarvelStage01NativeCommonActor *common=NULL;MarvelStage01Id id;
    if(!live(o)||!body||!out||!body_identity(o,body,&id)||!o->ops->common_actor(o->ops->ctx,id,&body->player.c.obj,&common)||
        !common||common->character!=&body->player.c||!marvel_stage01_common_actor_is_live(common))return fail(o);
    *out=common->animated.master_visibility;return true;
}
bool marvel_stage01_product_set_player_visible(void *ctx,MarvelStage01DetachedBody *body,bool value)
{
    MarvelStage01ProductCastOwner *o=ctx;MarvelStage01NativeCommonActor *common=NULL;MarvelStage01Id id;
    return (live(o)&&body&&body_identity(o,body,&id)&&o->ops->common_actor(o->ops->ctx,id,&body->player.c.obj,&common)&&common&&
        common->character==&body->player.c&&marvel_stage01_common_actor_set_visible(common,value))||fail(o);
}
bool marvel_stage01_product_cast_owner_arm(MarvelStage01ProductCastOwner *o)
{
    const MarvelStage01ProductCastClassOps *p=o?o->ops:NULL;
    if(!o||o->bound||o->failed||!o->room||!o->body_owner||!o->placement||!o->basics||!o->selected||
        o->placement->room!=o->room||!o->animators||!o->animator_capacity||o->animator_count||!o->animator_serial||
        !p||!p->basic_ready||!p->basic_rgba||!p->basic_set_rgba||!p->basic_position||!p->basic_flip||!p->basic_prepare_clip||!p->common_actor||
        !p->common_rgba_publish||!p->camera_geometry||!p->active_collision_manager||!p->player_count||
        !p->player_at||!p->player_id||!p->current_hero_index||!p->player_is_ko||!p->player_is_jumping||!p->player_authority)
        return false;
    o->roster=(MarvelStage01IntroRoster){.ctx=o,.room=o->room->scene,.room_id=o->room->scene_id,
        .ids=&o->room->identities,.participants=&o->room->participants,.selected=o->selected,
        .player_count=player_count,.player_at=player_at,.player_id=player_id,.active_scene=active_scene,
        .read_active=player_active,.read_source_state0=state0,.read_player_info=player_info,
        .read_current_hero_index=current_hero,.read_player_index=fixed_index,.read_hp=hp,.read_dead=dead,.read_ready_for_lock=ready};
    o->bound=true;return live(o);
}
bool marvel_stage01_product_cast_owner_configure_casts(MarvelStage01ProductCastOwner *o,MarvelStage01IntroCastOwner *c)
{
    if(!live(o)||!c||c->armed||c->product_ctx||!c->room_driver||c->driver)return false;
    c->product_ctx=o;c->participants=&o->room->participants;c->player0_marker=o->room->marker;
    c->active_scene=active_scene;c->find_player_info=find_player;c->read_player_flag=read_flag;c->player_can_do=can_do;
    c->authenticate_gameobject=authenticate;c->animator_view=animator_view;c->capture_actor_binding=capture;
    c->set_actor_position=position;c->set_actor_initial_position=initial_position;c->set_actor_horizontal_flip=flipped;
    c->set_actor_visible=visible;c->set_actor_alpha=alpha;c->reset_body_displacement=prediction;
    c->visit_original_scene_spawn_player=spawn_visit;
    return marvel_stage01_intro_casts_arm(c)||fail(o);
}
