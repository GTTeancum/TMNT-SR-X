#include "marvel_stage01_class_camera_messages.h"
#include "cutscene.h"
#include <math.h>
static const int32_t ordered[]={15,16,30,67,68};
static bool fail(MarvelStage01ClassCameraMessages*m){if(m)m->failed=true;return false;}
static bool owns(void*u,const SceneObject*o,MarvelSceneIdentity id,uint64_t allocation)
{
    const MarvelStage01ClassCameraMessages*m=u;const MarvelStage01ClassCamera*c=m?m->camera:NULL;
    const MarvelStage01ClassLocalScope*q=c?c->scope:NULL;const MarvelStage01RoomOwner*r=q&&q->proof?&q->proof->room:NULL;
    const MarvelStage01SourceRegistryRow*row=NULL;SceneObject*actual=NULL;uint64_t life;
    return m&&m->prepared&&!m->failed&&m->registered&&c&&c->constructed&&r&&!r->failed&&
       o==&c->camera.obj&&c->member==id&&id==m->receiver.member&&allocation==m->receiver.allocation&&
       r->room_generation==m->receiver.room_generation&&r->camera==&c->camera&&r->camera_id==id&&
       o->initialized&&o->kind==OBJ_CAMERA&&
       marvel_stage01_product_common_class_scene_live(q->common)&&
       marvel_scene_identity_resolve(&r->identities,id,&actual)&&actual==o&&
       sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,o,&life)&&life==m->native_incarnation&&
       marvel_stage01_source_registry_find_body(&q->registry,o,&row)&&row&&row->member_id==id&&row->source==c->source;
}
static bool has_focus(void*u,const SceneObject*o,bool*out)
{
    const MarvelStage01ClassCameraMessages*m=u;
    if(!out||!m||!owns(u,o,m->receiver.member,m->receiver.allocation))return false;
    *out=m->camera->base.has_focus;return true;
}
static bool resolve_controller(MarvelStage01ClassCameraMessages*m,SceneObject*sender,CutscenePlayer**out)
{
    const MarvelStage01ClassLocalScope*q=m->camera->scope;
    *out=NULL;if(!sender)return true; /* source isinst NULL */
    const MarvelStage01SourceRegistryRow*row=NULL;
    if(!marvel_stage01_source_registry_find_body(&q->registry,sender,&row)||!row||!row->member_id)return false;
    if(sender->kind!=OBJ_CUTSCENE){
        /* Actual scoped source class tag proves not ICutsceneController,
         * not arbitrary unknown native object. */
        return row->source&&row->source->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER;
    }
    if(!row->source||row->source->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER||row->external||row->pooled)return false;
    CutscenePlayer*cp=(CutscenePlayer*)sender;
    if(cp->scene!=q->proof->room.scene||!cp->data||!sender->initialized||!cp->authoredDriver||
       cutscenePlayerAuthoredFailed(cp)||cp->authoredResolveCount!=1)return false;
    *out=cp;return true;
}
static bool process(void*u,SceneObject*o,SceneObject*sender,int32_t id,const void*payload)
{
    (void)payload;MarvelStage01ClassCameraMessages*m=u;
    if(!m||!owns(m,o,m->receiver.member,m->receiver.allocation))return false;
    MarvelStage01ClassCamera*c=m->camera;CameraObject*a=&c->camera;Scene*s=c->scope->proof->room.scene;
    StageCamera*k=s->camera;
    if(!k)return false;
    ++m->visits;
    /* Source ParisObject.ProcessMessage ret; GameObject2d base handle
     * 18 only (network RemoteRole1 despawn). Actual BeatEmUp receiver
     * links 67/68 but ProcessMessage handles 69/70, not 67/68.
     * Preserve source mismatch rather than inventing handlers. */
    if(id==67||id==68)return true;
    if(id==15||id==30){
        CutscenePlayer*cp=NULL;if(!resolve_controller(m,sender,&cp))return fail(m);
        a->cutscene=cp?&cp->proxy.obj:NULL;s->cameraInCutscene=cp!=NULL;k->takenOver=cp&&cp->data->takeoverCamera;
        c->state.movement_taken_over=k->takenOver;
        return true;
    }
    if(id==16){
        CutscenePlayer*cp=NULL;
        if(!resolve_controller(m,a->cutscene,&cp))return fail(m);
        if(cp&&cp->data->takeoverCamera){
            /* Original exact Flat projection from current camera center
             * when relinquishing takeover. Only verified actual one
             * horizontal Stage01 path accepted by this class scope. */
            if(!isfinite(c->state.width)||!isfinite(c->state.height)||!isfinite(c->state.zoom)||c->state.zoom<=0||
               k->waypointCount!=2||k->waypoints[0][1]!=k->waypoints[1][1]||
               k->waypoints[0][0]>=k->waypoints[1][0])return fail(m);
            float x=k->x+c->state.width/c->state.zoom*.5f,y=k->y+c->state.height/c->state.zoom*.5f;
            float ratio=cameraFlatRatio(k,x,y);
            if(!isfinite(ratio)||ratio<0.f||ratio>1.f)return fail(m);
            k->dragRatio=-1;k->pathRatio=ratio;k->pathSpeed=0;
            m->pos_on_path=m->previous_pos_on_path=(Vec3){k->waypoints[0][0]+ratio*(k->waypoints[1][0]-k->waypoints[0][0]),k->waypoints[0][1],0};
        }
        a->cutscene=NULL;s->cameraInCutscene=false;k->takenOver=false;c->state.movement_taken_over=false;
        return true;
    }
    return false;
}
bool marvel_stage01_class_camera_messages_prepare(MarvelStage01ClassCameraMessages*m,MarvelStage01ClassCamera*c,uint64_t*serial)
{
    if(!m||m->prepared||!c||!serial)return false;
    *m=(MarvelStage01ClassCameraMessages){.camera=c,.durable_allocation=serial,.prepared=true};return true;
}
bool marvel_stage01_class_camera_message_link(void*u,CameraObject*a,MarvelSceneIdentity id,int32_t message)
{
    MarvelStage01ClassCameraMessages*m=u;MarvelStage01ClassCamera*c=m?m->camera:NULL;
    if(!m||!m->prepared||m->failed||!c||!c->scope||!c->scope->proof||a!=&c->camera||id!=c->member||
       m->links>=sizeof ordered/sizeof *ordered||message!=ordered[m->links])return fail(m);
    MarvelStage01RoomOwner*r=&c->scope->proof->room;
    if(!m->registered){
        if(!id||!m->durable_allocation||*m->durable_allocation==UINT64_MAX||
           !sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,&a->obj,&m->native_incarnation))return fail(m);
        m->receiver=(MarvelProductExternalReceiver){.ctx=m,.body=&a->obj,.member=id,
           .allocation=++*m->durable_allocation,.room_generation=r->room_generation,
           .owns=owns,.has_focus=has_focus,.process=process};
        m->registered=true;
    }
    if(!owns(m,&a->obj,id,m->receiver.allocation)||
       !marvel_stage01_product_common_link_external(c->scope->common,&m->receiver,message))return fail(m);
    ++m->links;return true;
}
bool marvel_stage01_class_camera_messages_ready(const MarvelStage01ClassCameraMessages*m)
{
    if(!m||m->links!=sizeof ordered/sizeof *ordered||
       !owns((void*)m,m->receiver.body,m->receiver.member,m->receiver.allocation))return false;
    const MarvelStage01ProductCommonOwner*o=m->camera->scope->common;
    size_t n=0;uint64_t prior=0;
    for(size_t i=0;i<o->link_count;++i){
        const MarvelProductCommonLink*l=o->links+i;
        if(l->actor||l->external.ctx!=m)continue;
        if(n>=m->links||l->message!=ordered[n]||l->allocation!=m->receiver.allocation||
           l->external.body!=m->receiver.body||l->external.member!=m->receiver.member||
           l->source_generation!=o->source_generation||l->serial<=prior)return false;
        prior=l->serial;++n;
    }
    return n==m->links;
}
bool marvel_stage01_class_camera_messages_unlink(MarvelStage01ClassCameraMessages*m)
{
    if(!marvel_stage01_class_camera_messages_ready(m)||
       !marvel_stage01_product_common_unlink_external(m->camera->scope->common,&m->receiver))return fail(m);
    m->links=0;m->registered=false;return true;
}
