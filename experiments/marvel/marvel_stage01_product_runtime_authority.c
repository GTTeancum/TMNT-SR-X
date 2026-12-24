#include "marvel_stage01_product_runtime_authority.h"
#include <string.h>
static bool fail(MarvelStage01ProductRuntimeAuthority*o){if(o)o->failed=true;return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool resident(MarvelStage01ProductRuntimeAuthority*o,MarvelCookedBytes key)
{
    const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(o->animations,key);
    return a&&a->source_generation==o->generation&&marvel_retained_anim_owns(o->animations,a);
}
static bool actual_pool_owner(const MarvelStage01ProductRuntimeAuthority*o)
{
    if(!o->pools||!o->pools->prepared||!o->pools->dictionary.initialized||o->pools->dictionary.failed||
       o->pools->dictionary.source_generation!=o->generation||o->pools->particle!=o->particles||
       !o->pools->ordinary||marvel_attack_fx_runtime_attack_owner(o->pools->ordinary)!=o->attack||!o->pools->dictionary.count)return false;
    for(size_t i=0;i<o->pools->dictionary.count;++i){
        const MarvelOriginalGlobalPoolEntry*e=o->pools->dictionary.entries+i;
        if(!e->actual_pool||!e->generation||!marvel_original_global_pool_runtime_owns(o->pools,e->actual_pool,e->generation))return false;
    }
    return true;
}
static bool actual_particle_owner(const MarvelStage01ProductRuntimeAuthority*o)
{
    const MarvelParticleRuntimeOwner*p=o->particles;
    const MarvelCookedBytes spawn={(const uint8_t*)"FX\\SpawnBin",11};
    const MarvelCookedBytes spawn_project={(const uint8_t*)"Particles\\SpawnBin",18};
    if(!p||!p->prepared||p->source_generation!=o->generation||!p->has_spawn_bin||
       p->spawn_bin.source_generation!=o->generation||p->spawn_bin.count!=1||
       !same(p->spawn_bin.defs[0].project_key,spawn_project))return false;
    size_t matched=0;
    for(size_t i=0;i<3;++i){const MarvelParticleRuntimeProject*x=p->projects+i;
       if(same(x->key,spawn_project)&&x->generation==o->generation&&x->resource&&x->lease&&x->native.exact_decoded)++matched;}
    if(matched!=1)return false;
    /* Retain actual resource closure, not premature source pool Init.
       First original Character.Init may be the reached AddPool; only
       require physical ownership if actually registered already. */
    if(p->pool_generation)return marvel_particle_runtime_owns_spawnbin((MarvelParticleRuntimeOwner*)p,spawn,5,true);
    if(p->registered_pool.count||p->registered_pool.objects||p->add_visits)return false;
    for(size_t i=0;i<5;++i)if(p->members[i]||p->pool[i].initialized||p->pool[i].shell_prepared)return false;
    return true;
}
static bool live(const MarvelStage01ProductRuntimeAuthority*o)
{
    return o&&o->prepared&&!o->failed&&o->room&&!o->room->failed&&o->room->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF&&
       o->global&&marvel_stage01_product_global_ready(o->global)&&o->generation==o->global->generation&&
       o->attack&&o->attack->source_generation==o->generation&&marvel_native_attack_owner_still_live(o->attack)&&
       o->visual&&o->visual->accepted&&o->visual->catalog==o->room->plan->catalog&&o->visual->conversion&&
       o->visual->receipts.placed.catalog==o->room->plan->catalog&&o->visual->receipts.placed.count==412&&
       o->visual->receipts.basics.count==60&&o->visual->append_count==417&&
       o->animations&&o->animations->accepted_manifest&&o->sequences&&o->sequences->accepted&&
       o->sequences->generation==o->generation&&marvel_native_spawn_sequence_live(&o->sequences->source)&&
       actual_particle_owner(o)&&actual_pool_owner(o);
}
static bool source_anim(MarvelStage01ProductRuntimeAuthority*o,const MarvelStage01TypedActor*a,const char*owner)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(o->room->plan->catalog,a,owner,"AnimationSet");
    if(!f||f->kind!=MARVEL_ROLE_STRING||!f->value.text[0].size||!resident(o,f->value.text[0]))return false;
    ++o->source_anim_rows;return true;
}
static bool resource_rows(MarvelStage01ProductRuntimeAuthority*o)
{
    const MarvelStage01TypedCatalog*c=o->room->plan->catalog;MarvelCookedBytes particles[3]={0};
    for(size_t i=0;i<c->object_count;++i){
       const MarvelStage01TypedActor*a=c->objects+i;
       if(a->is_texture){++o->textures;continue;}
       if((unsigned)a->type>=24)return false;++o->types[a->type];
       const MarvelCookedRoleField*eq=marvel_stage01_typed_scalar(c,a,"Character","EquipmentAnimationPairs");
       if(eq){if(eq->kind!=MARVEL_ROLE_LIST_COUNT||eq->value.count>UINT32_MAX-o->equipment)return false;o->equipment+=eq->value.count;}
       switch(a->type){
       case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:
       case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_BEETLE:
       case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
       case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:
       case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:
           if(!source_anim(o,a,"AnimatedGameObject"))return false;break;
       case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW:
           if(!source_anim(o,a,"BasicAnimatedGameObject"))return false;break;
       case MARVEL_COOKED_STAGE_PARTICLE_FX:{
           const MarvelCookedRoleField*f=c->fields+a->first_field+2;
           if(a->field_count!=6||f->kind!=MARVEL_ROLE_STRING||strcmp(f->name,"Path")||!f->value.text[0].size)return false;
           bool found=false;
           for(size_t j=0;j<o->particle_projects;++j)if(same(particles[j],f->value.text[0]))found=true;
           if(!found){
               if(o->particle_projects>=3)return false;particles[o->particle_projects++]=f->value.text[0];
               size_t matched=0;
               for(size_t p=0;p<3;++p){const MarvelParticleRuntimeProject*x=o->particles->projects+p;
                 if(same(x->key,f->value.text[0])&&x->generation==o->generation&&x->resource&&x->lease&&x->native.exact_decoded)++matched;}
               if(matched!=1)return false;
           }
           break;}
       default:break;
       }
    }
    for(size_t i=0;i<o->attack->catalog.count;++i)
      if(o->attack->catalog.occurrences[i].row.kind==MARVEL_ATTACK_PROJECTILE)++o->projectiles;
    const size_t*t=o->types;
    return c->object_count==417&&c->group_count==185&&c->member_count==255&&o->textures==5&&o->particle_projects==2&&
       t[MARVEL_COOKED_STAGE_ENEMY]+t[MARVEL_COOKED_STAGE_ENEMY_RUSHER]+t[MARVEL_COOKED_STAGE_TROOPER_SHIELD]+t[MARVEL_COOKED_STAGE_BEETLE]==211&&
       t[MARVEL_COOKED_STAGE_BREAKABLE]+t[MARVEL_COOKED_STAGE_CUBE_BREAKABLE]==13&&
       t[MARVEL_COOKED_STAGE_HEALTH_PICKUP]+t[MARVEL_COOKED_STAGE_ENERGY_PICKUP]+t[MARVEL_COOKED_STAGE_CUBE_PICKUP]==9&&
       t[MARVEL_COOKED_STAGE_ANIMATED_SPAWNER]==11&&t[MARVEL_COOKED_STAGE_SOUND_TRIGGER]==3&&t[MARVEL_COOKED_STAGE_PARTICLE_FX]==3&&
       t[MARVEL_COOKED_STAGE_BEETLE]==1&&!t[MARVEL_COOKED_STAGE_ROOM_EXIT]&&o->source_anim_rows==304;
}
bool marvel_stage01_product_runtime_authority_prepare(MarvelStage01ProductRuntimeAuthority*o,MarvelStage01RoomOwner*r,
    MarvelStage01ProductGlobalData*g,MarvelNativeAttackOwner*a,MarvelOriginalGlobalPoolRuntime*p,MarvelParticleRuntimeOwner*particle,
    MarvelRetainedAnimOwner*anim,const MarvelLevel01VisualPackage*v,const MarvelStage01SpawnSequencePreflight*s,
    const MarvelStage01ProductRuntimeAuthorityOps*h)
{
    if(!o||o->prepared||!r||!r->plan||!g||!a||!p||!particle||!anim||!v||!s||!h||!h->ctx||
       !h->owns_native_placed_and_camera||!h->owns_original_settings||!h->owns_attack_dispatch||!h->owns_selected_hero_resources||
       !h->owns_pool_services||!h->owns_original_character_equipment||!h->owns_enemy_init_services||!h->owns_breakable_init_services||
       !h->owns_pickup_init_services||!h->owns_spawner_init_services||!h->owns_trigger_body_and_audio||!h->owns_particle_services||
       !h->owns_stage_draw_services||!h->owns_cinematic_services||!h->owns_original_scene_services||!h->owns_source_no_local_rows)return false;
    *o=(MarvelStage01ProductRuntimeAuthority){.room=r,.global=g,.attack=a,.pools=p,.particles=particle,.animations=anim,.visual=v,
       .sequences=s,.ops=h,.generation=g->generation,.prepared=true};
    return (live(o)&&resource_rows(o))||fail(o);
}
static bool exact(const MarvelProductSectionDisposition*s,const MarvelProductSectionDisposition*e)
{return s&&e&&s->table==e->table&&s->mode==e->mode&&s->authority==e->authority&&s->native_count==e->native_count&&
    s->native_offset==e->native_offset&&s->source_count==e->source_count;}
bool marvel_stage01_product_runtime_authority_section(void*u,const MarvelStage01RoomOwner*r,const MarvelProductLevelView*v,const MarvelProductSectionDisposition*s)
{
    MarvelStage01ProductRuntimeAuthority*o=u;
    if(!live(o)||r!=o->room||!v||!v->header||!v->trailer||!s||s->table>=MARVEL_TABLE_COUNT||s!=v->sections+s->table||
       !r->plan->admission||r->plan->admission->admitted!=v->header||v->trailer->metadata_only!=1||
       !exact(s,o->visual->receipts.profile.sections+s->table))return fail(o);
    const MarvelStage01ProductRuntimeAuthorityOps*h=o->ops;bool ok=false;
    switch(s->table){
    case MARVEL_TABLE_ATTACKS:ok=s->source_count==o->attack->catalog.count&&h->owns_attack_dispatch(h->ctx,o->attack,false);break;
    case MARVEL_TABLE_PROJECTILES:ok=s->source_count==o->projectiles&&h->owns_attack_dispatch(h->ctx,o->attack,true);break;
    case MARVEL_TABLE_OBJECTS:case MARVEL_TABLE_CAMBLOCKS:case MARVEL_TABLE_WAVES:case MARVEL_TABLE_GROUPS:case MARVEL_TABLE_MEMBERS:
        ok=h->owns_native_placed_and_camera(h->ctx,r,(MarvelProductTable)s->table);break;
    case MARVEL_TABLE_SETTINGS:ok=h->owns_original_settings(h->ctx,o->global);break;
    case MARVEL_TABLE_PLAYERS:ok=o->global->players.count&&!o->global->players.class_empty_only&&h->owns_selected_hero_resources(h->ctx,&o->global->players,o->animations);break;
    case MARVEL_TABLE_POOLS:case MARVEL_TABLE_FX:ok=h->owns_pool_services(h->ctx,o->pools);break;
    case MARVEL_TABLE_EQUIP:ok=s->source_count==o->equipment&&h->owns_original_character_equipment(h->ctx,&o->global->players);break;
    case MARVEL_TABLE_ENEMIES:case MARVEL_TABLE_BOSSES:
        ok=h->owns_enemy_init_services(h->ctx,r->plan->catalog,o->sequences,o->animations);break;
    case MARVEL_TABLE_SPAWNERS:ok=h->owns_spawner_init_services(h->ctx,r->plan->catalog,o->animations);break;
    case MARVEL_TABLE_BREAKABLES:ok=h->owns_breakable_init_services(h->ctx,r->plan->catalog,o->animations);break;
    case MARVEL_TABLE_PICKUPS:ok=h->owns_pickup_init_services(h->ctx,r->plan->catalog,&o->global->players,o->animations);break;
    case MARVEL_TABLE_TRIGGERS:ok=h->owns_trigger_body_and_audio(h->ctx,r->plan->catalog);break;
    case MARVEL_TABLE_PARTICLE_FX:case MARVEL_TABLE_PARTICLE_PROJECTS:case MARVEL_TABLE_EMITTER_INSTANCES:case MARVEL_TABLE_EMITTER_PATTERNS:
    case MARVEL_TABLE_PARTICLE_INSTANCES:case MARVEL_TABLE_PARTICLE_PATTERNS:
        ok=h->owns_particle_services(h->ctx,o->particles);break;
    case MARVEL_TABLE_BASICS:case MARVEL_TABLE_TEXTURES:ok=h->owns_stage_draw_services(h->ctx,o->visual);break;
    case MARVEL_TABLE_CUTSCENES:case MARVEL_TABLE_CASTS:case MARVEL_TABLE_ACTIONS:case MARVEL_TABLE_CONTROLLERS:case MARVEL_TABLE_VOS:
        ok=h->owns_cinematic_services(h->ctx,r,(MarvelProductTable)s->table);break;
    case MARVEL_TABLE_ROOMS:ok=h->owns_original_scene_services(h->ctx,r);break;
    default:ok=s->mode==MARVEL_SECTION_NO_LOCAL_ROWS&&h->owns_source_no_local_rows(h->ctx,r,(MarvelProductTable)s->table);break;
    }
    if(!ok)return fail(o);++o->section_reads;return true;
}
