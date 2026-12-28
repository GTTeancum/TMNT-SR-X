/* Existing exact parent constructor abstract provider, reused. */
#define main previous_r204_fixture_main
#include "verify-original-registry-collision-construction.c"
#undef main
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
typedef struct Combined{
    F f;int extra[32];unsigned child_count,child_completed;uint32_t type_spec;MarvelOriginalCollisionCtorField field;
    MarvelOriginalListOfUniqueRef current;Ref occurrence;bool bad_type,deny_child;
    MarvelOriginalListOfUniqueCtorOps childops;
}Combined;
static Ref xr(Combined*c,int i){return (Ref){&c->extra[i],(uint64_t)i+100};}
static bool own_unique(void*p,const MarvelOriginalListOfUniqueRef*r,Ref occ){Combined*c=p;return c->f.own&&!c->deny_child&&eq(r->collection,c->current.collection)&&eq(r->element_type,c->current.element_type)&&eq(occ,c->occurrence);}
static bool newlist(void*p,Ref type,Ref*out){Combined*c=p;assert(eq(type,c->current.element_type));*out=xr(c,2+(int)c->child_count*3);return visit(&c->f,'l');}
static bool wlist(void*p,Ref list,Ref value){Combined*c=p;assert(eq(list,c->current.collection)&&eq(value,xr(c,2+(int)c->child_count*3)));return visit(&c->f,'L');}
static bool newset(void*p,Ref type,Ref*out){Combined*c=p;assert(eq(type,c->current.element_type));*out=xr(c,3+(int)c->child_count*3);return visit(&c->f,'p');}
static bool wset(void*p,Ref list,Ref value){Combined*c=p;assert(eq(list,c->current.collection)&&eq(value,xr(c,3+(int)c->child_count*3)));return visit(&c->f,'P');}
static bool childbase(void*p,Ref list){Combined*c=p;assert(eq(list,c->current.collection));if(!visit(&c->f,'b'))return false;++c->child_completed;return true;}
static bool is_rigid(MarvelOriginalCollisionCtorField k){return k==MARVEL_ORIGINAL_COLLISION_CTOR_ACTIVE_RIGID_1FBE||k==MARVEL_ORIGINAL_COLLISION_CTOR_NEED_TEST_1FC8;}
static bool new_receiver(void*p,const MarvelOriginalCollisionConstructorRef*r,MarvelOriginalCollisionCtorField k,uint32_t ts,MarvelOriginalListOfUniqueRef*out,Ref*occ,const MarvelOriginalListOfUniqueCtorOps**ops){
 Combined*c=p;assert(own_collision(&c->f,r)&&(unsigned)k==c->f.new_count&&ts==(is_rigid(k)?1202u:1205u));
 Ref object;if(!made(&c->f,&object,is_rigid(k)?'r':'g'))return false;
 ++c->child_count;c->field=k;c->type_spec=ts;if(is_rigid(k))++c->f.rigid_lists;else ++c->f.object_lists;
 c->current=(MarvelOriginalListOfUniqueRef){object,xr(c,(ts==1202u?0:1)+(c->bad_type?28:0))};c->occurrence=xr(c,1+(int)c->child_count*3);
 *out=c->current;*occ=c->occurrence;*ops=&c->childops;return true;
}
static bool owns_receiver(void*p,const MarvelOriginalCollisionConstructorRef*r,MarvelOriginalCollisionCtorField k,uint32_t ts,const MarvelOriginalListOfUniqueRef*list,Ref occurrence){
 Combined*c=p;return own_collision(&c->f,r)&&k==c->field&&ts==c->type_spec&&eq(list->element_type,xr(c,ts==1202u?0:1))&&own_unique(p,list,occurrence);
}
static bool forbidden(void*p,Ref*out){(void)p;(void)out;assert(0&&"typed direct binding must not invoke old constructor callback");return false;}
static void reset(Combined*c){memset(c,0,sizeof *c);c->f.own=true;c->childops=(MarvelOriginalListOfUniqueCtorOps){c,own_unique,newlist,wlist,newset,wset,childbase};}
int main(void){
 Combined c;reset(&c);MarvelOriginalCollisionConstructorRef r={ref(&c.f,0),ref(&c.f,1)};
 MarvelOriginalCollisionUniqueCtorBinding binding={&c,new_receiver,owns_receiver};
 MarvelOriginalCollisionConstructorOps o=cops(&c.f);o.ctx=&c;o.new_list_unique_rigid_body=forbidden;o.new_list_unique_game_object=forbidden;o.unique_binding=&binding;
 const char*trace="rlLpPbAhBglLpPbCglLpPbDglLpPbEglLpPbFsGiHrlLpPbIdJmKB";
 T(marvel_original_collision_manager_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(c.f.trace,trace))fprintf(stderr,"actual %s\n",c.f.trace);
 T(!strcmp(c.f.trace,trace)&&c.child_count==6&&c.child_completed==6&&c.f.stores==11&&c.f.base_count==1&&c.f.rigid_lists==2&&c.f.object_lists==4);
 for(unsigned i=0;i<11;i++)for(unsigned j=i+1;j<11;j++)T(!eq(c.f.fields[i],c.f.fields[j]));
 for(size_t i=1;i<=strlen(trace);i++){reset(&c);c.f.fail=i;T(marvel_original_collision_manager_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&c.f.used==i&&!strncmp(c.f.trace,trace,i));}
 reset(&c);c.bad_type=true;T(marvel_original_collision_manager_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"r")&&!c.f.stores);
 reset(&c);c.deny_child=true;T(marvel_original_collision_manager_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"r")&&!c.f.stores);
 reset(&c);c.childops.ctx=NULL;T(marvel_original_collision_manager_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"r")&&!c.f.stores);
 reset(&c);c.f.revoke=true;T(marvel_original_collision_manager_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"r")&&!c.f.stores);
 reset(&c);binding.ctx=NULL;T(marvel_original_collision_manager_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!c.f.used);
 printf("PASS %u original CollisionManager direct ListOfUnique composition checks\n",checks);
}
