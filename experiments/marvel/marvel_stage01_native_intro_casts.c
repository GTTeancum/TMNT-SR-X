#include "marvel_stage01_native_intro_casts.h"
#include "player.h"
#include <math.h>
#include <string.h>

static bool exact_text(MarvelCookedBytes t,const char *s,size_t capacity)
{
    size_t n=0;
    while (n<capacity && s[n]) ++n;
    return n<capacity&&n==t.size&&(!n||(t.data&&!memcmp(t.data,s,n)));
}
static bool copy_text(char *out,size_t capacity,MarvelCookedBytes source)
{
    if (source.size>=capacity||(source.size&&(!source.data||memchr(source.data,0,source.size))))
        return false;
    if (source.size) memcpy(out,source.data,source.size);
    out[source.size]=0;
    return true;
}
static bool project_one(const MarvelCookedCutsceneCast *a,LvlCutsceneCast *out)
{
    if (!a||!out||!isfinite(a->alpha)||!isfinite(a->position[0])||
        !isfinite(a->position[1])||!isfinite(a->position[2])||
        (a->kind!=MARVEL_COOKED_CAST_GAME_OBJECT&&a->kind!=MARVEL_COOKED_CAST_PLAYER))
        return false;
    LvlCutsceneCast d={0};
    d.kind=a->kind==MARVEL_COOKED_CAST_PLAYER?CS_CAST_PLAYER:CS_CAST_GAMEOBJECT;
    d.playerId=a->player_id;
    d.startVisible=a->start_visible;
    d.startHorizontalFlipped=a->start_horizontal_flipped;
    d.renderFlashTexture=a->render_flash_texture;
    if (!copy_text(d.objectName,sizeof d.objectName,a->game_object_name)||
        !copy_text(d.animSet,sizeof d.animSet,a->animation_set)||
        !copy_text(d.startAnimation,sizeof d.startAnimation,a->start_animation))
        return false;
    *out=d;
    return true;
}
bool marvel_stage01_project_intro_native_casts(
    const MarvelNYCutProgram *p,LvlCutsceneCast *out,size_t capacity)
{
    if (!p||!p->prepared||p->initialized||p->failed||!out||!p->casts||
        !p->cast_count||p->cast_count>capacity) return false;
    size_t players=0,markers=0;
    for (size_t i=0;i<p->cast_count;++i) {
        const MarvelCookedCutsceneCast *a=&p->casts[i].authored;
        if (!project_one(a,out+i)) return false;
        if (a->kind==MARVEL_COOKED_CAST_PLAYER) {
            if (a->player_id>=4) return false;
            ++players;
        } else if (marvel_cooked_string_equals(a->game_object_name,"Player0Spawn")) ++markers;
    }
    return players==4&&markers==1;
}
static bool data_matches(const LvlCutsceneCast *d,const MarvelCookedCutsceneCast *a)
{
    LvlCutsceneCast projected;
    return d&&project_one(a,&projected)&&d->kind==projected.kind&&
        d->playerId==projected.playerId&&d->startVisible==projected.startVisible&&
        d->startHorizontalFlipped==projected.startHorizontalFlipped&&
        d->renderFlashTexture==projected.renderFlashTexture&&
        exact_text(a->game_object_name,d->objectName,sizeof d->objectName)&&
        exact_text(a->animation_set,d->animSet,sizeof d->animSet)&&
        exact_text(a->start_animation,d->startAnimation,sizeof d->startAnimation);
}
static bool current(MarvelStage01IntroCastOwner *o)
{
    MarvelStage01Id active=0;
    if (!o||!o->armed||o->failed||!o->participants||
        o->participants->count>MARVEL_SCENE_SEATS||
        !o->scene||!o->controller||!o->ids||!o->runtime_program||
        !o->active_scene||!o->active_scene(o->product_ctx,&active)||active!=o->scene_id)
        return false;
    bool owns;
    if (o->driver) {
        const MarvelStage01NativeIntroDriver *d=o->driver;
        owns=!o->room_driver&&d->scene==o->scene&&d->controller==o->controller&&d->ids==o->ids&&
            d->scene_id==o->scene_id&&d->controller_id==o->controller_id&&d->marker_id==o->marker_id&&
            d->bridge&&o->runtime_program==&d->bridge->program&&
            marvel_stage01_native_intro_matches(d,o->controller,o->scene);
    } else {
        const MarvelStage01NativeRoomCinematic *d=o->room_driver;
        owns=d&&d->scene==o->scene&&d->controller==o->controller&&d->ids==o->ids&&
            d->scene_id==o->scene_id&&d->controller_id==o->controller_id&&d->first_spawn_marker==o->marker_id&&
            o->runtime_program==d->program&&marvel_stage01_native_room_cinematic_matches(d,o->controller,o->scene);
    }
    if (!owns) return false;
    for (unsigned i=0;i<o->participants->count;++i)
        if (o->participants->seats[i].count>MARVEL_SCENE_HEROES_PER_SEAT)
            return false;
    return true;
}
static bool fail(MarvelStage01IntroCastOwner *o)
{
    if (o) o->failed=true;
    return false;
}
static MarvelStage01IntroNativeCastRecord *record(MarvelStage01IntroCastOwner *o,MarvelStage01Id id)
{
    if (!current(o)||!id||o->count>o->capacity) return NULL;
    CutscenePlayer *cp=o->controller;
    const MarvelNYCutProgram *p=o->runtime_program;
    for (size_t i=0;i<o->count;++i) {
        MarvelStage01IntroNativeCastRecord *c=o->records+i;
        if (c->id!=id) continue;
        if (c->ordinal!=i||i>=p->cast_count||!cp->cs||!cp->casts||!cp->castData||cp->cs->castCount<0||
            i>=(size_t)cp->cs->castCount||c->native!=cp->casts+i||
            c->authored!=&p->casts[i].authored||
            c->native->data!=cp->castData+i||!data_matches(c->native->data,c->authored))
            return NULL;
        return c;
    }
    return NULL;
}
static bool native_binding(MarvelStage01IntroCastOwner *o,MarvelStage01IntroNativeCastRecord *c)
{
    SceneObject *actor=NULL;
    if (!c||!c->native) return false;
    if (!c->actor) return !c->native->obj; /* actual null receiver */
    if (!marvel_scene_identity_resolve(o->ids,c->actor,&actor)||
        actor!=c->native->obj) return false;
    if (c->authored->kind==MARVEL_COOKED_CAST_PLAYER)
        return actor->kind==OBJ_PLAYER&&((const Player*)actor)->c.scene==o->scene;
    if (marvel_cooked_string_equals(c->authored->game_object_name,"Player0Spawn"))
        return o->player0_marker&&c->actor==o->marker_id&&
            actor==&o->player0_marker->obj&&
            marvel_stage01_native_cutscene_node_member(o->player0_marker,o->scene,
                o->ids,c->actor);
    return true;
}
static bool identity_of(MarvelStage01IntroCastOwner *o,SceneObject *p,MarvelSceneIdentity *out)
{
    const MarvelSceneIdentityOwner *ids=o->ids;
    if (!p||!ids||!ids->slots||!out) return false;
    MarvelSceneIdentity found=0;
    for (size_t i=0;i<ids->capacity;++i) {
        const MarvelSceneIdentitySlot *r=ids->slots+i;
        if (r->body!=p) continue;
        if (found||!r->id) return false;
        found=r->id;
    }
    SceneObject *confirmed=NULL;
    if (!found||!marvel_scene_identity_resolve(ids,found,&confirmed)||confirmed!=p) return false;
    *out=found;
    return true;
}
static bool init_cast(void *ctx,MarvelStage01Id controller,const MarvelCookedCutsceneCast *a,
                      MarvelStage01Id *out)
{
    MarvelStage01IntroCastOwner *o=ctx;
    if (!current(o)||!a||!out||controller!=o->controller_id||
        o->count>=o->capacity||!o->cast_serial||*o->cast_serial==UINT64_MAX)
        return fail(o);
    CutscenePlayer *cp=o->controller;
    const MarvelNYCutProgram *p=o->runtime_program;
    const size_t i=o->count;
    if (p->owner!=controller||i>=p->cast_count||&p->casts[i].authored!=a||
        !cp->cs||cp->cs->castCount<0||i>=(size_t)cp->cs->castCount||
        !cp->casts||!cp->castData||cp->casts[i].data!=cp->castData+i||
        cp->casts[i].obj||!data_matches(cp->casts[i].data,a))
        return fail(o);

    /* This is the actual one cast constructor's retained native backing.
     * Original serialized fields are stored on that object, not copied
     * into an additional scheduled cast. The subsequent native Reset
     * still owns source actor resolution and reset values. */
    CutsceneCast *native=cp->casts+i;
    native->visible=a->visible;
    native->alpha=a->alpha;
    native->flipped=a->horizontal_flipped;
    native->pos=(Vec3){a->position[0],a->position[1],a->position[2]};
    MarvelStage01Id id=++*o->cast_serial;
    o->records[i]=(MarvelStage01IntroNativeCastRecord){
        .id=id,.ordinal=i,.native=native,.authored=a,
        .start_position={a->start_position[0],a->start_position[1],a->start_position[2]},
        .start_flipped=a->start_horizontal_flipped,.animation_set=a->animation_set,
        .texture_path=a->texture_path,.start_animation=a->start_animation
    };
    ++o->count;
    *out=id;
    return true;
}
/* ParisEngine.BasicGameObjectCutsceneCast.SetGameObject #19655.
 * GameObject -> actual animator/body and current/start pose are captured
 * at this exact binding visit. Its Position getter #19635 later returns
 * the cached current field, NOT a new GameObject2d.Position read. */
static bool bind_actor(MarvelStage01IntroCastOwner *o,MarvelStage01IntroNativeCastRecord *c,
                       MarvelStage01Id actor,SceneObject *body)
{
    c->native->obj=body;
    c->actor=actor;
    c->animator=NULL;
    c->has_body=false;
    c->animated_gameobject=false;
    if (!body) return !actor;
    MarvelStage01IntroNativeBindingView v={0};
    if (body->kind==OBJ_MARVEL_CUTSCENE_NODE||body->kind==OBJ_MARVEL_CURVE_OBJECT) {
        /* The dedicated CutsceneNode is a true base GameObject2d marker:
         * original IL has no Position override, animator, body or texture. */
        v.position=body->pos;
        v.flipped=body->flipped;
    } else if (!o->capture_actor_binding(o->product_ctx,actor,body,&v)) return false;
    if (!isfinite(v.position.x)||!isfinite(v.position.y)||!isfinite(v.position.z)) return false;
    c->native->pos=c->start_position=v.position;
    c->native->flipped=c->start_flipped=v.flipped;
    if (v.animated_gameobject&&!v.animator) return false;
    c->animator=v.animator;
    c->has_body=v.has_body;
    c->animated_gameobject=v.animated_gameobject;
    c->animation_set=v.animation_set;
    c->texture_path=v.texture_path;
    c->start_animation=v.current_animation;
    return true;
}
static bool write_visible(MarvelStage01IntroCastOwner *o,MarvelStage01IntroNativeCastRecord *c,bool v)
{
    c->native->visible=v;
    /* Source #19647 re-reads actual IAnimatedGameObject.Animator on its
     * native actor, not a stock prototype or the cached animator field. */
    return !c->animated_gameobject||
        (c->native->obj&&o->set_actor_visible(o->product_ctx,c->actor,c->native->obj,v));
}
static bool write_alpha(MarvelStage01IntroCastOwner *o,MarvelStage01IntroNativeCastRecord *c,float alpha)
{
    c->native->alpha=alpha;
    /* Source #19645 applies ColorHelper.WithAlpha to actual current
     * Animator.AnimColor; leave this real typed renderer visit to its
     * owner rather than using native stock BasicAnim-only alpha. */
    return !c->animated_gameobject||
        (c->native->obj&&o->set_actor_alpha(o->product_ctx,c->actor,c->native->obj,alpha));
}
static bool base_reset(MarvelStage01IntroCastOwner *o,MarvelStage01IntroNativeCastRecord *c)
{
    /* CutsceneCast.Reset #19445 -> BasicGameObjectCutsceneCast.Reset
     * #19651: visibility/offset/alpha on previous actual receiver;
     * ShouldClearPositionOnReset=false; copy cached start and flip;
     * then clear SetGameObject. The next provider performs real Find. */
    if (!write_visible(o,c,c->authored->start_visible)) return false;
    c->native->offset=(Vec3){0,0,0};
    if (!write_alpha(o,c,1.f)) return false;
    c->native->pos=c->start_position;
    c->native->flipped=c->start_flipped;
    return bind_actor(o,c,0,NULL);
}
static bool resolve_player(void *ctx,MarvelStage01Id cast,uint8_t id,
                           MarvelStage01Id *seat_out,MarvelStage01Id *actor_out)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if (!c||!native_binding(o,c)||!seat_out||!actor_out||
        c->authored->kind!=MARVEL_COOKED_CAST_PLAYER||c->authored->player_id!=id)
        return fail(o);
    MarvelStage01Id seat=0,actor=0;
    SceneObject *body=NULL;
    if (!o->find_player_info(o->product_ctx,id,&seat)) return fail(o);
    if (seat) {
        if (!marvel_scene_representative(o->participants,seat,o->read_player_flag,o->product_ctx,&actor))
            return fail(o);
        if (actor) {
            MarvelSceneBinding actual;
            if (!marvel_scene_actor_binding(o->participants,actor,&actual)||actual.participant!=seat||
                !marvel_scene_identity_resolve(o->ids,actor,&body)||
                body->kind!=OBJ_PLAYER||((Player*)body)->c.scene!=o->scene)
                return fail(o);
        }
    }
    /* Absent PlayerInfo or not-yet-spawned Player are genuine zero results,
     * not a default roster selection or stock scene.players[0]. */
    if (!bind_actor(o,c,actor,body)) return fail(o);
    c->participant=seat;
    *seat_out=seat;
    *actor_out=actor;
    return true;
}
static bool reset_cast(void *ctx,MarvelStage01Id cast,const MarvelCookedCutsceneCast *a)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if (!c||c->authored!=a||!native_binding(o,c)) return fail(o);
    if (!base_reset(o,c)) return fail(o);
    c->participant=0;
    if (a->kind==MARVEL_COOKED_CAST_PLAYER) {
        MarvelStage01Id seat,body;
        if (!resolve_player(o,cast,a->player_id,&seat,&body)) return fail(o);
        /* Original Basic.Reset has a placeholder branch only if both
         * GameObject and Animator are null. In this first-room scope
         * absent seats' authored texture/animation paths are empty.
         * Later nonempty placeholder cases remain unsupported. */
        if (!body&&(c->animation_set.size||c->texture_path.size)) return fail(o);
        return write_visible(o,c,a->start_visible)||fail(o);
    }
    /* Real original GameObjectCast.FindGameObject in Scene.Active by
     * authored name. It is not a source ordinal or preview object. */
    SceneObject *body=sceneFindByName(o->scene,c->native->data->objectName);
    MarvelSceneIdentity actor;
    if (!body) {
        /* Original Scene2d.GetGameObjectDataByName #13222 walks source
         * GameObject2dList with exact string comparison, returning null
         * when absent. Basic.Reset #19651 then calls SetupPlaceholderAnimator
         * #19654, which constructs NOTHING for empty TexturePath AND
         * AnimationSetPath. Row165 BankHeistBeetleNode2 is this actual
         * authored case; preserve cached source start Position without
         * synthesizing a Scene actor. A source-present missing native
         * actor is NOT this source null case. */
        if (!o->room_driver||!o->room_driver->sections||
            c->ordinal>=o->room_driver->program->cast_count||
            o->room_driver->sections->cast_receipts[c->ordinal].source!=a||
            o->room_driver->sections->cast_receipts[c->ordinal].named_room_members||
            c->animation_set.size||c->texture_path.size||
            marvel_cooked_string_equals(a->game_object_name,"Player0Spawn"))return fail(o);
        return native_binding(o,c)||fail(o);
    }
    if (!identity_of(o,body,&actor)||
        !o->authenticate_gameobject(o->product_ctx,a,o->scene,body,actor)||
        !bind_actor(o,c,actor,body))
        return fail(o);
    return native_binding(o,c)||fail(o);
}
static bool cast_view(void *ctx,MarvelStage01Id cast,MarvelNYCutView *out)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if (!c||!out||!native_binding(o,c)) return fail(o);
    const Vec3 pos=c->native->pos; /* actual cached Cast.Position */
    Animator *an=c->animator; /* actual SetGameObject captured Animator */
    MarvelNYCutView result={
        .actor=c->actor,.active=c->native->obj&&c->native->obj->active,
        .can_do=c->authored->kind==MARVEL_COOKED_CAST_GAME_OBJECT,
        .position={pos.x,pos.y,pos.z},.alpha=c->native->alpha,
        .current_room_actor_binding=c->actor!=0
    };
    if (c->authored->kind==MARVEL_COOKED_CAST_PLAYER&&c->actor&&
        !o->player_can_do(o->product_ctx,c->actor,&result.can_do))
        return fail(o);
    if (an) {
        MarvelStage01IntroAnimatorView v={0};
        if (!c->actor||!o->animator_view(o->product_ctx,c->actor,an,&v)||!v.animator_id)
            return fail(o);
        result.animator=v.animator_id;
        result.animation_finished=an->finished;
        result.current_animation=an->anim;
        result.animated_actor_class=v.animated_actor_class;
        memcpy(result.anim_rgba,v.rgba,sizeof result.anim_rgba);
    }
    *out=result;
    return true;
}
static bool set_position(void *,MarvelStage01Id,const float [3]);
static bool cast_tick(void *ctx,MarvelStage01Id cast,float dt)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    /* BasicGameObjectCutsceneCast.Tick #19656 ticks only a placeholder
     * animator without GameObject, then no-op base Cast.Tick. All
     * reached first-room placeholders are proven empty at Reset. */
    return (c&&isfinite(dt)&&dt>=0.f&&native_binding(o,c)&&
        (c->actor||!c->animator))||fail(o);
}
static bool cast_post(void *ctx,MarvelStage01Id cast)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if (!c||!native_binding(o,c)) return fail(o);
    /* CutsceneCast.PostTick #19449: nonnull actual Follow invokes
     * Follow.Position getter then this Cast.Position setter. */
    if (!c->follow) return true;
    MarvelStage01IntroNativeCastRecord *target=record(o,c->follow);
    if (!target||!native_binding(o,target)) return fail(o);
    const Vec3 value=target->native->pos;
    const float pos[3]={value.x,value.y,value.z};
    return set_position(o,cast,pos);
}
static bool set_position(void *ctx,MarvelStage01Id cast,const float pos[3])
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if (!c||!pos||!isfinite(pos[0])||!isfinite(pos[1])||!isfinite(pos[2])||
        !native_binding(o,c)) return fail(o);
    const Vec3 value={pos[0],pos[1],pos[2]};
    if (c->native->obj) {
        SceneObject *body=c->native->obj;
        if (body->kind==OBJ_MARVEL_CUTSCENE_NODE||body->kind==OBJ_MARVEL_CURVE_OBJECT) {
            /* Actual dedicated marker is plain GameObject2d with no
             * virtual Position override, animator or body component. */
            body->pos=value;
        } else if (!o->set_actor_position(o->product_ctx,c->actor,body,value))
            return fail(o);
    }
    /* BasicGameObjectCutsceneCast.set_Position #19636 updates the cached
     * current field even when no actor exists, then real body reset. */
    c->native->pos=value;
    if (c->has_body&&(!c->native->obj||
        !o->reset_body_displacement(o->product_ctx,c->actor,c->native->obj)))
        return fail(o);
    return true;
}
static bool set_initial_position(void *ctx,MarvelStage01Id cast,const float pos[3])
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if(!c||!pos||!isfinite(pos[0])||!isfinite(pos[1])||!isfinite(pos[2])||!native_binding(o,c))return fail(o);
    const Vec3 v={pos[0],pos[1],pos[2]};
    if(c->native->obj) {
        SceneObject *body=c->native->obj;
        if(body->kind==OBJ_MARVEL_CUTSCENE_NODE||body->kind==OBJ_MARVEL_CURVE_OBJECT)body->initialPos=v;
        else if(!o->set_actor_initial_position||!o->set_actor_initial_position(o->product_ctx,c->actor,body,v))return fail(o);
    }
    /* Original BasicGameObjectCutsceneCast.set_InitialPosition #19638
     * updates the SAME cached field as Position but visits native
     * GameObject2d.InitialPosition, NOT current physical Position. */
    c->native->pos=v;return true;
}
static bool set_flip(void *ctx,MarvelStage01Id cast,bool value)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if(!c||!native_binding(o,c))return fail(o);
    if(c->native->obj) {
        SceneObject *body=c->native->obj;
        if(body->kind==OBJ_MARVEL_CUTSCENE_NODE||body->kind==OBJ_MARVEL_CURVE_OBJECT)body->flipped=value;
        else if(!o->set_actor_horizontal_flip||!o->set_actor_horizontal_flip(o->product_ctx,c->actor,body,value))return fail(o);
    } else if(c->animator)return fail(o); /* reached actual placeholder animator not supported */
    c->native->flipped=value;return true;
}
static bool set_visible(void *ctx,MarvelStage01Id cast,bool value)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    return (c&&native_binding(o,c)&&write_visible(o,c,value))||fail(o);
}
static bool set_alpha(void *ctx,MarvelStage01Id cast,float alpha)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    return (c&&isfinite(alpha)&&native_binding(o,c)&&
        write_alpha(o,c,alpha))||fail(o);
}
static bool get_curve(void *ctx,MarvelStage01Id cast,MarvelStage01Id *out)
{
    MarvelStage01IntroCastOwner *o=ctx;
    MarvelStage01IntroNativeCastRecord *c=record(o,cast);
    if (!c||!out||!native_binding(o,c)) return fail(o);
    /* FollowPath.Start #19081 gets BasicGameObjectCast.GameObject and
     * casts it to actual CurveObject. Genuine null is not a proxy. */
    if (!c->native->obj) {*out=0;return true;}
    if (c->native->obj->kind!=OBJ_MARVEL_CURVE_OBJECT||
        !marvel_stage01_native_curve_member((const MarvelStage01NativeCurve*)c->native->obj,
            o->scene,o->ids,c->actor))
        return fail(o);
    *out=c->actor;
    return true;
}
static bool sample_curve(void *ctx,MarvelStage01Id curve,float ratio,MarvelNYCutCurve *out)
{
    MarvelStage01IntroCastOwner *o=ctx;
    SceneObject *obj=NULL;
    if (!current(o)||!curve||!out||
        !marvel_scene_identity_resolve(o->ids,curve,&obj)||
        obj->kind!=OBJ_MARVEL_CURVE_OBJECT||
        !marvel_stage01_native_curve_sample((const MarvelStage01NativeCurve*)obj,
            o->scene,o->ids,curve,ratio,out)) return fail(o);
    return true;
}
static bool spawn_player(void *ctx,MarvelStage01Id seat,const float pos[3],bool at,bool force)
{
    MarvelStage01IntroCastOwner *o=ctx;
    if (!current(o)||!seat||!pos||!at||!force||
        !isfinite(pos[0])||!isfinite(pos[1])||!isfinite(pos[2]))
        return fail(o);
    /* The typed action has already resolved its actual PlayerCast and
     * captured its target's live Cast.Position; do not query or substitute
     * the marker/fallback here. Exactly one captured not-yet-spawned
     * PlayerCast must own this participant in this solo source scope. */
    size_t matches=0;
    for (size_t i=0;i<o->count;++i) {
        MarvelStage01IntroNativeCastRecord *c=o->records+i;
        if (c->participant!=seat) continue;
        if (c->authored->kind!=MARVEL_COOKED_CAST_PLAYER||c->actor||
            !native_binding(o,c)) return fail(o);
        ++matches;
    }
    if (matches!=1) return fail(o);
    const MarvelNYPosition p={pos[0],pos[1],pos[2]};
    const MarvelNYCutSpawnVisit result=o->visit_original_scene_spawn_player(
        o->product_ctx,o->scene_id,seat,p,at,force);
    if (result!=MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED&&
        result!=MARVEL_NY_CUT_SPAWN_ORIGINAL_RETURNED) return fail(o);
    return true; /* original caller re-resolves the same cast after either */
}
bool marvel_stage01_intro_casts_arm(MarvelStage01IntroCastOwner *o)
{
    if (!o||o->armed||o->failed||o->count||
        (o->driver!=NULL)==(o->room_driver!=NULL)||!o->participants||
        !o->records||!o->cast_serial||!o->active_scene||!o->find_player_info||!o->read_player_flag||
        !o->player_can_do||!o->authenticate_gameobject||!o->animator_view||
        !o->capture_actor_binding||!o->set_actor_position||!o->set_actor_visible||!o->set_actor_alpha||
        !o->reset_body_displacement||!o->visit_original_scene_spawn_player)
        return false;
    const MarvelNYCutProgram *prepared;
    if (o->driver) {
        MarvelStage01NativeIntroDriver *d=o->driver;
        if (!d->source||!d->bridge||d->source->phase!=MARVEL_NY_INTRO_SOURCE_SELECTED)
            return false;
        prepared=&d->source->prepared;
        o->scene=d->scene;o->controller=d->controller;o->ids=d->ids;o->scene_id=d->scene_id;
        o->controller_id=d->controller_id;o->marker_id=d->marker_id;
        o->runtime_program=&d->bridge->program;
    } else {
        MarvelStage01NativeRoomCinematic *d=o->room_driver;
        if (!d||!d->sections||!d->sections->accepted||d->sections->source.program!=d->program)
            return false;
        prepared=d->program;
        o->scene=d->scene;o->controller=d->controller;o->ids=d->ids;o->scene_id=d->scene_id;
        o->controller_id=d->controller_id;o->marker_id=d->first_spawn_marker;
        o->runtime_program=d->program;
    }
    CutscenePlayer *cp=o->controller;
    const MarvelNYCutProgram *p=prepared;
    if (!cp||!cp->cs||!cp->casts||!cp->castData||!p||!p->prepared||p->initialized||p->failed||
        !p->casts||(o->marker_id&&!p->cast_count)||p->cast_count>o->capacity||cp->cs->castCount<0||
        p->cast_count!=(size_t)cp->cs->castCount||
        (o->marker_id&&(!o->player0_marker||
         !marvel_stage01_native_cutscene_node_member(o->player0_marker,o->scene,o->ids,o->marker_id))))
        return false;
    for (size_t i=0;i<p->cast_count;++i)
        if (cp->casts[i].data!=cp->castData+i||cp->casts[i].obj||
            !data_matches(cp->castData+i,&p->casts[i].authored)) return false;
    o->armed=true;
    return true;
}
bool marvel_stage01_intro_cast_ops(MarvelStage01IntroCastOwner *o,MarvelNYCutOps *ops)
{
    if (!o||!o->armed||o->failed||o->count||!ops||ops->ctx!=o)
        return false;
    ops->init_cast=init_cast;
    ops->reset_cast=reset_cast;
    ops->get_cast=cast_view;
    ops->cast_tick=cast_tick;
    ops->cast_post=cast_post;
    ops->set_position=set_position;
    ops->set_initial_position=o->set_actor_initial_position?set_initial_position:NULL;
    ops->set_horizontal_flip=o->set_actor_horizontal_flip?set_flip:NULL;
    ops->set_visible=set_visible;
    ops->set_alpha=set_alpha;
    ops->resolve_player=resolve_player;
    ops->spawn_player=spawn_player;
    ops->get_curve=get_curve;
    ops->sample_curve=sample_curve;
    return true;
}
