/* Isolated actual row10 typed source replay + real native Enemy carrier
   allocation; explicit host callback fixture only for derived ctor
   reference identity. No base constructor or Animator lease is faked. */
#include "marvel_prologue_diagnostic_rusher.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {
 MarvelDiagnosticRusher*r;
 unsigned native,parts,blocked;
 const void*pointers[RDR_EXPLODE_SOUND+1];
} Fixture;
static bool owns(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase phase){
 Fixture*f=u;
 assert(r&&r==f->r&&r->layer->diagnostic&&r->layer->emitted==10&&!r->layer->stage_owner&&!r->layer->stage_ticket&&!r->layer->scene_id);
 return phase==RDR_ALLOCATE||phase==RDR_DERIVED_CTOR||phase==RDR_ENEMY_BASE_CTOR;
}
static bool retain_native(void*u,MarvelDiagnosticRusher*r,uint64_t id){
 Fixture*f=u;assert(r==f->r&&id==r->data->incarnation&&!f->native++&&r->native.c.obj.kind==OBJ_ENEMY&&r->native.c.obj.index==-1);
 assert(!r->native.c.obj.vt&&!r->native.c.obj.name&&!r->native.c.obj.active&&!r->native.c.obj.disposed&&!r->native.c.obj.initialized&&!r->native.c.scene&&!r->native.data);
 return true;
}
static bool owns_native(void*u,const MarvelDiagnosticRusher*r,uint64_t id){Fixture*f=u;return r==f->r&&id==r->data->incarnation&&f->native==1;}
static bool retain(void*u,MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPart k,const void*p,uint64_t*out){
 Fixture*f=u;assert(r==f->r&&k==++f->parts&&p&&out&&!*out&&r->phase==RDR_DERIVED_CTOR&&!r->base_ctor_done);
 for(unsigned i=1;i<k;++i)assert(p!=f->pointers[i]);
 f->pointers[k]=p;*out=100+k;
 if(k==RDR_RIDER_GUID_LIST)assert(p==&r->rider_guids&&r->delay_present&&!r->delay_override&&!r->rider_guids.items&&!r->rider_guids.count&&!r->rider_guids.capacity);
 if(k==RDR_LANES_LIST)assert(p==&r->rush_lanes&&r->cooldown_factor==1&&r->attack_delay==.15f&&r->rider_offset.z==32&&!r->rush_lanes.items&&!r->rush_lanes.count);
 if(k>=RDR_CLOSE_ID&&k<=RDR_CREATOR_ID){const MarvelDiagnosticRusherAttackId*a=p;assert(a->index==-1&&!a->resolved&&a->melee==(k==RDR_EXPLODE_ID||k==RDR_CREATOR_ID));for(unsigned i=0;i<3;++i)for(unsigned j=0;j<16;++j)assert(!a->id[i].identity[j]);}
 if(k>=RDR_LOOP_SOUND){const MarvelDiagnosticRusherSoundId*a=p;assert(a->index==-1&&!a->id.size&&!a->resolved);}
 return true;
}
static bool held(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPart k,const void*p,uint64_t id){
 Fixture*f=u;return r==f->r&&k<=f->parts&&f->pointers[k]==p&&id==100+k;
}
static void blocked(void*u,MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase phase){
 Fixture*f=u;assert(r==f->r&&phase==RDR_ENEMY_BASE_CTOR&&!f->blocked++&&r->derived_ctor_done&&r->parts==RDR_EXPLODE_SOUND);
 assert(!r->base_ctor_done&&!r->base_read_done&&!r->animation_loaded&&!r->animation_set_done&&!r->data->game_object&&!r->data->character&&!r->layer->scene->objectCount&&!r->layer->scene->levelCount);
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*source=malloc(n);assert(source&&fread(source,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};MarvelCookedSceneData s={0};
 assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){source,(size_t)n},&s)&&c.object_count==67);
 for(size_t i=0;i<c.object_count;++i)assert(marvel_prologue_diagnostic_rusher_row(&c,c.objects+i)==(i==10));
 MarvelStage01TypedActor*a=c.objects+10,save=*a;assert(!marvel_prologue_diagnostic_rusher_row(&c,&save));
 a->common.id.identity[0]^=1;assert(!marvel_prologue_diagnostic_rusher_row(&c,a));*a=save;
 for(size_t i=0;i<244;++i){MarvelCookedRoleField*r=c.fields+a->first_field+i,old=*r;r->width^=1;assert(!marvel_prologue_diagnostic_rusher_row(&c,a));*r=old;}
 uint8_t*raw=(uint8_t*)a->accepted_tail.bytes.data+a->accepted_tail.at;uint8_t original=*raw;*raw^=1;assert(!marvel_prologue_diagnostic_rusher_row(&c,a));*raw=original;assert(marvel_prologue_diagnostic_rusher_row(&c,a));
 Scene*scene=calloc(1,sizeof *scene);assert(scene);
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=a,.emitted=10};
 MarvelProloguePhysicalData d={.typed=a,.game_object_template="",.scene_owner="",.saveable=true,.member=11,.incarnation=19};
 Fixture g={0};MarvelDiagnosticRusherOps o={.ctx=&g,.owns=owns,.retain_native=retain_native,.owns_native=owns_native,.retain_part=retain,.owns_part=held,.blocked=blocked};
 /* Missing actual original Enemy/Character base: reached exact
    #7932 base-call boundary; no mock base ctor, no fake AnimSet lease. */
 assert(!marvel_prologue_diagnostic_rusher_prefix(&g.r,&l,&d,&o));
 MarvelDiagnosticRusher*r=g.r;
 assert(r&&r->failed&&r->blocked_phase==RDR_ENEMY_BASE_CTOR&&g.parts==9&&g.blocked==1&&r->delay_present&&!r->delay_override&&r->cooldown_factor==1&&r->can_rusher_attack&&r->sliding_radius==72&&r->dust_offset.y==.1f&&r->sliding_deceleration==250&&r->start_offset==50&&r->rider_drop_max==1&&r->rider_offset.z==32&&r->rider_hspeed==150&&r->rider_vspeed==150&&r->attack_delay==.15f&&r->extra_speed_max==100&&r->close_width==80&&r->show_warning&&r->hidden_warning_delay==1.1f&&r->can_get_up);
 assert(!r->native.c.obj.vt&&!r->native.c.obj.initialized&&!r->native.c.scene&&!r->native.data&&!r->animation_lease&&!r->animator_identity&&!r->inherited_visits&&!r->animated_reads&&!r->actor_reads);
 puts("actual row10 strict raw tail SHA/replay all244, 66 wrong rows +247 field/identity/raw mutations refused; actual native Enemy allocate, exact 9 independent #7932 ctor reference objects and defaults, real base unavailable at source call; no append/Animator/Attack/Init");
 free(r);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(source);
}
