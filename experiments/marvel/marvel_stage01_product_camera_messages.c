#include "marvel_stage01_product_camera_messages.h"
static const int32_t ordered[]={15,16,30,67,68};
static bool fail(MarvelStage01ProductCameraMessages*m){if(m)m->failed=true;return false;}
static bool current(const MarvelStage01ProductCameraMessages*m,const SceneObject*b,MarvelSceneIdentity id)
{
    const MarvelStage01ProductCameraOwner*o=m?m->owner:NULL;
    const MarvelStage01RoomOwner*r=o?o->room:NULL;
    const MarvelStage01SourceRegistryRow*row=NULL;SceneObject*actual=NULL;MarvelCommonContext c;
    return m&&m->prepared&&!m->failed&&o&&o->prepared&&!o->failed&&r&&!r->failed&&r->selection_observed&&
      r->selection.original_story_handoff&&r->scene_id&&r->phase>=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&r->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
      m->common&&!m->common->class_only&&m->common->room==r&&m->common->cinematics==m->bus&&m->bus&&m->bus->bound&&!m->bus->failed&&m->bus->room==r&&
      marvel_stage01_product_common_read_context(m->common,&c)&&c.active_scene==r->scene&&c.room_generation==r->room_generation&&
      o->registry&&!o->registry->class_proof&&marvel_stage01_source_registry_active_scene(o->registry,r->scene)&&
      o->camera&&b==&o->camera->obj&&r->camera==o->camera&&b->initialized&&!b->disposed&&id&&id==o->member&&id==r->camera_id&&
      marvel_scene_identity_resolve(&r->identities,id,&actual)&&actual==b&&
      marvel_stage01_source_registry_find_body(o->registry,b,&row)&&row&&row->member_id==id&&row->source==o->source;
}
static bool owns(void*u,const SceneObject*b,MarvelSceneIdentity id,uint64_t allocation)
{
    const MarvelStage01ProductCameraMessages*m=u;uint64_t life;
    return current(m,b,id)&&m->registered&&m->external.body==b&&m->external.member==id&&
      m->external.allocation==allocation&&m->external.room_generation==m->owner->room->room_generation&&
      sceneNativeMembershipRead(m->owner->room->scene->nativeMembership,m->owner->room->scene,b,&life)&&life==m->native_incarnation;
}
static bool focus(void*u,const SceneObject*b,bool*out)
{
    const MarvelStage01ProductCameraMessages*m=u;
    if(!out||!m||!owns(u,b,m->external.member,m->external.allocation))return false;
    *out=m->owner->base.has_focus;return true;
}
static bool process(void*u,SceneObject*b,SceneObject*sender,int32_t id,const void*payload)
{
    (void)sender;(void)payload;MarvelStage01ProductCameraMessages*m=u;
    /* Exact original GameObject2d base only18, BeatEmUpCamera links
     * 67/68 but actual source ProcessMessage handles69/70 instead.
     * Do not invent a handler or route to stock native enum. */
    if(!m||!owns(m,b,m->external.member,m->external.allocation)||(id!=67&&id!=68)||m->visits==SIZE_MAX)return false;
    ++m->visits;return true;
}
static bool cinematic_prefix(const MarvelStage01ProductCameraMessages*m,size_t want)
{
    if(!m||!m->bus||m->bus->count>m->bus->capacity||want>3)return false;
    size_t n=0;
    for(size_t i=0;i<m->bus->count;i++){
      const MarvelStage01CinematicLink*l=m->bus->links+i;
      if(l->kind!=MARVEL_CINEMATIC_RECEIVER_CAMERA||l->object!=m->owner->camera)continue;
      if(n>=want||l->receiver!=m->owner->member||l->message!=(MarvelStage01CinematicMessage)n)return false;++n;
    }
    return n==want;
}
bool marvel_stage01_product_camera_messages_prepare(MarvelStage01ProductCameraMessages*m,MarvelStage01ProductCameraOwner*o,
    MarvelStage01ProductCommonOwner*c,MarvelStage01CinematicBus*bus,uint64_t*serial,
    bool(*link)(MarvelStage01CinematicBus*,CameraObject*,int32_t))
{
    if(!m||m->prepared||!o||!o->prepared||o->initialized||!c||!c->prepared||c->class_only||c->room!=o->room||
      !bus||bus!=c->cinematics||bus->room!=o->room||!serial||!link)return false;
    *m=(MarvelStage01ProductCameraMessages){.owner=o,.common=c,.bus=bus,.serial=serial,.link_cinematic_one=link,.prepared=true};
    return cinematic_prefix(m,0)||fail(m);
}
bool marvel_stage01_product_camera_message_link(void*u,CameraObject*a,MarvelSceneIdentity id,int32_t msg)
{
    MarvelStage01ProductCameraMessages*m=u;
    if(!current(m,a?&a->obj:NULL,id)||m->links>=sizeof ordered/sizeof *ordered||msg!=ordered[m->links])return fail(m);
    if(m->links<3){
        if(!cinematic_prefix(m,m->links)||!m->link_cinematic_one(m->bus,a,msg)||!cinematic_prefix(m,m->links+1))return fail(m);
    }else{
        if(!cinematic_prefix(m,3))return fail(m);
        if(!m->registered){
            const MarvelStage01RoomOwner*r=m->owner->room;
            if(!m->serial||*m->serial==UINT64_MAX||!sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,&a->obj,&m->native_incarnation))return fail(m);
            m->external=(MarvelProductExternalReceiver){.ctx=m,.body=&a->obj,.member=id,.allocation=++*m->serial,
                .room_generation=r->room_generation,.owns=owns,.has_focus=focus,.process=process};m->registered=true;
        }
        if(!owns(m,&a->obj,id,m->external.allocation)||!marvel_stage01_product_common_link_external(m->common,&m->external,msg))return fail(m);
    }
    ++m->links;return true;
}
bool marvel_stage01_product_camera_messages_ready(const MarvelStage01ProductCameraMessages*m)
{
    if(!m||m->links!=5||!owns((void*)m,m->external.body,m->external.member,m->external.allocation)||!cinematic_prefix(m,3))return false;
    size_t n=0;uint64_t prior=0;
    for(size_t i=0;i<m->common->link_count;i++){
      const MarvelProductCommonLink*l=m->common->links+i;
      if(l->actor||l->external.ctx!=m)continue;
      if(n>=2||l->message!=ordered[3+n]||l->allocation!=m->external.allocation||l->external.body!=m->external.body||
        l->external.member!=m->external.member||l->source_generation!=m->common->source_generation||l->serial<=prior)return false;
      prior=l->serial;++n;
    }
    return n==2;
}
bool marvel_stage01_product_camera_messages_unlink(MarvelStage01ProductCameraMessages*m)
{
    if(!marvel_stage01_product_camera_messages_ready(m)||!marvel_stage01_cinematic_unlink_receiver(m->bus,m->owner->camera)||
       !marvel_stage01_product_common_unlink_external(m->common,&m->external))return fail(m);
    m->registered=false;m->links=0;return true;
}
