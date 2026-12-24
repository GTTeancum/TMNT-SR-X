#include "marvel_level01_full_visibility.h"
#include "marvel_original_animated_visibility.h"
#include "marvel_stage01_live_pickup.h"
#include "marvel_stage01_live_spawner.h"
#include <math.h>
#include <string.h>
#include <limits.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool source_texture(MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i,MarvelLevel01SourceTextureVisibility*out)
{
    const MarvelStage01TypedActor*a=k->catalog->objects+i;const Stage*stage=s->proof->stage;
    const MarvelCookedTextureActor*t=&a->texture;const MarvelStage01StageAppend*m=NULL;
    if(!a->is_texture||!a->common.starts_active||t->crop_x||t->crop_y||t->crop_w||t->crop_h||
       !s->registry.owns_static_texture(s->registry.texture_ctx,&s->proof->room,i,a))return false;
    size_t registry_matches=0;
    for(size_t j=0;j<s->registry.count;j++){const MarvelStage01SourceRegistryRow*r=s->registry.rows+j;
      if(eq(r->id,a->common.id)){if(!r->texture||r->body||r->source!=a||r->registration_generation!=s->registry.generation||
         !r->source_start_active||r->source_initial_position.x!=a->common.x||r->source_initial_position.y!=a->common.y||
         r->source_initial_position.z!=a->common.z)return false;registry_matches++;}}
    if(registry_matches!=1)return false;
    /* Independent source group census: none of these five static
     * TextureGameObject rows belongs to an original activation group. */
    for(size_t j=0;j<k->catalog->member_count;j++)if(eq(k->catalog->members[j],a->common.id))return false;
    /* All five real source textures have authored Rectangle.Empty crop,
     * so exact verified native TSTG Image untrimmed width/height is the
     * original full texture extent (not atlas padded sheet or trim). */
    for(size_t j=0;j<k->append_count;j++)if(k->appends[j].source_ordinal==i){
        if(m||k->appends[j].role!=MARVEL_STAGE_SPRITE||!eq(k->appends[j].guid,a->common.id))return false;m=k->appends+j;}
    if(!m||m->index>=stage->hdr->spriteCount||!stage->sprites||!stage->images||!stage->spriteOff)return false;
    const TstgSprite*p=stage->sprites+m->index;
    if(p->image>=stage->hdr->imageCount||p->flags&TSTG_START_OFF||stage->spriteOff[m->index]||
       p->x!=a->common.x||p->y!=a->common.y||p->z!=a->common.z||p->originX!=t->origin_x||p->originY!=t->origin_y||
       !isfinite(p->x-p->originX)||!isfinite(p->y-p->originY)||fabsf(p->x-p->originX)>536870912.f||fabsf(p->y-p->originY)>536870912.f)return false;
    const TstgImage*img=stage->images+p->image;if(!img->w||!img->h)return false;
    Rect z={(int)(p->x-p->originX),(int)(p->y-p->originY),img->w,img->h};bool visible;
    if(!marvel_stage01_class_local_scope_visible_rect(s,s->proof->room.scene,z,&visible))return false;
    /* Actual source texture visibility sidecar, not native spriteOff:
     * source visibility is not source Active and cannot disable art. */
    *out=(MarvelLevel01SourceTextureVisibility){i,m->index,z,visible,visible,true};return true;
}
static bool physical(MarvelStage01ClassLocalScope*s,MarvelLevel01ClassBasicOwner*basics,const MarvelLevel01FullVisibilityOps*ops,
    SceneObject*b,const MarvelStage01SourceRegistryRow*r,MarvelLevel01FullVisibilityRecord*out)
{
    if(!b||!r||!r->member_id||r->pending||b->disposed||!b->initialized)return false;
    const MarvelCookedStageType t=r->source?r->source->type:MARVEL_COOKED_STAGE_UNSUPPORTED;
    /* Source Get_NeedsVisibilityCheck overrides literal false for these
     * four exact classes. No stock camera update or animation events. */
    if(!r->external&&!r->pooled){
        switch(t){
        case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:if(b->kind!=OBJ_CAMERA)return false;out->skipped_source_virtual++;return true;
        case MARVEL_COOKED_STAGE_CAMERA_BLOCK:if(b->kind!=OBJ_CAMBLOCK)return false;out->skipped_source_virtual++;return true;
        case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:if(b->kind!=OBJ_CUTSCENE)return false;out->skipped_source_virtual++;return true;
        case MARVEL_COOKED_STAGE_CUTSCENE_NODE:if(b->kind!=OBJ_MARVEL_CUTSCENE_NODE)return false;out->skipped_source_virtual++;return true;
        default:break;
        }
    }
    if(!b->active){out->skipped_inactive++;return true;} /* actual inherited NeedsVisibilityCheck */
    bool visible=false,audible=false;
    if(b->kind==OBJ_BASICANIM){
        BasicAnim*a=(BasicAnim*)b;Rect z;
        if(r->external||r->pooled||(t!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&t!=MARVEL_COOKED_STAGE_BASIC_SHADOW)||
           !marvel_level01_class_basic_owns_visibility(basics,a)||
           !marvel_original_visibility_frame_rect(&a->anim,(Vec3){b->pos.x+a->marvelAnimationOffset.x,b->pos.y+a->marvelAnimationOffset.y,b->pos.z+a->marvelAnimationOffset.z},
                b->flipped,false,a->scale,0,&z)||
           !marvel_stage01_class_local_scope_visible_rect(s,s->proof->room.scene,z,&visible))return false;
        audible=visible;b->visibleOnScreen=visible;b->animAudible=audible;
    }else if(b->kind==OBJ_ENEMY||b->kind==OBJ_BREAKABLE){
        Character*c=(Character*)b;MarvelStage01CommonRuntime*runt=&s->common->common;
        MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(runt,c);
        if(!e||e->hero||r->external||r->pooled||!e->eager||e->eager->source!=r->source||
           !marvel_stage01_common_runtime_visibility(runt,c,s,marvel_stage01_class_local_scope_visible_rect))return false;
        visible=b->visibleOnScreen;audible=b->animAudible;
    }else if(b->kind==OBJ_PICKUP){
        const MarvelStage01LivePickup*p=(const MarvelStage01LivePickup*)b;
        if(r->external||r->pooled||(t!=MARVEL_COOKED_STAGE_HEALTH_PICKUP&&t!=MARVEL_COOKED_STAGE_ENERGY_PICKUP&&t!=MARVEL_COOKED_STAGE_CUBE_PICKUP)||
           !marvel_stage01_live_pickup_matches(p,b)||!p->reset_done||
           !marvel_original_animated_visibility(s,&p->base,1,0,false,&visible,&audible))return false;
    }else if(b->kind==OBJ_MARVEL_ENEMY_SPAWNER){
        const MarvelStage01LiveSpawner*p=(const MarvelStage01LiveSpawner*)b;
        if(r->external||r->pooled||t!=MARVEL_COOKED_STAGE_ANIMATED_SPAWNER||!marvel_stage01_live_spawner_matches(p,b)||!p->reset_done||
           !marvel_original_animated_visibility(s,&p->base,1,0,false,&visible,&audible))return false;
    }else if(b->kind==OBJ_PARTICLEFX){
        const MarvelParticleFXNative*p=NULL;
        if((!r->external&&t!=MARVEL_COOKED_STAGE_PARTICLE_FX)||!ops->read_actual_particle(ops->ctx,b,&p)||!p||
           &p->native.obj!=b||!marvel_particle_fx_native_is_live(p)||
           !marvel_original_default_visibility(s,b,&visible,&audible))return false;
    }else{
        if(r->external||r->pooled)return false; /* other genuine dynamic source roles remain blocked */
        switch(t){
        case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:if(b->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)return false;break;
        case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:if(b->kind!=OBJ_MARVEL_ROOM_ENTRANCE)return false;break;
        case MARVEL_COOKED_STAGE_WAYPOINTS:if(b->kind!=OBJ_MARVEL_WAYPOINT_CONTAINER)return false;break;
        case MARVEL_COOKED_STAGE_CURVE:if(b->kind!=OBJ_MARVEL_CURVE_OBJECT)return false;break;
        /* SoundTrigger -> Trigger -> GameObject2d, no source visibility
         * override (RoomExit/Trigger3D differ; neither present here). */
        case MARVEL_COOKED_STAGE_SOUND_TRIGGER:if(b->kind!=OBJ_MARVEL_SOUND_TRIGGER)return false;break;
        default:return false;
        }
        if(!marvel_original_default_visibility(s,b,&visible,&audible))return false;
    }
    /* Source OnScreenVisibilityChanged has only GameObject2d base
     * implementation; its first predicate is Active, so true source
     * NeedsVisibilityCheck active visit cannot activate a group. */
    if(!b->active)return false;
    out->updated++;out->visible+=visible;out->audible+=audible;return true;
}
bool marvel_level01_full_visibility(MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,
    const MarvelStage01NativeClassBatch*batch,MarvelLevel01ClassBasicOwner*basics,const MarvelLevel01FullVisibilityOps*ops,MarvelLevel01FullVisibilityRecord*out)
{
    if(!s||!s->proof||!k||!k->accepted||!batch||!basics||!ops||!ops->owns_original_full_post_reset||!ops->read_actual_particle||
       !out||out->visited||out->completed||batch->proof!=s->proof||!batch->completed||batch->constructed!=412||batch->initialized!=412||batch->reset!=412||
       s->expected_class_count!=412||s->proof->plan.catalog!=k->catalog||k->catalog->object_count!=417||
       !s->common->class_loading||!gContextLoading||!s->camera_runtime||!s->owns_camera_runtime||
       !s->owns_camera_runtime(s->camera_runtime,s)||!marvel_stage01_source_registry_class_ready(&s->registry)||
       !ops->owns_original_full_post_reset(ops->ctx,s))return false;
    const Scene*scene=s->proof->room.scene;int count=scene->objectCount;size_t physical_index=0;
    if(count<412||count>SCENE_MAX_OBJECTS||scene->levelCount!=412)return false;
    /* Original authored GameObject2dList source order, with five actual
     * static texture carriers restored at their true source ordinals.
     * Then same real native list appended dynamic order. */
    for(size_t i=0;i<417;i++){
        const MarvelStage01TypedActor*a=k->catalog->objects+i;out->last_source_ordinal=i;
        if(a->is_texture){
            if(out->authored_textures>=5||!source_texture(s,k,i,out->textures+out->authored_textures))return false;
            const MarvelLevel01SourceTextureVisibility*v=&out->textures[out->authored_textures++];
            out->updated++;out->visible+=v->visible;out->audible+=v->audible;
        }else{
            if(physical_index>=412||s->proof->joins[physical_index].source_ordinal!=i)return false;
            SceneObject*b=scene->objects[physical_index];const MarvelStage01SourceRegistryRow*r=NULL;
            out->last_physical_index=physical_index;
            if(b!=batch->actors[physical_index]||b!=scene->level[physical_index]||
               !marvel_stage01_source_registry_find_body(&s->registry,b,&r)||!r||r->source!=a||r->external||r->pooled||
               !physical(s,basics,ops,b,r,out))return false;
            out->authored_physical++;physical_index++;
        }out->visited++;
    }
    if(physical_index!=412||out->authored_textures!=5||out->authored_physical!=412)return false;
    for(;physical_index<(size_t)count;physical_index++){
        SceneObject*b=scene->objects[physical_index];const MarvelStage01SourceRegistryRow*r=NULL;out->last_physical_index=physical_index;out->last_source_ordinal=SIZE_MAX;
        if(!marvel_stage01_source_registry_find_body(&s->registry,b,&r)||!r||(!r->external&&!r->pooled)||!b->transient||
           !physical(s,basics,ops,b,r,out))return false;
        out->dynamic++;out->visited++;
    }
    if(scene->objectCount!=count||scene->levelCount!=412||out->visited!=417+out->dynamic||
       out->updated+out->skipped_inactive+out->skipped_source_virtual!=out->visited)return false;
    out->completed=true;return true;
}
