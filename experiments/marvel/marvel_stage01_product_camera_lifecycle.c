#include "marvel_stage01_product_camera_lifecycle.h"
static bool exact(const MarvelStage01ProductCameraLifecycle*x,const MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,const SceneObject*b,MarvelSceneIdentity id)
{
    return x&&x->camera&&x->blocks&&r&&x->camera->room==r&&x->blocks->room==r&&!x->blocks->proof&&
       r->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&j&&j->emitted_index<r->receipt_count&&
       j==r->plan->joins+j->emitted_index&&id&&id==r->storage.receipts[j->emitted_index].actor_id&&
       marvel_stage01_room_verify_actor_join((void*)r,r->scene,j->emitted_index,r->storage.receipts[j->emitted_index].admitted_row,b);
}
bool marvel_stage01_product_camera_lifecycle_init(MarvelStage01ProductCameraLifecycle*x,MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,SceneObject*b,MarvelSceneIdentity id,bool*handled)
{
    if(!handled||!exact(x,r,j,b,id)||b->initialized)return false;
    *handled=false;
    if(b->kind==OBJ_CAMERA){*handled=true;return marvel_stage01_product_camera_init(x->camera,b,id);}
    if(b->kind==OBJ_CAMBLOCK){*handled=true;return marvel_stage01_product_camblocks_init(x->blocks,b);}
    return true;
}
bool marvel_stage01_product_camera_lifecycle_visit(MarvelStage01ProductCameraLifecycle*x,MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,SceneObject*b,MarvelSceneIdentity id,MarvelStage01SourceActorVisit visit,bool*handled)
{
    if(!handled||!exact(x,r,j,b,id)||!b->initialized||visit==MARVEL_SOURCE_ACTOR_INIT)return false;
    *handled=false;
    /* Camera.Reset runs its actual native product Reset VT callback
     * installed at true source Init. No duplicate direct call here. */
    if(b->kind!=OBJ_CAMBLOCK)return true;
    if(visit==MARVEL_SOURCE_ACTOR_RESET){*handled=true;return marvel_stage01_product_camblocks_reset(x->blocks,b);}
    if(visit==MARVEL_SOURCE_ACTOR_POSTRESET){*handled=true;return marvel_stage01_class_camblock_post_reset(x->blocks,b);}
    return true; /* actual source visibility predicate owned by layer */
}
bool marvel_stage01_product_camera_lifecycle_owns_initial_reset(void*u,const MarvelStage01RoomOwner*r,const CameraObject*c,const CamBlock*b)
{
    MarvelStage01ProductCameraLifecycle*x=u;
    if(!x||!x->camera||!x->blocks||!r||x->camera->room!=r||x->blocks->room!=r||x->blocks->proof||
       c!=r->camera||c!=x->camera->camera||!marvel_stage01_product_camera_verify(x->camera,true)||
       !marvel_stage01_product_camblocks_verify(x->blocks,true))return false;
    for(size_t i=0;i<x->blocks->count;++i){
        const MarvelStage01ClassCamBlock*row=x->blocks->blocks+i;
        if(&row->body!=b)continue;
        return row->source==r->plan->catalog->objects+14&&row->member==r->intro_block_id&&
            row->post_reset_done&&row->body.state==CAMBLOCK_IDLE&&row->current==CAMBLOCK_IDLE;
    }
    return false;
}
