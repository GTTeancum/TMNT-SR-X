#include "marvel_stage01_cinematic_message_bus.h"
#include <string.h>
static bool fail(MarvelStage01CinematicBus *b){if(b)b->failed=true;return false;}
static bool room_member(const MarvelStage01CinematicBus *b,MarvelStage01Id id,const SceneObject *o)
{
    SceneObject *actual=NULL;
    return b&&b->room&&!b->room->failed&&id&&o&&
        marvel_scene_identity_resolve(&b->room->identities,id,&actual)&&actual==o;
}
static bool live(const MarvelStage01CinematicBus *b)
{
    MarvelStage01Id active=0;
    return b&&b->bound&&!b->failed&&b->room&&b->room->ops&&b->room->scene&&
        b->room->scene_id&&b->room->ops->read_active_scene(b->room->ops->ctx,&active)&&
        active==b->room->scene_id&&b->count<=b->capacity;
}
static bool controller_id(const MarvelStage01CinematicBus *b,const SceneObject *o,MarvelStage01Id *id)
{
    if(!b||!o||!id||o->kind!=OBJ_CUTSCENE)return false;
    for(size_t i=0;i<b->room->plan->join_count;++i) {
        const MarvelStage01ActorReceipt *r=b->room->storage.receipts+i;
        if(b->room->plan->joins[i].native_kind==OBJ_CUTSCENE&&room_member(b,r->actor_id,o)) {
            CutscenePlayer *cp=(CutscenePlayer*)o;
            if(!cp->authoredDriver||cutscenePlayerAuthoredFailed(cp))return false;
            *id=r->actor_id;return true;
        }
    }
    return false;
}
bool marvel_stage01_cinematic_bus_arm(MarvelStage01CinematicBus *b)
{
    const MarvelStage01CinematicBusOps *o=b?b->ops:NULL;
    if(!b||b->bound||b->failed||!b->room||!b->bodies||!b->links||!b->capacity||b->count||
        !o||!o->read_receiver_focus||!o->should_process||!o->player_authority||!o->player_dead||
        !o->player_visible||!o->set_player_visible||!o->owns_hud||!o->visit_hud||
        !o->visit_context||!o->visit_game_info||!o->visit_achievement||!o->read_network_connected)return false;
    b->bound=true;return true;
}
static bool link_three(MarvelStage01CinematicBus *b,MarvelStage01CinematicReceiverKind kind,MarvelStage01Id id,void *obj)
{
    if(!b||!b->bound||b->failed||!id||!obj||b->count>b->capacity||b->capacity-b->count<3)return fail(b);
    /* Original AddMessageLinks order #4109/#9591/#1563: 15,16,30.
     * Source Link appends, without deduplication; original unlink owns
     * stale entries. Keep same order independently for each channel. */
    for(unsigned k=0;k<3;++k)b->links[b->count++]=(MarvelStage01CinematicLink){kind,(MarvelStage01CinematicMessage)k,id,obj};
    return true;
}
bool marvel_stage01_cinematic_link_camera(MarvelStage01CinematicBus *b,CameraObject *c)
{
    return (b&&b->room&&c&&c==b->room->camera&&room_member(b,b->room->camera_id,&c->obj)&&
        link_three(b,MARVEL_CINEMATIC_RECEIVER_CAMERA,b->room->camera_id,c))||fail(b);
}
bool marvel_stage01_cinematic_link_player(MarvelStage01CinematicBus *b,Player *p)
{
    MarvelStage01DetachedBody *body=NULL;
    /* Original ParisObject.Reset may LinkMessage while a native pool body
     * is attached but not yet admitted. Stable actual allocation lifetime
     * is the source receiver identity; actual Scene membership is checked
     * at reached non-disposed delivery, not fabricated in Init. */
    return (b&&p&&marvel_stage01_native_materialized_body(b->bodies,p,&body)&&body&&
        link_three(b,MARVEL_CINEMATIC_RECEIVER_PLAYER,body->allocation_generation,p))||fail(b);
}
bool marvel_stage01_cinematic_link_player_message(MarvelStage01CinematicBus *b,Player *p,int32_t source)
{
    MarvelStage01DetachedBody *body=NULL;
    MarvelStage01CinematicMessage k;
    switch(source){
    case 15:k=MARVEL_SOURCE_CINEMATIC_LOCK;break;
    case 16:k=MARVEL_SOURCE_CINEMATIC_UNLOCK;break;
    case 30:k=MARVEL_SOURCE_CINEMATIC_BOSS_LOCK;break;
    default:return fail(b);
    }
    if(!b||!b->bound||b->failed||b->count>=b->capacity||!p||
        !marvel_stage01_native_materialized_body(b->bodies,p,&body)||!body||!body->allocation_generation)return fail(b);
    b->links[b->count++]=(MarvelStage01CinematicLink){MARVEL_CINEMATIC_RECEIVER_PLAYER,k,body->allocation_generation,p};
    return true;
}
bool marvel_stage01_cinematic_link_hud(MarvelStage01CinematicBus *b,MarvelStage01Id id,void *hud)
{
    return (b&&b->ops&&b->ops->owns_hud(b->ops->ctx,id,hud)&&
        link_three(b,MARVEL_CINEMATIC_RECEIVER_HUD,id,hud))||fail(b);
}
bool marvel_stage01_cinematic_unlink_receiver(MarvelStage01CinematicBus *b,const void *obj)
{
    if(!b||!b->bound||b->failed||!obj||b->count>b->capacity)return fail(b);
    for(size_t i=b->count;i-->0;)if(b->links[i].object==obj) {
        memmove(b->links+i,b->links+i+1,(b->count-i-1)*sizeof *b->links);--b->count;
    }
    return true;
}
bool marvel_stage01_cinematic_bus_ready(const MarvelStage01CinematicBus *b)
{
    if(!live(b))return false;
    unsigned camera[3]={0},hud[3]={0};
    for(size_t i=0;i<b->count;++i) {
        const MarvelStage01CinematicLink *l=b->links+i;
        if(l->message>MARVEL_SOURCE_CINEMATIC_BOSS_LOCK)return false;
        if(l->kind==MARVEL_CINEMATIC_RECEIVER_CAMERA) {
            if(l->object!=b->room->camera||!room_member(b,l->receiver,&b->room->camera->obj))return false;
            ++camera[l->message];
        } else if(l->kind==MARVEL_CINEMATIC_RECEIVER_HUD) {
            if(!b->ops->owns_hud(b->ops->ctx,l->receiver,l->object))return false;
            ++hud[l->message];
        }
    }
    /* Stage01 actual source camera and MainHUD register all three.
     * Source Player subscriptions are dynamic and tied to real pool Reset. */
    for(unsigned i=0;i<3;++i)if(camera[i]!=1||hud[i]!=1)return false;
    return true;
}
bool marvel_stage01_product_detect_player_lock(MarvelStage01CinematicBus *b,MarvelStage01DetachedBody *body)
{
    MarvelStage01DetachedBody *actual=NULL;
    if(!live(b)||!body||!marvel_stage01_native_materialized_body(b->bodies,&body->player,&actual)||
        actual!=body||body->player.c.scene!=b->room->scene)return fail(b);
    Scene *s=b->room->scene;
    /* Original Player.DetectCutsceneLock #9700: actual forward list of
     * ICutsceneController (source interface census: room CutscenePlayer).
     * Use the original synchronous IsPlaying, including reentrancy BEFORE
     * first action, and live CanSendCutsceneLock. */
    for(int i=0;i<s->objectCount;++i) {
        SceneObject *o=s->objects[i];
        if(o->kind!=OBJ_CUTSCENE)continue;
        MarvelStage01Id id=0;
        if(!controller_id(b,o,&id))return fail(b);
        CutscenePlayer *cp=(CutscenePlayer*)o;
        if(o->active&&cutscenePlayerIsPlaying(cp)&&cp->canSendCutsceneLock) {
            body->source_current_cutscene=id;body->player.currentCutscene=o;return true;
        }
    }
    body->source_current_cutscene=0;body->player.currentCutscene=NULL;return true;
}
static bool visit_camera(MarvelStage01CinematicBus *b,const MarvelStage01CinematicLink *l,const MarvelStage01CinematicMessageValue *m)
{
    CameraObject *c=l->object;Scene *s=b->room->scene;
    if(c!=b->room->camera||!room_member(b,l->receiver,&c->obj)||!s->camera)return false;
    /* Source BeatEmUpCamera.ProcessMessage #4120: #15/#30 stores
     * sender as ICutsceneController; #16 snaps path only if actually
     * taken over, then clears source current controller. */
    if(m->kind==MARVEL_SOURCE_CINEMATIC_UNLOCK) {
        bool taken=c->cutscene&&((CutscenePlayer*)c->cutscene)->data->takeoverCamera;
        s->camera->takenOver=taken;
        if(taken)cameraEndTakeover(s->camera);
        c->cutscene=NULL;s->cameraInCutscene=false;s->camera->takenOver=false;
    } else {
        MarvelStage01Id id;
        if(!controller_id(b,m->sender,&id))return false;
        c->cutscene=m->sender;s->cameraInCutscene=true;
        s->camera->takenOver=((CutscenePlayer*)m->sender)->data->takeoverCamera!=0;
    }
    return true;
}
static bool visit_player(MarvelStage01CinematicBus *b,const MarvelStage01CinematicLink *l,const MarvelStage01CinematicMessageValue *m)
{
    MarvelStage01DetachedBody *body=NULL;
    if(!marvel_stage01_native_materialized_body(b->bodies,l->object,&body)||body->allocation_generation!=l->receiver)return false;
    if(body->player.c.obj.disposed)return true; /* source global message filter */
    if(m->kind==MARVEL_SOURCE_CINEMATIC_UNLOCK) {
        body->source_current_cutscene=0;body->player.currentCutscene=NULL;
        if(body->source_hidden_by_cinematic) {
            if(!b->ops->set_player_visible(b->ops->ctx,body,true))return false;
            body->source_hidden_by_cinematic=false;
        }
        return true;
    }
    bool authority;
    if(!b->ops->player_authority(b->ops->ctx,body,&authority)||
        (authority&&!marvel_stage01_product_detect_player_lock(b,body)))return false;
    if(m->has_int) {
        bool visible,dead=false;
        if(!b->ops->player_visible(b->ops->ctx,body,&visible)||
            (visible&&!b->ops->player_dead(b->ops->ctx,body,&dead)))return false;
        body->source_hidden_by_cinematic=visible&&dead&&m->int_value>0;
        if(body->source_hidden_by_cinematic&&!b->ops->set_player_visible(b->ops->ctx,body,false))return false;
    }
    return true;
}
static bool send(MarvelStage01CinematicBus *b,Scene *s,const MarvelStage01CinematicMessageValue *m)
{
    if(!marvel_stage01_cinematic_bus_ready(b)||s!=b->room->scene||!m)return fail(b);
    bool connected;
    if(!b->ops->read_network_connected(b->ops->ctx,&connected)||connected)return fail(b); /* local source only */
    /* Source MessageSystem.SendMessage #13792 reverse list order, focus,
     * disposed, ShouldProcessMessage, actual virtual receiver. Do not use
     * unrelated native stock enum values or native sceneBroadcast. */
    for(size_t i=b->count;i-->0;) {
        if(i>=b->count)return fail(b);
        const MarvelStage01CinematicLink l=b->links[i];
        if(l.message!=m->kind)continue;
        bool focus,process;
        if(!b->ops->read_receiver_focus(b->ops->ctx,&l,&focus))return fail(b);
        if(!focus)continue;
        if(l.kind==MARVEL_CINEMATIC_RECEIVER_CAMERA&&((CameraObject*)l.object)->obj.disposed)continue;
        if(l.kind==MARVEL_CINEMATIC_RECEIVER_PLAYER&&((Player*)l.object)->c.obj.disposed)continue;
        if(!b->ops->should_process(b->ops->ctx,&l,m,&process))return fail(b);
        if(!process)continue;
        bool ok=l.kind==MARVEL_CINEMATIC_RECEIVER_CAMERA?visit_camera(b,&l,m):
            l.kind==MARVEL_CINEMATIC_RECEIVER_PLAYER?visit_player(b,&l,m):
            b->ops->owns_hud(b->ops->ctx,l.receiver,l.object)&&b->ops->visit_hud(b->ops->ctx,l.receiver,l.object,m);
        if(!ok)return fail(b);
    }
    return (b->ops->visit_context(b->ops->ctx,m)&&b->ops->visit_game_info(b->ops->ctx,m)&&
        b->ops->visit_achievement(b->ops->ctx,m))||fail(b);
}
bool marvel_stage01_cinematic_bus_send_lock(void *ctx,Scene *s,SceneObject *sender,bool boss,bool hide)
{
    MarvelStage01CinematicBus *b=ctx;MarvelStage01Id id;
    if(!controller_id(b,sender,&id))return fail(b);
    MarvelStage01CinematicMessageValue m={boss?MARVEL_SOURCE_CINEMATIC_BOSS_LOCK:MARVEL_SOURCE_CINEMATIC_LOCK,sender,true,hide?1:0};
    return send(b,s,&m);
}
bool marvel_stage01_cinematic_bus_send_unlock(void *ctx,Scene *s)
{
    MarvelStage01CinematicMessageValue m={.kind=MARVEL_SOURCE_CINEMATIC_UNLOCK};
    return send(ctx,s,&m);
}
