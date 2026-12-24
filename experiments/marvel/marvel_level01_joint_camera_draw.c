#include "marvel_level01_joint_camera_draw.h"
#include "marvel_level01_joint_eager_draw.h"
#include "marvel_stage01_class_scope_cutscene_query.h"
bool marvel_level01_joint_camera_collect(void*u,const MarvelStage01ClassLocalScope*s,const SceneObject*m,StageActor*out,size_t cap,size_t*written)
{
    MarvelStage01JointCameraCinematicScope*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!o||!o->finished||o->failed||s!=o->boss.scope||!m||!written||!m->initialized||!m->active||m->disposed||
       !marvel_stage01_source_registry_class_ready(&s->registry)||
       !marvel_stage01_source_registry_find_body(&s->registry,m,&r)||!r||!r->source||r->external||r->pooled||r->pending)return false;
    *written=0;
    if(m->kind==OBJ_ENEMY)return marvel_level01_class_character_draw_row(s,&o->boss.eager,&o->boss.boss,m,out,cap,written,o->joint.extra_draw_progress);
    if(m->kind==OBJ_CAMBLOCK)return r->source->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK&&
        marvel_stage01_class_camblocks_verify_reset(&o->blocks,s->proof,m);
    /* BeatEmUpCamera.Render -> GameObject2d.Render (empty); original
     * GameCamera2d.RenderHUD/Fader remains a separate actual pass. */
    if(m->kind==OBJ_CAMERA)return r->source->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA&&
        marvel_stage01_class_camera_runtime_verify_reset(&o->camera,s->proof,m);
    if(m->kind!=OBJ_CUTSCENE||r->source->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER)return false;
#ifdef TMNX_MARVEL_CLASS_COMPLETE_CUTSCENE_QUERY
    bool playing=true;
    if(!marvel_stage01_class_cinematic_runtime_read_playing(&o->runtime,&o->cinematics,m,r->member_id,&playing)||playing)return false;
    /* Idle source state does not draw an authored Cutscene, and source
     * ColorFadeFX.Render only draws when state!=0 and alpha nonzero. */
    for(size_t i=0;i<30;i++){const MarvelStage01ClassCinematicEntry*e=&o->cinematics.entries[i];
      if(&e->controller.proxy.obj==m){const MarvelStage01ClassCinematicRunState*q=&o->runtime.states[i];
        return q->entry==e&&q->bound&&!q->failed&&q->fade.state==0&&!q->fade.force_intensity&&
            q->fade.timer==0&&q->fade.duration==0;}}
#endif
    return false;
}
bool marvel_level01_joint_camera_draw_enable(MarvelStage01JointCameraCinematicScope*o,bool present_raw)
{
    if(!o||!o->prepared||o->failed||o->finished||o->boss.scope||o->joint.ctx!=o||
       !o->joint.lifecycle_only||o->joint.collect_actual_extra_draw||!o->joint.prepare_actual_renderer)return false;
    o->joint.collect_actual_extra_draw=marvel_level01_joint_camera_collect;o->joint.lifecycle_only=false;
    o->joint.draw_actual_camera_world=true;o->joint.present_actual_camera_raw=present_raw;return true;
}
