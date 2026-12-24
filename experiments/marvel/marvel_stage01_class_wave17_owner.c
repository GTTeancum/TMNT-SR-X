#include "marvel_stage01_class_wave17_owner.h"
static bool fail(MarvelStage01ClassWave17Owner*o){if(o)o->failed=true;return false;}
static bool live(MarvelStage01ClassWave17Owner*o,MarvelCommonContext*out)
{
    if(!o||!o->prepared||o->failed||!o->scope||!o->scope->reset_active||!o->scope->entered_loading||
       !o->eager||!o->eager->prepared||o->eager->failed||!o->blocks||!o->blocks->prepared||o->blocks->failed||
       !o->cinematics||o->cinematics->scope!=o->scope||!o->hero_inputs||o->hero_inputs->failed||!o->hero_inputs->prepared)return false;
    const MarvelStage01ClassAdmissionProof*p=o->scope->proof;
    SceneObject*body=NULL;
    return p&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&!p->room.scene_id&&
       marvel_scene_identity_resolve(&p->room.identities,o->member,&body)&&body==o->block&&
       marvel_stage01_product_common_read_context(o->scope->common,out)&&out->active_scene==p->room.scene&&
       !out->editor&&!out->network_connected&&out->room_generation==p->room.room_generation;
}
static bool engine(void*u,int*w,int*h)
{
    MarvelStage01ClassWave17Owner*o=u;MarvelCommonContext c;
    if(!w||!h||!live(o,&c))return false;
    const float x=o->scope->common->common.settings.engine_typed.logical_resolution[0],
      y=o->scope->common->common.settings.engine_typed.logical_resolution[1];
    if(x!=480.f||y!=270.f)return false;*w=(int)x;*h=(int)y;return true;
}
static bool difficulty(void*u,size_t*n,int*max,bool*custom,int32_t*value)
{
    MarvelStage01ClassWave17Owner*o=u;MarvelCommonContext ctx;
    if(!n||!max||!custom||!value||!live(o,&ctx))return false;
    const MarvelHeroClassInputs*i=o->hero_inputs;const MarvelSourcePlayerManager*p=&i->players;
    if(i->source_generation!=o->scope->common->source_generation||!p->id||p->id!=i->player_manager||p->failed||
       p->catalog!=&i->catalog||p->ops!=&i->player_ops||!p->ops->owns_catalog||
       !p->ops->owns_catalog(p->ops->ctx,p->catalog)||p->count>4)return false;
    /* Actual same authorized local class proof has no user joins:
     * source PlayerManager ctor list, not native Scene.players. */
    if(p->count||p->last_join)return false;
    bool active;
    if(!marvel_source_class_context_custom_active(&o->eager->context,10,&active)||active)return false;
    *n=p->count;*max=o->scope->common->common.settings.engine_typed.max_players;
    *custom=active;*value=0; /* unread original profile on inactive branch */
    return *max==4;
}
static bool authority(void*u,const SceneObject*b,bool*out)
{
    MarvelStage01ClassWave17Owner*o=u;MarvelCommonContext x;
    if(!out||!live(o,&x)||b!=o->block||b->kind!=OBJ_CAMBLOCK)return false;
    /* Base GameObject2d.Role=0 and CamBlock has no override; original
     * HasAuthority true under the real disconnected source context. */
    *out=true;return true;
}
static bool actor(MarvelStage01ClassWave17Owner*o,SceneObject*b,MarvelCookedStageType*type)
{
    MarvelCommonContext x;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!type||!live(o,&x)||!b||!marvel_stage01_source_registry_find_body(&o->scope->registry,b,&r)||
       !r||!r->source||r->external||r->pooled||!b->initialized||b->disposed)return false;
    size_t ordinal=(size_t)(r->source-o->scope->proof->plan.catalog->objects);
    static const size_t allowed[]={30,31,111,192,268,273,293,294,295,296,297,298,334,338,358};
    bool found=false;for(size_t i=0;i<sizeof allowed/sizeof *allowed;++i)if(allowed[i]==ordinal)found=true;
    if(!found)return false;
    *type=r->source->type;return true;
}
static bool active(void*u,SceneObject*b,bool v)
{
    MarvelStage01ClassWave17Owner*o=u;MarvelCookedStageType type;
    if(v||!actor(o,b,&type))return false;
    bool ok=type==MARVEL_COOKED_STAGE_ENEMY?marvel_stage01_eager_wave_enemy_set_active(o->eager,o->scope->proof,b,v):
       type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER?marvel_stage01_class_cinematic_set_active(o->cinematics,b,v):false;
    if(!ok||b->active!=v)return false;
    ++o->active_writes;return true;
}
static bool send(void*u,SceneObject*from,SceneObject*to,int32_t id)
{
    MarvelStage01ClassWave17Owner*o=u;MarvelCookedStageType type;
    if(id!=35||from!=o->block||!actor(o,to,&type))return false;
    if(type==MARVEL_COOKED_STAGE_ENEMY){
      if(!marvel_stage01_eager_wave_enemy_message35(o->eager,o->scope->proof,from,to))return false;
      ++o->enemy_messages;
    }else if(type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER){
      if(!marvel_stage01_class_cinematic_message35(o->cinematics,to,id))return false;
      ++o->cinematic_messages;
    }else return false;
    ++o->message_visits;return true;
}
bool marvel_stage01_class_wave17_prepare(MarvelStage01ClassWave17Owner*o,MarvelStage01ClassLocalScope*s,MarvelStage01ClassCamBlocks*b,MarvelStage01EagerSession*e,MarvelStage01ClassCinematicBatch*c,MarvelHeroClassInputs*i)
{
    if(!o||o->prepared||!s||!s->prepared||!s->reset_active||!b||b->proof!=s->proof||b->registry!=&s->registry||
      !e||e->registry!=&s->registry||!c||c->scope!=s||!i||!i->prepared)return false;
    const MarvelStage01TypedActor*a=s->proof->plan.catalog->objects+17;
    if(a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||!marvel_cooked_string_equals(a->common.name,"CamBlock_02"))return false;
    SceneObject*body=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_read(&s->registry,a->common.id,&body)||!body||body->kind!=OBJ_CAMBLOCK||
       !marvel_stage01_source_registry_find_body(&s->registry,body,&r)||!r||r->source!=a)return false;
    *o=(MarvelStage01ClassWave17Owner){.scope=s,.blocks=b,.eager=e,.cinematics=c,.hero_inputs=i,
       .block=body,.member=r->member_id,.prepared=true};
    MarvelCommonContext context;MarvelStage01ClassCamBlockClosure proof;
    if(!live(o,&context)||!marvel_stage01_class_camblock_post_reset_closure(b,body,&proof)||
       !proof.complete||proof.waves!=11||proof.end_blocks||proof.member_occurrences!=16||proof.unique_members!=15)return fail(o);
    size_t n;int max;bool custom;int32_t value;
    if(!difficulty(o,&n,&max,&custom,&value))return fail(o);
    o->ops=(MarvelStage01ClassCamBlockOps){o,engine,difficulty,authority,active,send};
    return true;
}
bool marvel_stage01_class_wave17_post_reset(MarvelStage01ClassWave17Owner*o)
{
    MarvelCommonContext context;
    if(!live(o,&context)||o->done||o->message_visits||o->active_writes)return fail(o);
    const MarvelStage01ClassCamBlockOps*old=o->blocks->ops;
    o->blocks->ops=&o->ops;
    bool ok=marvel_stage01_class_camblock_post_reset(o->blocks,o->block);
    o->blocks->ops=old;
    if(!ok||o->message_visits!=16||o->active_writes!=16||o->enemy_messages+o->cinematic_messages!=16)return fail(o);
    o->done=true;return true;
}
