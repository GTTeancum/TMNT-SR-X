#include "marvel_original_registry_collision_construction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int id[24];bool own,null_result,revoke;
 unsigned new_count,stores,base_count,rigid_lists,rigid_sets,object_lists,object_sets,int_lists,maps,mutexes,used,fail;Ref fields[11];
 char trace[64];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool own_registry(void*v,const MarvelOriginalRegistryConstructorRef*r){F*f=v;return f->own&&eq(r->registry,ref(f,0))&&eq(r->actual_constructor_occurrence,ref(f,1));}
static bool own_collision(void*v,const MarvelOriginalCollisionConstructorRef*r){F*f=v;return f->own&&eq(r->manager,ref(f,0))&&eq(r->actual_constructor_occurrence,ref(f,1));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool base(void*v,Ref r){F*f=v;assert(eq(r,ref(f,0)));if(!visit(f,'B'))return false;f->base_count++;return true;}
static bool made(F*f,Ref*out,char c){assert(f->new_count<11);if(!visit(f,c))return false;*out=f->null_result?(Ref){0}:ref(f,2+(int)f->new_count);f->new_count++;if(f->revoke)f->own=false;return true;}
static bool registry_map(void*v,Ref*out){F*f=v;assert(f->base_count==1);return made(f,out,'M');}
static bool registry_store(void*v,Ref r,Ref x){F*f=v;assert(eq(r,ref(f,0))&&eq(x,ref(f,2))&&f->base_count==1);if(!visit(f,'S'))return false;f->fields[0]=x;f->stores++;return true;}
static bool rigid_list(void*v,Ref*out){F*f=v;if(!made(f,out,'r'))return false;f->rigid_lists++;return true;}
static bool rigid_set(void*v,Ref*out){F*f=v;if(!made(f,out,'h'))return false;f->rigid_sets++;return true;}
static bool object_list(void*v,Ref*out){F*f=v;if(!made(f,out,'g'))return false;f->object_lists++;return true;}
static bool object_set(void*v,Ref*out){F*f=v;if(!made(f,out,'s'))return false;f->object_sets++;return true;}
static bool ints(void*v,int32_t cap,Ref*out){F*f=v;assert(cap==8);if(!made(f,out,'i'))return false;f->int_lists++;return true;}
static bool dictionary(void*v,Ref*out){F*f=v;if(!made(f,out,'d'))return false;f->maps++;return true;}
static bool mutex(void*v,Ref*out){F*f=v;if(!made(f,out,'m'))return false;f->mutexes++;return true;}
static bool store(void*v,Ref manager,MarvelOriginalCollisionCtorField k,Ref r){F*f=v;assert(eq(manager,ref(f,0))&&(unsigned)k==f->stores&&eq(r,ref(f,2+k))&&!f->base_count);if(!visit(f,(char)('A'+k)))return false;f->fields[k]=r;f->stores++;return true;}
static MarvelOriginalRegistryConstructorOps rops(F*f){return(MarvelOriginalRegistryConstructorOps){f,own_registry,base,registry_map,registry_store};}
static MarvelOriginalCollisionConstructorOps cops(F*f){return(MarvelOriginalCollisionConstructorOps){f,own_collision,rigid_list,rigid_set,object_list,object_set,ints,dictionary,mutex,store,base};}
static MarvelOriginalRepresentativeResult registry(F*f){
 MarvelOriginalRegistryConstructorOps o=rops(f);MarvelOriginalRegistryConstructorRef r={ref(f,0),ref(f,1)};return marvel_original_registry_construct(&r,&o);
}
static MarvelOriginalRepresentativeResult collision(F*f){
 MarvelOriginalCollisionConstructorOps o=cops(f);MarvelOriginalCollisionConstructorRef r={ref(f,0),ref(f,1)};return marvel_original_collision_manager_construct(&r,&o);
}
int main(void){
 F f={.own=true};assert(registry(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"BMS")&&f.base_count==1&&f.stores==1&&eq(f.fields[0],ref(&f,2)));unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x={.own=true,.fail=i};assert(registry(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.used==i);n++;}
 f=(F){.own=true};assert(collision(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"rAhBgCgDgEgFsGiHrIdJmKB")&&f.new_count==11&&f.stores==11&&f.base_count==1&&f.rigid_lists==2&&f.rigid_sets==1&&f.object_lists==4&&f.object_sets==1&&f.int_lists==1&&f.maps==1&&f.mutexes==1);
 for(unsigned i=0;i<11;i++)for(unsigned j=i+1;j<11;j++)assert(!eq(f.fields[i],f.fields[j]));
 n++;
 for(unsigned i=1;i<=f.used;i++){F x={.own=true,.fail=i};assert(collision(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.used==i);n++;}
 f=(F){.own=true,.null_result=true};assert(collision(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.stores&&!f.base_count);n++;
 f=(F){.own=true,.revoke=true};assert(collision(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.stores&&!f.base_count);n++;
 f=(F){.own=true,.null_result=true};assert(registry(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.stores&&f.base_count==1);n++;
 f=(F){.own=true};MarvelOriginalRegistryConstructorOps ro=rops(&f);MarvelOriginalRegistryConstructorRef rr={ref(&f,0),ref(&f,1)};rr.actual_constructor_occurrence.lifetime++;
 assert(marvel_original_registry_construct(&rr,&ro)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 f=(F){.own=true};MarvelOriginalCollisionConstructorOps co=cops(&f);MarvelOriginalCollisionConstructorRef cr={ref(&f,0),ref(&f,1)};cr.manager.lifetime++;
 assert(marvel_original_collision_manager_construct(&cr,&co)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original registry/collision logical constructor cases\n",n);
}
