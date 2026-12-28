#include "marvel_original_camera_reset_successors.h"
#define main verify_shared_group
#include "../round181-shared-original-scene-group-lookup/verify-original-group-id-composed.c"
#undef main
typedef MarvelOriginalRepresentativeRef Ref;
static const int camera=11,block=12,waves=13,wave=14,members=15,keys=16,members_en=17,registry=18,cutscene=19,other_actor=20,another_scene=21;
typedef struct Test {F f;MarvelOriginalGroupIdLookupOps group;MarvelOriginalCollectionIdEmptyOps empty;unsigned next,entered,member_disposes,sets,active_reads,resolve_reads;} Test;
static bool owns_cam(void*v,Ref r){(void)v;return same(r,R(&camera));}
static bool waves_get(void*v,Ref r,Ref*out){F*f=v;assert(same(r,R(&block)));FAIL('W');*out=R(&waves);return true;}
static bool wave_get(void*v,Ref r,int32_t i,Ref*out){F*f=v;assert(same(r,R(&waves))&&!i);FAIL('0');*out=R(&wave);return true;}
static bool gid(void*v,Ref r,Ref*out){F*f=v;assert(same(r,R(&wave)));FAIL('G');*out=R(&id_obj);return true;}
static bool bind_group(void*v,Ref r,const MarvelOriginalGroupIdLookupOps**g,const MarvelOriginalCollectionIdEmptyOps**e){Test*t=v;F*f=v;assert(same(r,R(&id_obj)));FAIL('B');*g=&t->group;*e=&t->empty;return true;}
static bool member_get(void*v,Ref r,Ref*out){F*f=v;assert(same(r,R(&group_obj)));FAIL('M');*out=R(&members);return true;}
static bool key_get(void*v,Ref r,Ref*out){F*f=v;assert(same(r,R(&members)));FAIL('K');*out=R(&keys);return true;}
static bool key_en(void*v,Ref r,Ref*out){Test*t=v;F*f=v;assert(same(r,R(&keys)));FAIL('E');++t->entered;*out=R(&members_en);return true;}
static bool member_next(void*v,Ref r,bool*out){Test*t=v;F*f=v;assert(same(r,R(&members_en)));FAIL('N');*out=t->next++<3;return true;}
static bool guid(void*v,Ref r,MarvelOriginalWaveMemberGuid*out){Test*t=v;F*f=v;assert(same(r,R(&members_en))&&t->next>=1&&t->next<=3);FAIL('g');*out=(MarvelOriginalWaveMemberGuid){{0}};out->bytes[0]=(uint8_t)t->next;return true;}
static bool member_dispose(void*v,Ref r){Test*t=v;F*f=v;assert(same(r,R(&members_en)));++t->member_disposes;return visit(f,'X');}
static bool active_read(void*v,Ref*out){Test*t=v;F*f=v;FAIL('A');*out=R((t->active_reads++&1u)?&another_scene:&scene_obj);return true;}
static bool registry_get(void*v,Ref r,Ref*out){F*f=v;assert(same(r,R(&scene_obj))||same(r,R(&another_scene)));FAIL('R');*out=R(&registry);return true;}
static bool resolve(void*v,Ref r,MarvelOriginalWaveMemberGuid id,Ref*out){Test*t=v;F*f=v;assert(same(r,R(&registry))&&id.bytes[0]==t->next&&id.bytes[0]==t->resolve_reads+1);FAIL('r');++t->resolve_reads;*out=R(id.bytes[0]==1?&cutscene:id.bytes[0]==2?&other_actor:NULL);return true;}
static bool as_cut(void*v,Ref r,Ref*out){F*f=v;FAIL('C');*out=same(r,R(&cutscene))?r:R(NULL);return true;}
static bool set_flag(void*v,Ref r,bool b){Test*t=v;F*f=v;assert(same(r,R(&cutscene))&&b);FAIL('T');++t->sets;return true;}
static MarvelOriginalStartingCutsceneOps make_ops(Test*t){
 t->group=group_ops;t->group.scene.shared.ctx=t;t->empty=empty_ops;t->empty.ctx=t;
 return (MarvelOriginalStartingCutsceneOps){t,owns_cam,waves_get,wave_get,gid,bind_group,member_get,key_get,key_en,member_next,guid,member_dispose,active_read,registry_get,resolve,as_cut,set_flag};
}
int main(void){
 Test seeded={.f={.hit=true}},t=seeded;MarvelOriginalStartingCutsceneOps o=make_ops(&t);Ref c=R(&camera),b=R(&block);
 assert(marvel_original_beatemup_setup_starting_cutscene(c,&o,b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 assert(t.entered==1&&t.member_disposes==1&&t.sets==1&&t.active_reads==3&&t.resolve_reads==3&&!t.f.writes);
 unsigned n=1;
 for(size_t i=1;i<=t.f.n;i++){Test f=seeded;f.f.fail=i;o=make_ops(&f);assert(marvel_original_beatemup_setup_starting_cutscene(c,&o,b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);assert(f.member_disposes==f.entered);n++;}
 t=(Test){.f={.null_initial=true}};o=make_ops(&t);
 assert(marvel_original_beatemup_setup_starting_cutscene(c,&o,b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!t.entered&&!t.sets);n++;
 t=(Test){.f={.hit=true}};o=make_ops(&t);o.ctx=NULL; /* don't invoke null provider; stale camera rejects first */
 assert(marvel_original_beatemup_setup_starting_cutscene(R(NULL),&o,b)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE);n++;
 printf("PASS %u source starting cutscene cases\n",n);
}
