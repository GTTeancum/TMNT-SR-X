/* Host original source census, not Scene native PostReset or message
 * dispatch. Uses actual typed Scene/SpawnSequence catalogs and current
 * recovered Enemy.InitState first-source-wave scan. */
#include "marvel_stage01_enemy_initial_state.h"
#include "marvel_stage01_enemy_spawn_sequence_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
static bool nonzero(const MarvelCookedRoleField*f){
 assert(f&&f->kind==MARVEL_ROLE_GUID&&f->width==1);
 return memcmp(f->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16)!=0;
}
static void text(MarvelCookedBytes k){printf("%.*s",(int)k.size,k.data);}
static void value(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,const char*owner,const char*name){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,owner,name);assert(f&&f->width==1);printf(" %s=",name);
 if(f->kind==MARVEL_ROLE_STRING)text(f->value.text[0]);else if(f->kind==MARVEL_ROLE_BOOL)printf("%d",f->value.flag);else assert(0);
}
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes scene=file(argv[1]),seq=file(argv[2]);
 MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);
 c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
 MarvelCookedSceneData s;assert(marvel_stage01_typed_catalog_read(&c,scene,&s));
 MarvelCookedSpawnSequences sc={.row_capacity=500,.action_capacity=2000,.field_capacity=5000};
 sc.rows=calloc(sc.row_capacity,sizeof*sc.rows);sc.actions=calloc(sc.action_capacity,sizeof*sc.actions);sc.fields=calloc(sc.field_capacity,sizeof*sc.fields);
 assert(marvel_cooked_spawn_sequence_catalog_read(seq,&sc));
 size_t linked=0,extra=0,states[8]={0},plays=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;const MarvelCookedRoleField*sp=marvel_stage01_typed_scalar(&c,a,"Enemy","SpawnerHandle");
  if(!sp||a->type==MARVEL_COOKED_STAGE_BEETLE)continue;
  const MarvelCookedRoleField*pu=marvel_stage01_typed_scalar(&c,a,"NonPlayerCharacter","PickupToDropHandle"),
    *tr=marvel_stage01_typed_scalar(&c,a,"NonPlayerCharacter","TriggerHandle");
  bool has=nonzero(sp)||nonzero(pu)||nonzero(tr);
  bool target=false;
  for(size_t q=0;q<c.object_count;q++){
   const MarvelStage01TypedActor*b=c.objects+q;
   if(b->type!=MARVEL_COOKED_STAGE_BREAKABLE&&b->type!=MARVEL_COOKED_STAGE_CUBE_BREAKABLE)continue;
   const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(&c,b,"NonPlayerCharacter","TriggerHandle");
   if(f&&nonzero(f)&&!memcmp(f->value.guid[0].identity,a->common.id.identity,16))target=true;
  }
  if(!has&&!target)continue;
  if(has)++linked;else ++extra;
  MarvelStage01EnemyInitialState v;assert(marvel_stage01_enemy_initial_state_source(&c,i,&v)&&v.actor==a&&v.source_initial_state<8);++states[v.source_initial_state];
  printf("ACTOR %zu TYPE %d LINKED %d TARGET %d STATE %u SPAWNER %d CAM %zu WAVE %zu NAME ",i,a->type,has,target,v.source_initial_state,v.spawner_resolves,v.camblock_ordinal,v.wave_ordinal);text(a->common.name);
  value(&c,a,"AnimatedGameObject","AnimationSet");value(&c,a,"Character","IdleAnim");value(&c,a,"Enemy","IdleAnimFlying");
  value(&c,a,"Enemy","IsFlyingType");value(&c,a,"Enemy","StartFlying");value(&c,a,"Enemy","SpawnSequenceCustomAnimation");puts("");
  MarvelCookedGuid ids[32];MarvelStage01EnemySpawnSequenceInput in;assert(marvel_stage01_enemy_spawn_sequence_input(&c,i,ids,32,&in));
  bool reached_trigger=false;
  for(size_t j=0;j<in.count;j++){
   const MarvelSpawnSequenceSource*r=marvel_cooked_spawn_sequence_catalog_find(&sc,ids+j);
   printf(" SEQUENCE %zu ",j);if(!r){puts("ACTUAL MISSING");continue;}text(r->name);printf(" ACTIONS %zu\n",r->action_count);
   for(size_t k=0;k<r->action_count&&!reached_trigger;k++){
    const MarvelSpawnActionSource*x=sc.actions+r->first_action+k;
    printf("  PREFIX ");text(x->tag);
    if(marvel_cooked_string_equals(x->tag,"ParisSerializer.PlayAnimationSpawnActionReadWriter")){
     assert(x->field_count==1);const MarvelSpawnField*f=sc.fields+x->first_field;
     assert(f->kind==MARVEL_SPAWN_STRING&&!strcmp(f->name,"Anim"));printf(" ANIM ");text(f->value.text);++plays;
    }
    puts("");
    if(marvel_cooked_string_equals(x->tag,"ParisSerializer.SpawnTriggerActionReadWriter"))reached_trigger=true;
   }
  }
  printf(" FIRST_TRIGGER %d\n",reached_trigger);
 }
 printf("TOTAL DIRECT_LINKED %zu EXTRA_BREAKABLE_TARGETS %zu STATES %zu/%zu/%zu/%zu PREFIX_PLAYS %zu\n",linked,extra,states[0],states[1],states[2],states[7],plays);
 assert(linked==23&&extra==2);
 free(sc.rows);free(sc.actions);free(sc.fields);free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)scene.data);free((void*)seq.data);
 return 0;
}
