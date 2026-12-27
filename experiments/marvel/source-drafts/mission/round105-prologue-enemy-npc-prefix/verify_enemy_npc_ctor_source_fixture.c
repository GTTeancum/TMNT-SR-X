/* Isolated source-backed HOST CALLBACK FIXTURE only. The virtual source
 * process cache/global constructors are NOT created here; this fixture
 * explicitly substitutes test callbacks to exercise field chronology.
 * Real cooked LevelPrologue, EngineSettings, GameSettings, Attacks and
 * actual native Enemy/AttackList allocations are used. No actual process
 * singleton, scene read admission, source Actor base, append or Init. */
#include "marvel_prologue_diagnostic_rusher.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {
 MarvelDiagnosticRusher*r;
 MarvelProductSettingsCtor settings;
 MarvelProductGlobalServices globals; /* fixture only */
 MarvelCookedStage01Globals game;
 MarvelNativeAttackOwner attacks;
 MarvelCookedBytes attack_src,game_src,engine_src;
 MarvelNativeAttackOwnerOps attack_ops;
 unsigned derived,enemy,last_enemy,settings_visits,engine_visits,attack_visits,blocked;
 const void*parts[RDR_EXPLODE_SOUND+1],*eparts[MDEC_NPC_FALL_SOUND+1];
 size_t sizes[MDEC_NPC_FALL_SOUND+1],found;
 bool absent,named;
} Fixture;
static Fixture*active;
static MarvelCookedBytes file(const char*path){
 FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
 void*p=malloc(n);assert(p&&fread(p,1,n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){p,(size_t)n};
}
/* Link-time fixture substitutes EXPLICITLY not production source owner. */
bool marvel_product_settings_ctor_enemy_value(const MarvelProductSettingsCtor*s,const void*p,uint64_t id,MarvelEnemyCtorSettingVisit v,MarvelEnemyCtorSettingValue*out){
 assert(active&&s==&active->settings&&p==&active->game&&id==s->game_id&&v==active->settings_visits);
 return marvel_enemy_ctor_settings_value(&s->enemy_ctor,v,out);
}
bool marvel_product_settings_ctor_owns(void*u,MarvelProductCtorStep step,uint64_t id){
 return active&&u==&active->settings&&step==MARVEL_CTOR_ENGINE_SETTINGS&&id==active->settings.engine_id;
}
static bool owns_attack_source(void*u,MarvelCookedBytes a,MarvelCookedBytes g,uint64_t id){
 Fixture*f=u;return a.data==f->attack_src.data&&a.size==f->attack_src.size&&g.data==f->game_src.data&&g.size==f->game_src.size&&id==27;
}
static bool no_pool(void*u,MarvelCookedBytes p,int32_t count,bool persist){
 (void)u;(void)p;(void)count;(void)persist;assert(!"actual named Normal row should not request pool");return false;
}
static bool owns(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase p){
 Fixture*f=u;return r==f->r&&r->layer->diagnostic&&r->layer->emitted==10&&!r->layer->stage_owner&&!r->layer->stage_ticket&&!r->layer->scene_id&&
 (p==RDR_ALLOCATE||p==RDR_DERIVED_CTOR||p==RDR_ENEMY_BASE_CTOR);
}
static bool retain_native(void*u,MarvelDiagnosticRusher*r,uint64_t id){
 return owns(u,r,RDR_ALLOCATE)&&id==r->data->incarnation&&!r->native.c.obj.vt&&!r->native.data&&!r->native.c.scene;
}
static bool owns_native(void*u,const MarvelDiagnosticRusher*r,uint64_t id){
 return owns(u,r,r->phase)&&id==r->data->incarnation;
}
static bool retain_derived(void*u,MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPart k,const void*p,uint64_t*out){
 Fixture*f=u;assert(owns(u,r,RDR_DERIVED_CTOR)&&k==f->derived+1&&p&&out&&!*out);
 f->parts[k]=p;*out=100+k;++f->derived;return true;
}
static bool owns_derived(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPart k,const void*p,uint64_t id){
 Fixture*f=u;return owns(u,r,r->phase)&&k<=f->derived&&p==f->parts[k]&&id==100+k;
}
static bool enemy_scope(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPhase p){
 return owns(u,r,RDR_ENEMY_BASE_CTOR)&&e==&r->enemy_ctor&&e->phase==p&&p>=MDEC_PREFIX&&p<=MDEC_CHARACTER_BASE_UNAVAILABLE;
}
static bool retain_enemy(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPart k,const void*p,size_t n,uint64_t*out){
 Fixture*f=u;assert(enemy_scope(u,r,e,e->phase)&&k==(e->after_grudge.attack_absent&&f->last_enemy==MDEC_BURN_ATTACK_ID?MDEC_REPLICATION_OBJECT:f->last_enemy+1)&&p&&n&&out&&!*out);
 for(unsigned i=1;i<=RDR_EXPLODE_SOUND;++i)assert(p!=f->parts[i]);
 for(unsigned i=1;i<k;++i)assert(p!=f->eparts[i]);
 f->eparts[k]=p;f->sizes[k]=n;*out=200+k;++f->enemy;f->last_enemy=k;
 if(k==MDEC_ARMOR_COLORS)assert(e->settings_reads==2&&e->flash[0].count==20&&!e->flash[0].animation);
 if(k==MDEC_REINFORCED_COLORS)assert(e->settings_reads==4&&e->flash[1].count==20&&e->stored_flash[0]);
 if(k==MDEC_BREAK_COLORS)assert(e->settings_reads==6&&e->flash[2].count==37&&e->stored_flash[1]);
 if(k==MDEC_BURN_COLORS)assert(e->settings_reads==14&&e->flash[3].count==6&&e->stored_flash[2]);
 if(k==MDEC_GRUDGE_INT_ARG)assert(e->tail_before_grudge&&e->flash_count==4&&!e->engine_reads&&e->tail.grudge_int_arg==p);
 if(k==MDEC_GRUDGE_INT_VALUES)assert(e->engine_reads==1&&e->tail.grudge_int.count==4&&n==16);
 if(k==MDEC_GRUDGE_FLOAT_VALUES)assert(e->engine_reads==2&&e->tail.grudge_float.count==4&&n==16&&e->tail.stored_grudge_int);
 if(k==MDEC_BURN_NAMED_PREDICATE)assert(e->after_grudge.attack_singletons==2&&e->after_grudge.burn_closure.name.size==22);
 if(k==MDEC_NPC_PICKUP_HANDLE)assert(e->enemy_fields_complete&&e->after_grudge.stored_replication&&!e->npc.stored_pickup);
 if(k==MDEC_NPC_TRIGGER_HANDLE)assert(e->npc.stored_pickup==&e->npc.pickup&&!e->npc.stored_trigger);
 if(k==MDEC_NPC_FALL_SOUND)assert(e->npc.stored_trigger==&e->npc.trigger&&e->npc.trigger_support==INT32_MAX);
 return true;
}
static bool owns_enemy(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPart k,const void*p,size_t n,uint64_t id){
 Fixture*f=u;return enemy_scope(u,r,e,e->phase)&&k<=f->last_enemy&&p==f->eparts[k]&&n==f->sizes[k]&&id==200+k;
}
static bool settings_get(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelEnemyCtorSettingVisit v,const MarvelProductSettingsCtor**out,const void**obj,uint64_t*id){
 Fixture*f=u;assert(enemy_scope(u,r,e,e->phase)&&v==++f->settings_visits&&!e->failed);
 *out=&f->settings;*obj=&f->game;*id=f->settings.game_id;return true;
}
static bool engine_get(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,unsigned occurrence,const MarvelProductSettingsCtor**out,const void**obj,uint64_t*id){
 Fixture*f=u;assert(enemy_scope(u,r,e,e->phase)&&occurrence==++f->engine_visits);
 *out=&f->settings;*obj=&f->settings.engine;*id=f->settings.engine_id;return true;
}
static bool attack_get(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,unsigned occurrence,bool*present,const MarvelNativeAttackOwner**out,uint64_t*id){
 Fixture*f=u;assert(enemy_scope(u,r,e,MDEC_BURN_ATTACK_ID_CTOR)&&occurrence==++f->attack_visits&&e->settings_reads==15);
 if(f->absent){assert(occurrence==1);return true;}
 *present=true;*out=&f->attacks;*id=301;return true;
}
static bool owns_named(void*u,const MarvelNativeAttackOwner*x,MarvelCookedBytes name){
 Fixture*f=u;return f->named&&x==&f->attacks&&marvel_cooked_string_equals(name,"BurningEnemyDetonation");
}
static bool named_predicate(void*u,const MarvelCookedAttackOccurrence*x,bool*out){
 Fixture*f=u;MarvelDiagnosticEnemyAfterGrudge*a=&f->r->enemy_ctor.after_grudge;
 assert(f->named&&x==f->attacks.rows+a->burn_find_visits&&a->burn_predicate.target==&a->burn_closure);
 *out=a->burn_predicate.invoke(a->burn_predicate.target,x);
 if(*out)f->found=x->source_ordinal;
 ++a->burn_find_visits;return true;
}
static bool read_burn(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,const MarvelNativeAttackOwner*a,MarvelCookedBytes key,size_t*ord,const AttackStats**row,size_t*src){
 Fixture*f=u;assert(enemy_scope(u,r,e,MDEC_BURN_ATTACK_FIND)&&a==&f->attacks&&!f->named);
 f->named=true;f->found=SIZE_MAX;
 MarvelOriginalAttackGetterOps g={.ctx=f,.owns_reached_name=owns_named};
 bool ok=marvel_native_attack_owner_read_named_predicate_reached(a,key,&g,named_predicate,f,ord,row);
 f->named=false;*src=f->found;return ok;
}
static bool read_id(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,const AttackStats*row,MarvelCookedGuid*out){
 Fixture*f=u;assert(enemy_scope(u,r,e,MDEC_BURN_ATTACK_FIND)&&e->after_grudge.burn_find_complete&&f->found==574&&row==&f->attacks.list.attacks[574]);
 *out=f->attacks.rows[f->found].row.id;return true;
}
static void blocked(void*u,MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase p){
 Fixture*f=u;assert(r==f->r&&p==RDR_ENEMY_BASE_CTOR&&r->enemy_ctor.blocked_phase==MDEC_CHARACTER_BASE_UNAVAILABLE&&r->enemy_ctor.npc.body_complete&&!f->blocked++);
}
static void release_enemy(MarvelDiagnosticEnemyCtor*e){
 for(unsigned i=0;i<4;++i){free(e->flash[i].colors);free(e->flash[i].animation);}
 free(e->tail.grudge_int_arg);free(e->tail.grudge_int.values);free(e->tail.grudge_float_arg);free(e->tail.grudge_float.values);
 free(e->after_grudge.replication.replicate_homing);
}
int main(int argc,char**argv){
 assert(argc==5);MarvelCookedBytes scene_bytes=file(argv[1]);
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof*c.objects),.object_capacity=80,.fields=calloc(10000,sizeof*c.fields),.field_capacity=10000,.groups=calloc(80,sizeof*c.groups),.group_capacity=80,.members=calloc(80,sizeof*c.members),.member_capacity=80};
 MarvelCookedSceneData src={0};assert(marvel_stage01_typed_catalog_read(&c,scene_bytes,&src)&&c.object_count==67);
 for(unsigned absent=0;absent<2;++absent){
  Fixture f={.attack_src=file(argv[2]),.game_src=file(argv[3]),.engine_src=file(argv[4]),.absent=absent!=0};
  active=&f;f.settings.globals=&f.globals;f.settings.engine_id=91;f.settings.game_id=92;f.settings.engine_game_loaded=true;
  f.globals.ctor[MARVEL_CTOR_ENGINE_SETTINGS]=91;
  assert(marvel_cooked_boot_engine_settings(f.engine_src,&f.settings.engine)&&f.settings.engine.max_players==4);
  assert(marvel_enemy_ctor_settings_read(f.game_src,&f.settings.enemy_ctor));
  assert(marvel_native_attack_owner_prepare(&f.attacks,f.attack_src,f.game_src));
  f.attack_ops=(MarvelNativeAttackOwnerOps){.ctx=&f,.owns_original_globals=owns_attack_source,.add_original_fx_pool=no_pool,.owns_registered_fx_pool=no_pool};
  assert(marvel_native_attack_owner_publish_source(&f.attacks,&f.attack_ops,27));
  Scene*scene=calloc(1,sizeof*scene);assert(scene);
  MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=c.objects+10,.emitted=10};
  MarvelProloguePhysicalData d={.typed=c.objects+10,.game_object_template="",.scene_owner="",.saveable=true,.member=11,.incarnation=19};
  MarvelDiagnosticEnemyCtorOps en={.ctx=&f,.owns=enemy_scope,.retain_part=retain_enemy,.owns_part=owns_enemy,.read_settings_singleton=settings_get,.read_engine_singleton=engine_get,.read_attack_singleton=attack_get,.read_burn_attack=read_burn,.read_burn_attack_id=read_id};
  MarvelDiagnosticRusherOps ru={.ctx=&f,.owns=owns,.retain_native=retain_native,.owns_native=owns_native,.retain_part=retain_derived,.owns_part=owns_derived,.blocked=blocked,.enemy_ctor=&en};
  assert(!marvel_prologue_diagnostic_rusher_prefix(&f.r,&l,&d,&ru)&&f.blocked==1);
  MarvelDiagnosticRusher*r=f.r;MarvelDiagnosticEnemyCtor*e=&r->enemy_ctor;MarvelDiagnosticEnemyAfterGrudge*a=&e->after_grudge;
  assert(e->npc.body_complete&&e->enemy_fields_complete&&!r->base_ctor_done&&!r->native.c.obj.vt&&!r->native.c.scene&&!r->native.data&&!d.game_object&&!scene->objectCount&&!scene->levelCount&&r->parts==9&&r->close_id.visits.literal_tail==3&&r->rush_id.visits.literal_tail==3&&r->explode_id.visits.literal_tail==3&&r->counter_id.visits.literal_tail==3&&r->creator_id.visits.literal_tail==3&&r->loop_sound.visits.literal_tail==3&&r->explode_sound.visits.literal_tail==3&&
   f.settings_visits==15&&f.engine_visits==2&&f.attack_visits==(absent?1:2)&&e->part_count==MDEC_NPC_FALL_SOUND&&f.enemy==MDEC_NPC_FALL_SOUND-(absent?2:0));
  assert(e->flash_count==4&&a->faster_enemies_factor==f.settings.enemy_ctor.faster_enemies_factor&&a->replication.homing_count==2&&
   !a->replication.replicate_homing[0]&&!a->replication.replicate_homing[1]&&a->spawner.visits.literal_tail==6&&a->spawn_anim.invalidated==1&&a->spawn_anim.update_list_visits==1&&
   a->spawn_anim.visits.literal_tail==3&&a->spawn_attack.visits.literal_tail==3&&a->death_attack.visits.literal_tail==3&&a->flight_anim[6].visits.literal_tail==3&&
   a->burn_radius==44&&a->burn_recovery==.6f&&a->burn_time==.8f&&e->npc.pickup.visits.literal_tail==6&&e->npc.trigger.visits.literal_tail==6&&e->npc.fall_sound.visits.literal_tail==3);
  assert(!memcmp(e->tail.grudge_int.values,(int32_t[]){3,3,2,2},16)&&!memcmp(e->tail.grudge_float.values,(float[]){5,5,5,4},16));
  if(absent)assert(a->attack_absent&&a->burn_attack.name_cache&&!strcmp(a->burn_attack.name_cache,"BurningEnemyDetonation")&&!a->burn_find_visits&&!a->burn_id_getters);
  else {static const uint8_t guid[]={0x85,0x40,0x4e,0x4c,0x7a,0xcf,0x49,0x90,0x88,0xad,0x13,0x1f,0xbf,0x01,0xa3,0x16};
    assert(!a->attack_absent&&!a->burn_attack.name_cache&&a->burn_find_visits==575&&a->burn_source_ordinal==574&&a->burn_id_getters==1&&a->burn_attack.visits.literal_tail==6&&!memcmp(guid,a->burn_attack.id.identity,16));}
  release_enemy(e);free(r);free(scene);marvel_native_attack_owner_release(&f.attacks);
  free((void*)f.attack_src.data);free((void*)f.game_src.data);free((void*)f.engine_src.data);active=NULL;
 }
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)scene_bytes.data);
 puts("HOST CALLBACK FIXTURE ONLY: actual source Enemy+NPC field constructor, 15 Game/2 Engine visits and four flash arrays, exact two AttackList source branches, actual named source Find575/row574/ID; both refuse Character base, no actual process source or scene append");
}
