#include "marvel_stage01_full_post_reset.h"
#include "marvel_stage01_eager_batch_adapter.h"
#include <string.h>
static bool fail(MarvelStage01FullPostResetOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01FullPostResetOwner*o,MarvelCommonContext*out)
{
    MarvelStage01JointRoomScope*r=o?o->room:NULL;
    MarvelStage01ClassLocalScope*s=r?r->camera.boss.scope:NULL;
    return o&&o->prepared&&!o->failed&&r&&r->complete_authored&&r->prepared&&s&&s->prepared&&!s->failed&&s->reset_active&&
       s->entered_loading&&gContextLoading&&s->proof->constructed==412&&s->proof->initialized==412&&
       marvel_stage01_source_registry_active_scene(&s->registry,s->proof->room.scene)&&marvel_stage01_product_common_read_context(s->common,out)&&
       out->active_scene==s->proof->room.scene&&!out->editor&&!out->network_connected&&out->room_generation==s->proof->room.room_generation;
}
static void progress(MarvelStage01FullPostResetOwner*o,unsigned stage,size_t ordinal)
{if(o&&o->progress)*o->progress=(stage<<16)|(uint32_t)(ordinal+1);}
static bool actual_actor(MarvelStage01FullPostResetOwner*o,const SceneObject*b,const MarvelStage01SourceRegistryRow**out)
{
    MarvelCommonContext c;MarvelStage01ClassLocalScope*s=o&&o->room?o->room->camera.boss.scope:NULL;
    return out&&b&&live(o,&c)&&s&&b->initialized&&!b->disposed&&!b->pooled&&!b->transient&&
       marvel_stage01_source_registry_find_body(&s->registry,b,out)&&(*out)->source&&!(*out)->external&&!(*out)->pooled&&!(*out)->pending;
}
static MarvelStage01LiveCharacter*character(MarvelStage01FullPostResetOwner*o,SceneObject*b)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!actual_actor(o,b,&r)||(b->kind!=OBJ_ENEMY&&b->kind!=OBJ_BREAKABLE))return NULL;
    MarvelStage01EagerSession*e=&o->room->camera.boss.eager;
    for(size_t i=0;i<e->factory.character_count;++i){
      MarvelStage01LiveCharacter*a=e->factory.characters+i;
      if(&a->native.common.obj!=b)continue;
      if(a->source!=r->source||a->native_row!=r->native_row||!a->reset_done||a->failed||
         !marvel_stage01_live_character_matches(a,b))return NULL;
      return a;
    }
    return NULL;
}
static bool difficulty(void*u,size_t*n,int*max,bool*custom,int32_t*value)
{
    MarvelStage01FullPostResetOwner*o=u;MarvelCommonContext c;
    if(!n||!max||!custom||!value||!live(o,&c))return false;
    MarvelStage01JointBossScope*b=&o->room->camera.boss;bool active=true;
    if(!b->players.prepared||b->players.scope!=b->scope||
       !marvel_source_players_class_empty(&b->players.manager,b->scope->token,&b->players)||
       !marvel_source_class_context_custom_active(&b->eager.context,10,&active)||active)return false;
    *n=b->players.manager.count;*max=b->scope->common->common.settings.engine_typed.max_players;*custom=active;*value=0;
    /* Original local CLR source GameInfo mode0; no selected player,
     * source PlayerManager constructor actual empty list. */
    return *n==0&&*max==4;
}
static bool engine(void*u,int*w,int*h)
{
    MarvelStage01FullPostResetOwner*o=u;MarvelCommonContext c;
    if(!w||!h||!live(o,&c))return false;
    const MarvelCookedBootEngineSettings*e=&o->room->camera.boss.scope->common->common.settings.engine_typed;
    if(e->logical_resolution[0]!=480.f||e->logical_resolution[1]!=270.f)return false;*w=480;*h=270;return true;
}
static bool authority(void*u,const SceneObject*b,bool*out)
{
    MarvelStage01FullPostResetOwner*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!out||b!=o->current_block||b->kind!=OBJ_CAMBLOCK||!actual_actor(o,b,&r)||r->source->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK)return false;
    /* Original CameraBlockTrigger.Role returns host1 (even offline);
     * actual disconnected source PacketManager.IsHost true, so source
     * HasAuthority true. No network send in this PostReset phase. */
    *out=true;return true;
}
/* Source PostReset is reverse saveable order, not a topological wave
 * order. Some real CameraBlockTrigger groups contain authored Enemy/
 * Shield members at EARLIER source ordinals whose own PostReset has
 * not yet been called. All physical virtual Reset visits completed
 * before the reverse source PostReset pass begins. Require that exact
 * current source order, not premature subtype PostReset. */
static bool character_wave_visit(const MarvelStage01FullPostResetOwner*o,const MarvelStage01LiveCharacter*a)
{
    return o&&a&&a->join&&a->reset_done&&a->join->source_ordinal!=o->receipt.source_ordinal&&
        a->post_reset_done==(a->join->source_ordinal>o->receipt.source_ordinal);
}
static bool active(void*u,SceneObject*b,bool v)
{
    MarvelStage01FullPostResetOwner*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(v||!actual_actor(o,b,&r))return false;
    if(r->source->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER){
      if(!marvel_stage01_class_cinematic_set_active(&o->room->camera.cinematics,b,v))return false;
    }else{
      MarvelStage01LiveCharacter*a=character(o,b);
      if(!character_wave_visit(o,a)||!marvel_stage01_common_actor_set_active(&a->base,v))return false;
    }
    if(b->active!=v)return false;++o->receipt.active_writes;return true;
}
static bool message(void*u,SceneObject*from,SceneObject*to,int32_t id)
{
    MarvelStage01FullPostResetOwner*o=u;const MarvelStage01SourceRegistryRow*r=NULL,*sender=NULL;
    if(id!=35||from!=o->current_block||!actual_actor(o,from,&sender)||sender->source->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||
       !actual_actor(o,to,&r))return false;
    switch(r->source->type){
    case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:
      if(!marvel_stage01_class_cinematic_message35(&o->room->camera.cinematics,to,id))return false;
      ++o->receipt.cinematic_messages;break;
    case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_BEETLE:{
      MarvelStage01LiveCharacter*a=character(o,to);if(!character_wave_visit(o,a))return false;
      /* Exact source Enemy/Character/Rusher/Shield/Boss/Beetle chain
       * has no message35 handler; direct initialized receiver no-op. */
      ++o->receipt.enemy_messages;break;}
    case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:{
      MarvelStage01LiveCharacter*a=character(o,to);if(!character_wave_visit(o,a))return false;
      /* Exact Breakable.ProcessMessage # source only 11/36 after base
       * Character; CubeBreakable inherits. Message35 is actual no-op. */
      ++o->receipt.breakable_messages;break;}
    default:return false;}
    ++o->receipt.message_visits;return true;
}
static bool actual_character_post(MarvelStage01FullPostResetOwner*o,SceneObject*b,const MarvelStage01TypedActor*t)
{
    MarvelStage01LiveCharacter*a=character(o,b);
    if(!a||a->source!=t||a->post_reset_done||!b->vt||!b->vt->postReset)return false;
    MarvelStage01EagerSession*e=&o->room->camera.boss.eager;
    const bool br=t->type==MARVEL_COOKED_STAGE_BREAKABLE||t->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE;
    if(!br&&t->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER){
      MarvelStage01EnemyInitialState state;
      if(!marvel_stage01_enemy_initial_state_source(a->room->plan->catalog,a->join->source_ordinal,&state)||state.source_initial_state==7)return false;
    }
    b->vt->postReset(b,a->scene);
    if(!a->post_reset_done||a->failed)return false;
    if(br){
      MarvelStage01BreakableEagerRuntime*r=&o->room->remaining.breakable;bool found=false;
      for(size_t i=0;i<r->count;++i)if(r->rows[i].source&&r->rows[i].source->actor==a){
        if(found||!r->rows[i].initialized||!r->rows[i].reset||!r->rows[i].post_reset)return false;found=true;}
      if(!found)return false;++o->receipt.breakables;
    }else{
      bool found=false;
      for(size_t i=0;i<e->post_reset.capacity;++i){const MarvelStage01EnemyPostResetEntry*r=e->post_reset.entries+i;
         if(r->actor==a){if(found||!r->allocation_generation||!r->set_state_complete||a->native.common.state!=r->source.source_initial_state)return false;found=true;}}
      if(!found)return false;++o->receipt.enemies;
      if(t->type==MARVEL_COOKED_STAGE_BEETLE)++o->receipt.bosses;
    }
    ++o->receipt.characters;return true;
}
static bool group_expected(MarvelStage01FullPostResetOwner*o,const CamBlock*b,size_t*messages,size_t*write_count)
{
    const MarvelStage01TypedCatalog*c=o->room->camera.boss.scope->proof->plan.catalog;
    MarvelStage01SourceRegistry*r=&o->room->camera.boss.scope->registry;
    size_t msg=0,writes=0;
    if(b->data->endBlockCount||b->data->waveCount<0||b->data->waveCount>CAMBLOCK_MAX_WAVES)return false;
    for(int i=0;i<b->data->waveCount;++i){
      const LvlWave*v=b->waves+i;bool disabled=v->startActive&&!(v->availableDifficulty&1);
      if(disabled){bool duplicate=false;for(int j=0;j<b->data->waveCount;++j)if(j!=i&&b->waves[j].group==v->group)duplicate=true;if(duplicate)continue;}
      if(v->group<0||(size_t)v->group>=c->group_count)return false;
      const MarvelStage01TypedGroup*g=c->groups+v->group;
      if(g->first_member>c->member_count||g->member_count>c->member_count-g->first_member)return false;
      for(size_t j=0;j<g->member_count;++j){SceneObject*a=NULL;
        if(!marvel_stage01_source_registry_read(r,c->members[g->first_member+j],&a)||!a)return false;
        bool effective=a->kind==OBJ_BREAKABLE?a->startActive:(v->startActive&&!disabled&&!b->debugDisabled);
        ++msg;if(!effective)++writes;
      }
    }
    *messages=msg;*write_count=writes;return true;
}
static bool block_post(MarvelStage01FullPostResetOwner*o,SceneObject*b,size_t ordinal)
{
    MarvelStage01ClassCamBlocks*blocks=&o->room->camera.blocks;MarvelStage01ClassCamBlockClosure closure;
    if(!marvel_stage01_class_camblock_post_reset_closure(blocks,b,&closure)||!closure.complete||closure.end_blocks)return false;
    const CamBlock*body=(const CamBlock*)b;size_t msg,writes;
    if(!group_expected(o,body,&msg,&writes))return false;
    size_t old_msg=o->receipt.message_visits,old_writes=o->receipt.active_writes;
    o->receipt.last_block_source=ordinal;o->current_block=b;const MarvelStage01ClassCamBlockOps*previous=blocks->ops;blocks->ops=&o->wave_ops;
    bool ok=marvel_stage01_class_camblock_post_reset(blocks,b);blocks->ops=previous;o->current_block=NULL;
    if(!ok||o->receipt.message_visits-old_msg!=msg||o->receipt.active_writes-old_writes!=writes)return false;
    o->receipt.expected_messages+=msg;o->receipt.expected_active_writes+=writes;
    o->receipt.waves+=closure.waves;o->receipt.group_member_occurrences+=closure.member_occurrences;++o->receipt.camblocks;return true;
}
bool marvel_stage01_full_post_reset_run(MarvelStage01FullPostResetOwner*o,MarvelStage01ClassLocalScope*s)
{
    MarvelCommonContext c;
    if(!o||o->running||o->receipt.complete||!live(o,&c)||s!=o->room->camera.boss.scope||!o->room->camera.verified_while_loading||
       !o->room->camera.boss.finished||!o->room->camera.cast_receipt.exact_source_complete||
       !marvel_stage01_source_registry_class_ready(&s->registry))return fail(o);
    o->running=true;
    const MarvelStage01TypedCatalog*catalog=s->proof->plan.catalog;
    if(catalog->object_count!=417)return fail(o);
    /* Original GameObjectLayer.Reset # method re-enumerates list in
     * reverse and invokes virtual PostReset only for Saveable. Source
     * GameObjectData constructor Saveable defaults true for serialized
     * authored rows. Dynamic non-saveable pool bodies are not repeated
     * (their source SpawnObject already visited PostReset). */
    for(size_t i=catalog->object_count;i-->0;){
      const MarvelStage01TypedActor*a=catalog->objects+i;const MarvelStage01SourceRegistryRow*r=NULL;SceneObject*b=NULL;
      o->receipt.source_ordinal=i;progress(o,1,i);
      if(a->is_texture){
        for(size_t k=0;k<s->registry.count;++k)if(s->registry.rows[k].source==a){if(r)return fail(o);r=s->registry.rows+k;}
        if(!r||!r->texture||r->body||r->member_id||!s->registry.owns_static_texture(s->registry.texture_ctx,s->registry.room,i,a))return fail(o);
        /* Actual Texture source inherits GameObject2d literal empty. */
        ++o->receipt.texture_visits;continue;
      }
      if(!marvel_stage01_source_registry_read(&s->registry,a->common.id,&b)||!actual_actor(o,b,&r)||r->source!=a)return fail(o);
      switch(a->type){
      case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_BEETLE:
      case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
        progress(o,2,i);if(!actual_character_post(o,b,a))return fail(o);break;
      case MARVEL_COOKED_STAGE_CAMERA_BLOCK:
        progress(o,3,i);if(!block_post(o,b,i))return fail(o);break;
      case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:case MARVEL_COOKED_STAGE_WAYPOINTS:
      case MARVEL_COOKED_STAGE_CUTSCENE_NODE:case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:
      case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW:case MARVEL_COOKED_STAGE_CURVE:
      case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:
      case MARVEL_COOKED_STAGE_SOUND_TRIGGER:case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:case MARVEL_COOKED_STAGE_PARTICLE_FX:
      case MARVEL_COOKED_STAGE_ROOM_EXIT:
        /* Original managed method inventory: no source PostReset
         * override in any of these concrete class or base chains.
         * GameObject2d.PostReset literal ret. No stock TMNT VT substitute. */
        ++o->receipt.inherited_empty;break;
      default:return fail(o);}
      ++o->receipt.physical_visits;
    }
    progress(o,4,0);
    o->receipt.camera_queue_preserved=marvel_stage01_class_camera_runtime_hero_ops(&o->room->camera.camera)!=NULL;
    if(!o->receipt.camera_queue_preserved||!marvel_stage01_source_registry_class_ready(&s->registry)||o->receipt.physical_visits!=412||o->receipt.texture_visits!=5||
       o->receipt.characters!=224||o->receipt.enemies!=211||o->receipt.bosses!=1||o->receipt.breakables!=13||
       o->receipt.camblocks!=16||o->receipt.waves!=175||o->receipt.inherited_empty!=172||
       o->receipt.expected_messages!=o->receipt.message_visits||o->receipt.expected_active_writes!=o->receipt.active_writes||
       o->receipt.enemy_messages+o->receipt.breakable_messages+o->receipt.cinematic_messages!=o->receipt.message_visits)return fail(o);
    o->running=false;o->receipt.complete=true;return true;
}
static bool post_scope(void*u,MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointRoomScope*r=u;MarvelStage01FullPostResetOwner*o=r?r->post_reset_owner:NULL;
    if(!o||!o->prepared||o->room!=r||!o->verify_original_reset||!o->verify_original_reset(&r->camera,s))return fail(o);
    return marvel_stage01_full_post_reset_run(o,s);
}
bool marvel_stage01_joint_room_enable_post_reset(MarvelStage01JointRoomScope*r,MarvelStage01FullPostResetOwner*o)
{
    if(!r||!r->prepared||!r->complete_authored||r->post_reset_owner||r->camera.boss.scope||!o||o->prepared||!r->camera.joint.post_reset_actual_classes)return false;
    o->room=r;o->verify_original_reset=r->camera.joint.post_reset_actual_classes;
    o->wave_ops=(MarvelStage01ClassCamBlockOps){o,engine,difficulty,authority,active,message};
    r->post_reset_owner=o;r->camera.joint.post_reset_actual_classes=post_scope;o->prepared=true;return true;
}

static bool owns_full_post(void*u,const MarvelStage01ClassLocalScope*s)
{
    MarvelStage01JointRoomScope*r=u;MarvelStage01FullPostResetOwner*o=r?r->post_reset_owner:NULL;MarvelCommonContext c;
    return o&&o->room==r&&o->receipt.complete&&!o->running&&live(o,&c)&&r->camera.boss.scope==s&&marvel_stage01_source_registry_class_ready(&s->registry);
}
/* Read-only source body lease after original Loading restore. This
 * cannot authorize source PostReset/visibility mutation (owns_full_post
 * remains the Loading-gated actual source visit). Actual same native
 * source identity and full reverse PostReset receipt remain required. */
static bool owns_full_post_readonly(const MarvelStage01JointRoomScope*r,const MarvelStage01ClassLocalScope*s)
{
    const MarvelStage01FullPostResetOwner*o=r?r->post_reset_owner:NULL;MarvelCommonContext c;
    return o&&o->prepared&&!o->failed&&!o->running&&o->room==r&&o->receipt.complete&&
       r->prepared&&r->complete_authored&&s&&s==r->camera.boss.scope&&s->prepared&&!s->failed&&s->reset_active&&
       s->proof&&s->proof->constructed==412&&s->proof->initialized==412&&s->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
       marvel_stage01_product_common_read_context(s->common,&c)&&!c.editor&&!c.network_connected&&
       c.active_scene==s->proof->room.scene&&c.room_generation==s->proof->room.room_generation&&
       marvel_stage01_source_registry_class_ready(&s->registry);
}
static bool read_dynamic_pfx(void*u,const SceneObject*b,const MarvelParticleFXNative**out)
{
    MarvelStage01JointRoomScope*r=u;const MarvelStage01ClassLocalScope*s=r?r->camera.boss.scope:NULL;
    if(!out||!s||!owns_full_post_readonly(r,s)||!b||b->kind!=OBJ_PARTICLEFX)return false;
    const MarvelStage01DumpsterSceneOwner*owners[]={&r->dumpsters,&r->cube_sparks};
    for(size_t k=0;k<2;++k)for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;++i){
      const MarvelStage01DumpsterMember*m=owners[k]->members+i;
      if(m->particle&&b==&m->particle->native.obj){
        if(!m->complete||!m->member||!m->allocation||!marvel_stage01_loose_scene_live(&m->attachment)||!marvel_loose_particle_pool_owns_member(&owners[k]->pool,m->particle))return false;
        *out=m->particle;return true;}}
    return false;
}
bool marvel_stage01_joint_room_enable_visibility(MarvelStage01JointRoomScope*r)
{
    if(!r||!r->prepared||!r->complete_authored||!r->post_reset_owner||r->camera.boss.scope||r->camera.joint.run_original_layer_visibility)return false;
    r->camera.joint.owns_original_full_post_reset=owns_full_post;
    r->camera.joint.read_actual_dynamic_particle=read_dynamic_pfx;
    r->camera.joint.run_original_layer_visibility=true;return true;
}
