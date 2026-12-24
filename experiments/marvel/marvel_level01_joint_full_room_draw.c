#include "marvel_level01_joint_full_room_draw.h"
#include "marvel_level01_joint_camera_draw.h"
#include "marvel_level01_joint_eager_draw.h"
#include "marvel_stage01_full_post_reset.h"
#include "marvel_stage01_source_registry.h"

static bool fail(MarvelLevel01JointFullRoomDraw*d){if(d)d->failed=true;return false;}
static bool prepare(void*u,MarvelStage01ClassLocalScope*s,const MarvelLevel01FullVisibilityRecord*v)
{
    MarvelLevel01JointFullRoomDraw*d=u;MarvelStage01JointRoomScope*r=d?d->room:NULL;
    if(!d||!d->enabled||d->prepared||d->failed||!r||!r->prepared||!r->complete_authored||
       !r->camera.finished||r->camera.failed||s!=r->camera.boss.scope||s!=r->remaining.scope||
       !s||!v||!v->completed||v->actual_scene!=s->proof->room.scene||v->actual_proof!=s->proof||
       v->actual_camera_runtime!=&r->camera.camera.camera||v->authored_physical!=412||v->authored_textures!=5||
       !r->post_reset_owner||!r->post_reset_owner->receipt.complete||
       !marvel_stage01_source_registry_class_ready(&s->registry))return fail(d);
    if(!marvel_level01_noncharacter_draw_prepare(&d->noncharacters,s,&r->remaining.animation,&r->remaining.pickup,&r->remaining.spawner,v))return fail(d);
    d->scope=s;d->visibility=v;d->prepared=true;return true;
}
static bool collect(void*u,const MarvelStage01ClassLocalScope*s,const SceneObject*b,StageActor*out,size_t cap,size_t*written)
{
    MarvelLevel01JointFullRoomDraw*d=u;MarvelStage01JointRoomScope*r=d?d->room:NULL;
    if(!d||!d->prepared||d->failed||!r||s!=d->scope||!b||!written||!b->active||!b->initialized||b->disposed)return fail(d);
    bool ok=false;
    switch(b->kind){
    case OBJ_ENEMY:case OBJ_BREAKABLE:
        ok=marvel_level01_class_all_character_draw_row(s,&r->camera.boss.eager,&r->camera.boss.boss,&r->remaining.breakable,d->visibility,
            b,out,cap,written,r->camera.joint.extra_draw_progress);
        if(ok)++d->character_visits;
        break;
    case OBJ_PICKUP:case OBJ_MARVEL_ENEMY_SPAWNER:
        ok=marvel_level01_noncharacter_draw_collect(&d->noncharacters,b,out,cap,written);
        break;
    case OBJ_CAMBLOCK:{
        const MarvelStage01ClassCamBlocks*blocks=&r->camera.blocks;
        const MarvelStage01ClassCamBlock*found=NULL;
        for(size_t i=0;i<blocks->count;i++)if(b==&blocks->blocks[i].body.obj){
            if(found)return fail(d);found=blocks->blocks+i;}
        /* Original full PostReset has changed source wave/difficulty
         * state. Verify exact same owner, Idle current FSM and completed
         * source PostReset, not the before-PostReset reset-only verifier. */
        *written=0;
        ok=found&&blocks->count==16&&marvel_stage01_class_camblocks_verify_init((void*)blocks,s->proof,b)&&
          found->reset_done&&found->post_reset_done&&found->current==CAMBLOCK_IDLE&&found->body.state==CAMBLOCK_IDLE&&
          found->previous==255&&found->changed;
        if(ok)++d->camera_control_visits;
        break;}
    case OBJ_CAMERA:case OBJ_CUTSCENE:
        ok=marvel_level01_joint_camera_collect(&r->camera,s,b,out,cap,written);
        if(ok)++d->camera_control_visits;
        break;
    default:return fail(d);
    }
    return ok?true:fail(d);
}
bool marvel_level01_joint_full_room_draw_enable(MarvelLevel01JointFullRoomDraw*d,MarvelStage01JointRoomScope*r,bool raw)
{
    if(!d||d->enabled||!r||!r->prepared||!r->complete_authored||!r->post_reset_owner||r->camera.boss.scope||
       !r->camera.joint.lifecycle_only||!r->camera.joint.run_original_layer_visibility||
       !r->camera.joint.prepare_actual_renderer||r->camera.joint.collect_actual_extra_draw||r->camera.joint.full_draw_ctx)return false;
    d->room=r;d->enabled=true;
    r->camera.joint.full_draw_ctx=d;
    r->camera.joint.prepare_actual_full_draw=prepare;r->camera.joint.collect_actual_extra_draw=collect;
    r->camera.joint.lifecycle_only=false;r->camera.joint.draw_actual_camera_world=true;r->camera.joint.present_actual_camera_raw=raw;
    return true;
}
