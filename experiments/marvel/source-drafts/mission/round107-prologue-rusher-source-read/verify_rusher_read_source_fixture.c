/* Isolated source-backed HOST CALLBACK FIXTURE only. The virtual source
 * process cache/global constructors are NOT created here; this fixture
 * explicitly substitutes test callbacks to exercise field chronology.
 * Real cooked LevelPrologue, EngineSettings, GameSettings, Attacks and
 * actual native Enemy/AttackList allocations are used. No actual process
 * singleton, scene read admission, source Actor base, append or Init. */
#include "marvel_prologue_diagnostic_rusher.h"
#include "marvel_source_identity_time.h"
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
 const void*parts[RDR_EXPLODE_SOUND+1],*eparts[MDEC_CHAR_STATUS_LIST_ITEMS+1];
 size_t sizes[MDEC_CHAR_STATUS_LIST_ITEMS+1],found;
 unsigned read_parts,reader_calls,read_contexts;const void*reads[5];size_t read_sizes[5];
 bool absent,named,allow_unlink,editor;unsigned guid_visits,unlink_visits,context_visits,editor_visits;uint64_t guid_serial;
} Fixture;
static Fixture*active;
static const MarvelOriginalBinaryReaderSpec actor_spec={.type_def=56},priority_spec={.type_def=289};
static const MarvelOriginalBinaryReader actor_reader={.source=&actor_spec,.identity=1800,.constructed=true,.linked_assembly=1,.linked_type_def=327,.linked_type_cached=true,.reader_type={3,56},.linked_type={1,327}},priority_reader={.source=&priority_spec,.identity=1801,.constructed=true,.linked_assembly=2,.linked_type_def=2955,.linked_type_cached=true,.reader_type={3,289},.linked_type={2,2955}};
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
 (p==RDR_ALLOCATE||p==RDR_DERIVED_CTOR||p==RDR_ENEMY_BASE_CTOR||p==RDR_INHERITED_CTOR||p==RDR_GAMEOBJECT_READ||p==RDR_ANIMATION_COLOR||p==RDR_ANIMATION_SET);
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
 return owns(u,r,RDR_ENEMY_BASE_CTOR)&&e==&r->enemy_ctor&&e->phase==p&&p>=MDEC_PREFIX&&p<=MDEC_CHARACTER_COMPLETE;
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
 if(k==MDEC_CHAR_HEALTH_STAT)assert(e->character.damage.native==&r->native.c&&!e->character.damage.health&&!r->native.c.hp);
 if(k==MDEC_CHAR_PUSHBACK)assert(e->character.stored_damage==&e->character.damage&&r->native.c.hp==1&&r->native.c.maxHP==1&&r->native.c.canBeHurt&&r->native.c.invulnerableOnHurt&&r->native.c.blinkWhenInvulnerable);
 if(k==MDEC_CHAR_HOMING_TARGET)assert(e->character.stored_shakable==&e->character.shakable&&p==r->native.c.homingTarget);
 if(k==MDEC_CHAR_SHADOW_ANIM)assert(e->character.shadow.visible&&!e->character.shadow.blob_animator&&!e->character.shadow.stored_blob_id);
 if(k==MDEC_CHAR_COMPONENTS)assert(e->settings_reads==15&&e->character.stored_shadow==&e->character.shadow);
 if(k==MDEC_GAMEOBJECT_HITS)assert(e->character.stored_actor_fsm==&e->character.actor_fsm&&r->native.c.state==255&&r->native.c.obj.active&&r->native.c.obj.startActive&&!e->character.stored_animator);
 if(k==MDEC_CHAR_ANIMATOR)assert(e->character.object.complete&&e->character.object.unlinks==1&&r->native.c.obj.disposed&&p==&r->native.c.anim&&!e->character.stored_animator);
 if(k==MDEC_CHAR_STATUS_LIST)assert(e->character.actor_complete&&e->character.context_getters==2&&!r->native.c.invulnerableOnHurt&&!r->native.c.blinkWhenInvulnerable&&r->native.c.hp==1);
 return true;
}
static bool owns_enemy(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPart k,const void*p,size_t n,uint64_t id){
 Fixture*f=u;return owns(u,r,r->phase)&&k<=f->last_enemy&&p==f->eparts[k]&&n==f->sizes[k]&&id==200+k;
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
/* Real host source Guid.NewGuid and collision check against the
 * actual authored rows. Host fixture durable serial, not runtime. */
static bool guid_exists(void*u,MarvelCookedGuid id,bool*exists){
 Fixture*f=u;*exists=false;
 for(size_t i=0;i<f->r->layer->catalog->object_count;++i)
  if(!memcmp(id.identity,f->r->layer->catalog->objects[i].common.id.identity,16))*exists=true;
 return true;
}
static bool new_guid(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelCookedGuid*out){
 Fixture*f=u;assert(enemy_scope(u,r,e,MDEC_GAMEOBJECT_CTOR)&&!f->guid_visits++&&e->part_count==MDEC_GAMEOBJECT_HITS);
 MarvelSourceNewGuidOwner g={.source_session=71,.durable_serial=&f->guid_serial,.ctx=f,.guid_exists=guid_exists};
 return marvel_source_new_guid(&g,out);
}
static bool unlink_fixture(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e){
 Fixture*f=u;assert(enemy_scope(u,r,e,MDEC_GAMEOBJECT_UNLINK)&&!f->unlink_visits++&&r->native.c.obj.disposed&&!e->character.stored_animator);
 /* Explicit TEST CALLBACK only: negative represents absent real
    MessageSystem. Positive exercises subsequent direct ctor fields;
    DOES NOT claim an original source MessageSystem was constructed. */
 return f->allow_unlink;
}
static bool context_fixture(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,unsigned occurrence,const void**out,uint64_t*id){
 Fixture*f=u;assert(enemy_scope(u,r,e,MDEC_CHARACTER_POST_ACTOR)&&occurrence==++f->context_visits);
 *out=&f->globals;*id=73;return true;
}
static bool editor_fixture(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,bool*out){
 Fixture*f=u;assert(enemy_scope(u,r,e,MDEC_CHARACTER_POST_ACTOR)&&f->context_visits==2&&!f->editor_visits++);
 *out=f->editor;return true;
}
static bool owns_base(void*u,const MarvelDiagnosticRusher*r){return owns(u,r,r->phase)&&marvel_prologue_diagnostic_enemy_ctor_owns_complete(r);}
static bool animator_get(void*u,const MarvelDiagnosticRusher*r,const Animator**a,uint64_t*id){
 Fixture*f=u;assert(owns_base(u,r)&&f->eparts[MDEC_CHAR_ANIMATOR]==&r->native.c.anim);
 *a=&r->native.c.anim;*id=200+MDEC_CHAR_ANIMATOR;return true;
}
static bool inherited(void*u,MarvelDiagnosticRusher*r,unsigned i,bool flag,float value){
 assert(owns_base(u,r)&&i==r->inherited_visits+1&&!flag&&value==(i==3?250:0));
 if(i==1)r->enemy_ctor.character.can_be_grabbed=false;
 if(i==2)r->enemy_ctor.character.can_grab=false;
 if(i==3)r->enemy_ctor.character.walk_speed=value;return true;
}
/* Explicit fixture-only registration/manager identity callbacks,
 not a process source cache or authority to append. */
static bool select_reader(void*u,const MarvelProductPrologueLayer*l,const MarvelProloguePhysicalData*w,MarvelCookedBytes tag,const MarvelOriginalBinaryReader**out,uint64_t*id){
 Fixture*f=u;assert(!f->r&&!f->reader_calls++&&l->emitted==10&&w->typed==l->constructing_row&&tag.data==w->typed->common.reader_name.data);
 *out=&actor_reader;*id=actor_reader.identity;return true;
}
static bool read_phase(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d,MarvelDiagnosticRusherReadPhase p){return owns(u,r,r->phase)&&d==&r->read&&d->phase==p&&d->actor_reader==&actor_reader;}
static bool read_part(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherRead*d,MarvelDiagnosticRusherReadPart k,const void*x,size_t n,uint64_t*id){
 Fixture*f=u;assert(read_phase(u,r,d,d->phase)&&k==++f->read_parts&&k<=4&&x&&n);f->reads[k]=x;f->read_sizes[k]=n;*id=2000+k;return true;
}
static bool owns_read_part(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d,MarvelDiagnosticRusherReadPart k,const void*x,size_t n,uint64_t id){
 Fixture*f=u;return read_phase(u,r,d,d->phase)&&k<=f->read_parts&&f->reads[k]==x&&f->read_sizes[k]==n&&id==2000+k;
}
static bool read_scope(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d,unsigned*out){assert(read_phase(u,r,d,MDRR_BEGIN));*out=3;return true;}
static bool read_priority(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d,MarvelCookedBytes tag,const MarvelOriginalBinaryReader**out,uint64_t*id){assert(read_phase(u,r,d,MDRR_PRIORITY_READER)&&tag.data==d->priority_tag.data);*out=&priority_reader;*id=priority_reader.identity;return true;}
static bool read_context(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d,MarvelDiagnosticRusherReadContextVisit v,MarvelProductContextSnapshot*out){
 Fixture*f=u;assert(read_phase(u,r,d,d->phase)&&v==++f->read_contexts);
 *out=(MarvelProductContextSnapshot){.manager=73,.generation=17,.context=81,.ticket=82,.kind=MARVEL_BOOT_MAIN,.loading_state=5,.actual_source_object=&f->globals};return true;
}
static bool read_editor(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d,bool*out){assert(read_phase(u,r,d,MDRR_POSITION));*out=false;return true;}
static void blocked(void*u,MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase p){
 Fixture*f=u;assert(r==f->r&&!f->blocked++);
 if(f->allow_unlink&&!f->editor)assert(p==RDR_ANIMATION_SET&&r->read.blocked==MDRR_LOAD_RELOADABLE&&r->base_ctor_done&&r->enemy_ctor.character.complete&&!r->enemy_ctor.failed&&r->inherited_visits==3);
 else if(f->editor)assert(p==RDR_ENEMY_BASE_CTOR&&r->enemy_ctor.blocked_phase==MDEC_CHARACTER_POST_ACTOR&&!r->base_ctor_done&&r->enemy_ctor.character.stored_animator&&!r->enemy_ctor.character.stored_status);
 else assert(p==RDR_ENEMY_BASE_CTOR&&r->enemy_ctor.blocked_phase==MDEC_GAMEOBJECT_UNLINK&&!r->base_ctor_done&&!r->enemy_ctor.character.stored_animator);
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
 for(unsigned absent=0;absent<2;++absent)for(unsigned mode=0;mode<3;++mode){
  Fixture f={.attack_src=file(argv[2]),.game_src=file(argv[3]),.engine_src=file(argv[4]),.absent=absent!=0,.allow_unlink=mode!=0,.editor=mode==1,.guid_serial=1000};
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
  MarvelDiagnosticEnemyCtorOps en={.ctx=&f,.owns=enemy_scope,.retain_part=retain_enemy,.owns_part=owns_enemy,.read_settings_singleton=settings_get,.read_engine_singleton=engine_get,.read_attack_singleton=attack_get,.read_burn_attack=read_burn,.read_burn_attack_id=read_id,.character_ctor_source=true,.new_character_guid=new_guid,.unlink_character=unlink_fixture,.read_context_singleton=context_fixture,.read_context_editor=editor_fixture};
  MarvelDiagnosticRusherReadOps rd={.ctx=&f,.select_actor_reader=select_reader,.owns=read_phase,.retain_part=read_part,.owns_part=owns_read_part,.read_scope=read_scope,.read_priority_reader=read_priority,.read_context=read_context,.read_editor=read_editor};
  MarvelDiagnosticRusherOps ru={.ctx=&f,.owns=owns,.retain_native=retain_native,.owns_native=owns_native,.retain_part=retain_derived,.owns_part=owns_derived,.blocked=blocked,.enemy_ctor=&en,.owns_enemy_base=owns_base,.source_animator=animator_get,.inherited_ctor_setter=inherited,.read=&rd};
  assert(!marvel_prologue_diagnostic_rusher_prefix(&f.r,&l,&d,&ru)&&f.blocked==1);
  MarvelDiagnosticRusher*r=f.r;MarvelDiagnosticEnemyCtor*e=&r->enemy_ctor;MarvelDiagnosticEnemyAfterGrudge*a=&e->after_grudge;
  assert(e->npc.body_complete&&e->enemy_fields_complete&&r->base_ctor_done==(mode==2)&&!r->native.c.obj.vt&&!r->native.c.scene&&!r->native.data&&!d.game_object&&!scene->objectCount&&!scene->levelCount&&r->parts==9&&r->close_id.visits.literal_tail==3&&r->rush_id.visits.literal_tail==3&&r->explode_id.visits.literal_tail==3&&r->counter_id.visits.literal_tail==3&&r->creator_id.visits.literal_tail==3&&r->loop_sound.visits.literal_tail==3&&r->explode_sound.visits.literal_tail==3&&
   f.settings_visits==16&&f.engine_visits==2&&f.attack_visits==(absent?1:2)&&e->part_count==(mode==2?MDEC_CHAR_STATUS_LIST_ITEMS:mode==1?MDEC_CHAR_ANIMATOR:MDEC_GAMEOBJECT_CHILDREN)&&f.enemy==e->part_count-(absent?2:0));
  assert(e->flash_count==4&&a->faster_enemies_factor==f.settings.enemy_ctor.faster_enemies_factor&&a->replication.homing_count==2&&
   !a->replication.replicate_homing[0]&&!a->replication.replicate_homing[1]&&a->spawner.visits.literal_tail==6&&a->spawn_anim.invalidated==1&&a->spawn_anim.update_list_visits==1&&
   a->spawn_anim.visits.literal_tail==3&&a->spawn_attack.visits.literal_tail==3&&a->death_attack.visits.literal_tail==3&&a->flight_anim[6].visits.literal_tail==3&&
   a->burn_radius==44&&a->burn_recovery==.6f&&a->burn_time==.8f&&e->npc.pickup.visits.literal_tail==6&&e->npc.trigger.visits.literal_tail==6&&e->npc.fall_sound.visits.literal_tail==3);
  assert(!memcmp(e->tail.grudge_int.values,(int32_t[]){3,3,2,2},16)&&!memcmp(e->tail.grudge_float.values,(float[]){5,5,5,4},16));
  if(absent)assert(a->attack_absent&&a->burn_attack.name_cache&&!strcmp(a->burn_attack.name_cache,"BurningEnemyDetonation")&&!a->burn_find_visits&&!a->burn_id_getters);
  else {static const uint8_t guid[]={0x85,0x40,0x4e,0x4c,0x7a,0xcf,0x49,0x90,0x88,0xad,0x13,0x1f,0xbf,0x01,0xa3,0x16};
    assert(!a->attack_absent&&!a->burn_attack.name_cache&&a->burn_find_visits==575&&a->burn_source_ordinal==574&&a->burn_id_getters==1&&a->burn_attack.visits.literal_tail==6&&!memcmp(guid,a->burn_attack.id.identity,16));}
  MarvelDiagnosticCharacterCtor*ch=&e->character;
  assert(ch->fields_complete&&ch->vulnerability_depth[0]==-8&&ch->vulnerability_depth[1]==8&&ch->stored_damage==&ch->damage&&
   ch->damage.health==&ch->health&&ch->stored_pushback==&ch->pushback&&ch->stored_freezable==&ch->freezable&&ch->stored_shakable==&ch->shakable&&
   ch->homing_target==r->native.c.homingTarget&&ch->homing_y==r->native.c.homingSpeedY&&ch->homing_timer.has==r->native.c.hasHomingTimer&&ch->homing_timer.value==r->native.c.homingTimer&&
   ch->shadow.blob_id.id.size==6&&!memcmp(ch->shadow.blob_id.id.data,"Medium",6)&&ch->shadow.blob_id.visits.literal_tail==3&&
   ch->anim[0].id.size==4&&!memcmp(ch->anim[0].id.data,"Idle",4)&&ch->anim[16].id.size==4&&!memcmp(ch->anim[16].id.data,"Down",4)&&
   ch->stagger_fx.size==12&&!memcmp(ch->stagger_fx.data,"FX\\StaggerFX",12)&&ch->health_regen_fx.size==14&&!memcmp(ch->health_regen_fx.data,"FX\\HealthRegen",14)&&
   ch->object.first_time>0&&f.guid_visits==1&&f.unlink_visits==1&&ch->object.horizontal_visits==(f.allow_unlink?2:1)&&ch->object.null_animator_getters==1);
  if(mode==2)fprintf(stderr,"source read: %d %d %d typed %d size %u props %zu parts %u ctx %u audio %u priority %u/%u/%u visits %u/%u/%u pos %.2f %.2f active %d name %u pos %u stores %u body %u floor %.2f\n",r->read.base_done,r->read.color_done,r->read.load_requested,r->read.typed_loaded,r->read.stored_size,r->read.properties.count,r->read.part_count,r->read.context_visits,r->read.audio_setters,r->read.priority.visits.literal_tail,r->read.priority.visits.id_notices,r->read.priority.visits.is_empty_notices,r->read.priority_ctor_visits,r->read.priority_begin_visits,r->read.priority_end_visits,r->native.c.obj.pos.x,r->native.c.obj.pos.y,r->native.c.obj.startActive,r->read.name_setters,r->read.position_setters,r->read.id_stores,r->read.null_body_getters,ch->shadow.floor);
  if(mode==2)assert(r->read.base_done&&r->read.color_done&&r->read.load_requested&&!r->read.typed_loaded&&r->read.failed&&r->read.stored_size==5578&&r->read.properties.count==7&&r->read.part_count==4&&r->read.context_visits==2&&r->read.audio_setters==1&&r->read.priority.visits.literal_tail==6&&r->read.priority.visits.id_notices==4&&r->read.priority.visits.is_empty_notices==2&&r->read.priority_ctor_visits==1&&r->read.priority_begin_visits==1&&r->read.priority_end_visits==1&&r->native.c.obj.pos.x==1790&&r->native.c.obj.pos.y==224&&r->native.c.obj.startActive&&r->read.name_setters==1&&r->read.position_setters==1&&r->read.id_stores==3&&r->read.null_body_getters==2&&ch->shadow.floor==0&&ch->complete&&ch->object.complete&&ch->object.unlinks==1&&ch->object.disposed_time>0&&ch->object.nonnull_animator_getters==2&&
    ch->animator.ctor_setters==16&&ch->animator.horizontal_setters==1&&ch->stored_animator==&ch->animator&&r->animator==&r->native.c.anim&&
    r->native.c.anim.visible&&r->native.c.anim.playSpeed==1&&r->native.c.anim.audioOff&&!r->native.c.anim.set&&r->native.c.anim.marvelLoopingSound==-1&&
    r->native.c.hp==1&&!r->native.c.invulnerableOnHurt&&!r->native.c.blinkWhenInvulnerable&&ch->collision_box.w==1&&ch->collision_box.h==1&&
    !ch->body_component&&ch->stored_status==&ch->status&&ch->status.owner==&r->native.c&&ch->walk_speed==250&&f.context_visits==2&&f.editor_visits==1);
  else if(mode==1)assert(!ch->complete&&ch->object.complete&&ch->stored_animator==&ch->animator&&!ch->stored_status&&
    ch->context_getters==2&&ch->editor_getters==1&&f.context_visits==2&&f.editor_visits==1&&!ch->body_component&&
    r->native.c.hp==1&&r->native.c.invulnerableOnHurt&&r->native.c.blinkWhenInvulnerable);
  else assert(!ch->complete&&!ch->object.complete&&!ch->object.unlinks&&!ch->stored_animator&&!ch->object.disposed_time&&!f.context_visits&&r->native.c.canBeHurt&&r->native.c.invulnerableOnHurt&&r->native.c.blinkWhenInvulnerable);
  release_enemy(e);free(r);free(scene);marvel_native_attack_owner_release(&f.attacks);
  free((void*)f.attack_src.data);free((void*)f.game_src.data);free((void*)f.engine_src.data);active=NULL;
 }
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)scene_bytes.data);
 puts("HOST CALLBACK FIXTURE ONLY: exact Character components/arrays/Animator chronology and actual Guid/time; missing unlink blocks before Animator, editor CreateBody unsupported blocks before post-ctor/status, positive fixture callbacks complete ctor, GameObject Read prefix and AnimationSetPath; refuse absent real typed Animator cache provider. No actual process MessageSystem/root or Scene append");
}
