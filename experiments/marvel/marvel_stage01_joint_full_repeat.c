#include "marvel_stage01_joint_full_repeat.h"
#include "marvel_stage01_repeat_common_active.h"
/* Actual Max explicit repeat patch declarations (ABI source owner). */
extern bool marvel_stage01_class_cinematics_begin_repeat(MarvelStage01ClassCinematicBatch*,uint64_t,void*,bool(*)(void*,const MarvelStage01ClassLocalScope*,uint64_t));
extern bool marvel_stage01_class_cinematics_finish_repeat(MarvelStage01ClassCinematicBatch*);
extern bool marvel_stage01_class_cinematic_runtime_verify_complete(MarvelStage01ClassCinematicRuntime*,const MarvelStage01ClassCinematicBatch*,MarvelStage01ClassCinematicCompleteReceipt*);
static bool live(const MarvelStage01JointFullRepeat*o,const MarvelStage01ClassLocalScope*s)
{
 return o&&o->prepared&&!o->failed&&!o->actual.failed&&o->joint&&s&&s->proof&&s->prepared&&!s->failed&&s->reset_active&&
 o->joint->complete_authored&&o->joint->camera.boss.scope==s&&s->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
 !s->proof->room.scene_id&&s->entered_loading&&gContextLoading&&
 o->collision&&o->collision->scope==s&&o->collision->joint==o->joint&&o->collision->completed&&!o->collision->failed;
}
static bool particle_lifetimes(MarvelStage01JointFullRepeat*o,bool again)
{
    size_t uninit=0,recreate=0,reset=0;
    for(size_t i=0;i<10;++i){
        const MarvelParticleFXNative*p=NULL;uint64_t allocation=0,spawn=0,unspawn=0;
        if(i<5){const MarvelStage01NewspaperMember*m=o->actual.newspaper->spawn.members+i;
            p=m->particle;allocation=m->allocation_generation;spawn=m->spawn_visits;unspawn=m->unspawn_visits;
        }else{const MarvelStage01DumpsterMember*m=o->joint->dumpsters.members+i-5;
            p=m->particle;allocation=m->allocation;spawn=m->spawn_visits;unspawn=m->unspawn_visits;
        }
        if(!p||!allocation||!marvel_particle_fx_native_is_live(p)||!p->native.obj.pooled||
           spawn!=unspawn+(!p->native.obj.disposed?1u:0u)||p->instances_released!=p->native.obj.disposed||
           p->uninit_visits!=unspawn+1u||p->recreate_visits!=spawn||p->reset_visits!=spawn||
           p->instance_incarnation!=spawn+1u)return false;
        if(again){if(p!=o->persistent_bodies[i]||allocation!=o->persistent_allocations[i])return false;}
        else{o->persistent_bodies[i]=p;o->persistent_allocations[i]=allocation;}
        for(size_t j=0;j<i;++j)if(p==o->persistent_bodies[j]||allocation==o->persistent_allocations[j])return false;
        uninit+=p->uninit_visits;recreate+=p->recreate_visits;reset+=p->reset_visits;
    }
    if(again){o->repeated_particle_uninits=uninit;o->repeated_particle_recreates=recreate;o->repeated_particle_resets=reset;
       return uninit==15&&recreate==9&&reset==9;}
    o->first_particle_uninits=uninit;o->first_particle_recreates=recreate;o->first_particle_resets=reset;
    return uninit==10&&recreate==5&&reset==5;
}
static bool first(void*u,const MarvelStage01ClassLocalScope*s)
{
 MarvelStage01JointFullRepeat*o=u;size_t n=0,m=0,l=0;
 const MarvelLevel01FullVisibilityRecord*v=o?o->first_visibility:NULL;
 if(!live(o,s)||!v||!v->completed||v->actual_scene!=s->proof->room.scene||v->actual_proof!=s->proof||
    v->registry_generation!=s->registry.generation||v->actual_camera_runtime!=s->camera_runtime||v->authored_physical!=412||v->authored_textures!=5||v->dynamic!=5||
    !o->joint->camera.verified_while_loading||!o->joint->camera.cast_receipt.exact_source_complete||
    o->joint->camera.cast_receipt.controllers!=30||o->joint->camera.cast_receipt.casts!=140||o->joint->camera.cast_receipt.source_reset_visits!=1||
    !o->joint->post_reset_owner||o->joint->post_reset_owner!=o->actual.post||!o->joint->post_reset_owner->receipt.complete||o->joint->post_reset_owner->reset_pass!=1||
    s->common->active_scene_stores!=2||o->collision->hero_bound||o->collision->hero_tick_complete||
    o->collision->bodies.cache.reset_visits!=1||o->collision->logical.cache.reset_visits!=1||
    !marvel_stage01_newspaper_product_verify_spawn(o->actual.newspaper,&n)||n!=1||
    !marvel_stage01_dumpster_scene_verify(&o->joint->dumpsters,&m,&l)||m!=4||l!=4||
    !o->visual->owns_first_visuals(o->visual->ctx,s,v)||!particle_lifetimes(o,false))return false;
 o->first_casts=o->joint->camera.cast_receipt;o->first_visibility_receipt=*v;return true;
}
static bool prefix_owns(void*u,const MarvelStage01RoomOwner*r,uint64_t visit)
{
 MarvelStage01JointFullRepeat*o=u;MarvelStage01ClassLocalScope*s=o?o->actual.scope:NULL;
 return live(o,s)&&r==&s->proof->room&&visit==2&&o->actual.phase==MARVEL_REPEAT_ENTERED&&
 s->registry.generation==o->actual.old_generation;
}
static bool prefix(void*u,MarvelStage01ClassLocalScope*s)
{
 MarvelStage01JointFullRepeat*o=u;
 return live(o,s)&&marvel_stage01_product_common_repeat_reset_active(s->common,&s->proof->room,2,o,prefix_owns)&&s->common->active_scene_stores==3;
}
static bool clear(void*u,const MarvelStage01SourceRegistry*r,uint64_t g)
{MarvelStage01JointFullRepeat*o=u;return o&&live(o,o->actual.scope)&&o->actual.phase==MARVEL_REPEAT_REGISTRY&&
 r==&o->actual.scope->registry&&o->visual->clear_overlay_registry(o->visual->ctx,r,g);}
static bool set_overlay(void*u,const MarvelStage01SourceRegistry*r,size_t i,uint64_t g)
{MarvelStage01JointFullRepeat*o=u;return o&&live(o,o->actual.scope)&&o->actual.phase==MARVEL_REPEAT_REGISTRY&&
 r==&o->actual.scope->registry&&o->visual->set_overlay_scene(o->visual->ctx,r,i,g);}
static bool same_scene(void*u,MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{MarvelStage01JointFullRepeat*o=u;return live(o,o->actual.scope)&&marvel_stage01_repeat_registry_authored_set_same_scene(&o->actual.registry,r,v);}
static bool owns_set(void*u,const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{MarvelStage01JointFullRepeat*o=u;return live(o,o->actual.scope)&&marvel_stage01_repeat_registry_authored_owns_set_scene(&o->actual.registry,r,v);}
static bool begin(void*u,MarvelStage01ClassLocalScope*s,uint64_t visit)
{
 MarvelStage01JointFullRepeat*o=u;MarvelStage01JointCameraCinematicScope*c=o?&o->joint->camera:NULL;
 if(!live(o,s)||visit!=2||o->actual_owners_begun||!marvel_stage01_class_repeat_owns_reset(&o->actual,s,visit)||
    !marvel_stage01_class_cinematics_begin_repeat(&c->cinematics,2,&o->actual,marvel_stage01_class_repeat_owns_reset)||
    !marvel_stage01_class_camera_begin_repeat(&c->camera.camera,s,&o->actual,marvel_stage01_class_repeat_owns_reset)||
    !o->visual->begin_visual_repeat(o->visual->ctx,s,&o->actual))return false;
 o->actual_owners_begun=true;return true;
}
static bool texture(void*u,MarvelStage01ClassLocalScope*s,size_t i)
{MarvelStage01JointFullRepeat*o=u;return live(o,s)&&o->actual_owners_begun&&o->visual->texture_reset(o->visual->ctx,s,i);}
static bool overlay(void*u,MarvelStage01ClassLocalScope*s,size_t i)
{MarvelStage01JointFullRepeat*o=u;return live(o,s)&&o->actual_owners_begun&&o->visual->overlay_reset(o->visual->ctx,s,i);}
static void finish_progress(MarvelStage01JointFullRepeat*o,uint32_t stage)
{if(o&&o->actual.progress)*o->actual.progress=0x80000000u|stage;}
static bool finish(void*u,MarvelStage01ClassLocalScope*s,uint64_t visit)
{
 size_t newspaper=0,dumpster=0,links=0;
 MarvelStage01JointFullRepeat*o=u;MarvelStage01JointCameraCinematicScope*c=o?&o->joint->camera:NULL;
 finish_progress(o,1);
 if(!live(o,s)||visit!=2||!o->actual_owners_begun||o->actual_owners_finished||!marvel_stage01_class_repeat_owns_reset(&o->actual,s,visit))return false;
 finish_progress(o,2);
 if(!marvel_stage01_class_cinematics_finish_repeat(&c->cinematics))return false;
 finish_progress(o,3);
 if(!marvel_stage01_class_cinematic_runtime_verify_complete(&c->runtime,&c->cinematics,&o->second_casts)){
    finish_progress(o,0x30000u|((uint32_t)o->second_casts.failed_check&0xffffu));return false;}
 finish_progress(o,4);
 if(!o->second_casts.exact_source_complete||o->second_casts.controllers!=30||o->second_casts.casts!=140||o->second_casts.source_reset_visits!=2)return false;
 finish_progress(o,5);
 if(c->camera.camera.camera.productResetCount!=2||c->camera.starting_permission_visits!=2)return false;
 finish_progress(o,6);
 if(!marvel_stage01_class_camera_runtime_verify_reset(&c->camera,s->proof,&c->camera.camera.camera.obj))return false;
 finish_progress(o,7);
 if(!o->visual->finish_visual_repeat(o->visual->ctx,s))return false;
 finish_progress(o,8);
 if(!marvel_stage01_newspaper_product_verify_repeat_detached(o->actual.newspaper,o->actual.progress))return false;
 finish_progress(o,9);
 if(!marvel_stage01_dumpster_scene_verify(&o->joint->dumpsters,&dumpster,&links)||dumpster!=4||links!=4)return false;
 finish_progress(o,10);
 if(s->registry.count!=421||s->proof->room.scene->objectCount!=416)return false;
 finish_progress(o,11);
 if(!particle_lifetimes(o,true))return false;
 o->repeated_dynamic_members=newspaper+dumpster;o->repeated_dynamic_links=newspaper+links;
 c->cast_receipt=o->second_casts;o->actual_owners_finished=true;finish_progress(o,12);return true;
}
static bool pp(void*u,MarvelStage01ClassLocalScope*s,size_t i,const SceneObject*b)
{MarvelStage01JointFullRepeat*o=u;return live(o,s)&&o->actual_owners_finished&&o->visual->record_inherited_postreset(o->visual->ctx,s,i,b);}
static bool overlay_pp(void*u,MarvelStage01ClassLocalScope*s,size_t i)
{MarvelStage01JointFullRepeat*o=u;return live(o,s)&&o->actual_owners_finished&&o->visual->overlay_postreset(o->visual->ctx,s,i);}
static bool visibility(void*u,MarvelStage01ClassLocalScope*s,size_t*n)
{MarvelStage01JointFullRepeat*o=u;return live(o,s)&&o->actual_owners_finished&&o->visual->run_visibility(o->visual->ctx,s,n);}
static bool owns_collision(void*u,const MarvelStage01ClassLocalScope*s,uint64_t visit)
{
 MarvelStage01JointFullRepeat*o=u;
 return live(o,s)&&visit==2&&o->actual.phase==MARVEL_REPEAT_COLLISION&&o->actual.visibility_visits>=419&&
 o->actual.post&&o->actual.post->receipt.complete&&o->actual.post->reset_pass==2;
}
static bool collision(void*u,MarvelStage01ClassLocalScope*s,uint64_t*n)
{
 MarvelStage01JointFullRepeat*o=u;
 return owns_collision(o,s,2)&&marvel_stage01_class_collision_repeat_reset(o->collision,s,2,o,owns_collision,n);
}
bool marvel_stage01_joint_full_repeat_run(MarvelStage01JointFullRepeat*o,MarvelStage01ClassLocalScope*s,
 MarvelStage01NativeClassBatch*b,MarvelStage01JointRoomScope*j,MarvelStage01FullPostResetOwner*p,MarvelStage01NewspaperProductOwner*n,
 MarvelStage01ClassCollisionSession*c,const MarvelLevel01FullVisibilityRecord*v,const MarvelStage01JointRepeatVisualOps*w,
 MarvelStage01SourceRegistryRow*scratch,size_t cap)
{
 if(!o||o->prepared||!s||!j||!p||!n||!c||!v||!w||!w->ctx||!w->owns_first_visuals||!w->clear_overlay_registry||
    !w->set_overlay_scene||!w->begin_visual_repeat||!w->texture_reset||!w->overlay_reset||!w->finish_visual_repeat||
    !w->record_inherited_postreset||!w->overlay_postreset||!w->run_visibility)return false;
 o->joint=j;o->collision=c;o->first_visibility=v;o->visual=w;o->prepared=true;
 o->ops=(MarvelStage01ClassRepeatOps){o,first,prefix,clear,set_overlay,same_scene,owns_set,begin,texture,overlay,finish,pp,overlay_pp,visibility,collision};
 if(!marvel_stage01_class_repeat_run(&o->actual,s,b,j,p,n,&o->ops,scratch,cap)){
    o->failed=true;return false;
 }
 o->completed=o->actual.complete&&o->actual_owners_finished&&c->repeat_reset_complete;
 return o->completed;
}
