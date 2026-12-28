#define main previous_r203_fixture_main
#include "verify-original-scene-constructor-prefix.c"
#undef main
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
typedef struct Combined{
 F f;int extra[100];bool deny_registry,deny_collision,bad_unique;
 unsigned registry_done,collision_news,collision_stores,collision_done,unique_done;
 MarvelOriginalRegistryConstructorRef registry_ref;
 MarvelOriginalCollisionConstructorRef collision_ref;
 MarvelOriginalListOfUniqueRef unique_ref;Ref unique_occ;
 MarvelOriginalCollisionCtorField unique_field;uint32_t unique_type;
 MarvelOriginalRegistryConstructorOps registry_ops;
 MarvelOriginalCollisionConstructorOps collision_ops;
 MarvelOriginalCollisionUniqueCtorBinding unique_binding;
 MarvelOriginalListOfUniqueCtorOps unique_ops;
}Combined;
static Ref xr(Combined*c,int i){return (Ref){c->extra+i,(uint64_t)i+100};}
static bool original_other(void*p,MarvelOriginalSceneCtorObjectField k,Ref*out){assert(k!=MSCTOR_REGISTRY_1F34&&k!=MSCTOR_COLLISION_MANAGER_1F2B);return new_obj(p,k,out);}
static bool own_registry_child(void*p,const MarvelOriginalRegistryConstructorRef*r){Combined*c=p;return c->f.own&&!c->deny_registry&&eq(r->registry,c->registry_ref.registry)&&eq(r->actual_constructor_occurrence,c->registry_ref.actual_constructor_occurrence);}
static bool registry_new(void*p,const MarvelOriginalSceneConstructorRef*r,MarvelOriginalRegistryConstructorRef*out,const MarvelOriginalRegistryConstructorOps**ops){
 Combined*c=p;assert(owns_ctor(p,r)&&c->f.new_objects==MSCTOR_REGISTRY_1F34);if(!visit(p,'N'))return false;
 c->registry_ref=(MarvelOriginalRegistryConstructorRef){ref(&c->f,2+(int)c->f.new_objects++),xr(c,2)};
 *out=c->registry_ref;*ops=&c->registry_ops;return true;
}
static bool registry_qualified(void*p,const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalRegistryConstructorRef*child){return owns_ctor(p,r)&&own_registry_child(p,child);}
static bool registry_base(void*p,Ref r){Combined*c=p;assert(eq(r,c->registry_ref.registry));return visit(p,'b');}
static bool registry_map(void*p,Ref*out){*out=xr(p,3);return visit(p,'m');}
static bool registry_store(void*p,Ref r,Ref v){Combined*c=p;assert(eq(r,c->registry_ref.registry)&&eq(v,xr(c,3)));if(!visit(p,'w'))return false;++c->registry_done;return true;}
static bool own_collision_child(void*p,const MarvelOriginalCollisionConstructorRef*r){Combined*c=p;return c->f.own&&!c->deny_collision&&eq(r->manager,c->collision_ref.manager)&&eq(r->actual_constructor_occurrence,c->collision_ref.actual_constructor_occurrence);}
static bool collision_new(void*p,const MarvelOriginalSceneConstructorRef*r,MarvelOriginalCollisionConstructorRef*out,const MarvelOriginalCollisionConstructorOps**ops){
 Combined*c=p;assert(owns_ctor(p,r)&&c->f.new_objects==MSCTOR_COLLISION_MANAGER_1F2B);if(!visit(p,'N'))return false;
 c->collision_ref=(MarvelOriginalCollisionConstructorRef){ref(&c->f,2+(int)c->f.new_objects++),xr(c,4)};
 *out=c->collision_ref;*ops=&c->collision_ops;return true;
}
static bool collision_qualified(void*p,const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalCollisionConstructorRef*child){return owns_ctor(p,r)&&own_collision_child(p,child);}
static bool collision_alloc(Combined*c,char code,Ref*out){if(!visit(&c->f,code))return false;*out=xr(c,10+(int)c->collision_news++);return true;}
static bool new_rigid_set(void*p,Ref*out){return collision_alloc(p,'h',out);}
static bool new_object_set(void*p,Ref*out){return collision_alloc(p,'s',out);}
static bool new_ints(void*p,int32_t n,Ref*out){assert(n==8);return collision_alloc(p,'i',out);}
static bool new_dict(void*p,Ref*out){return collision_alloc(p,'d',out);}
static bool new_mutex(void*p,Ref*out){return collision_alloc(p,'m',out);}
static bool forbidden_unique(void*p,Ref*out){(void)p;(void)out;assert(0&&"no legacy unique list fallback");return false;}
static bool col_store(void*p,Ref r,MarvelOriginalCollisionCtorField k,Ref v){Combined*c=p;assert(eq(r,c->collision_ref.manager)&&(unsigned)k==c->collision_stores&&eq(v,xr(c,10+k)));if(!visit(p,(char)('A'+k)))return false;++c->collision_stores;return true;}
static bool col_base(void*p,Ref r){Combined*c=p;assert(eq(r,c->collision_ref.manager)&&c->collision_stores==11);if(!visit(p,'B'))return false;++c->collision_done;return true;}
static bool rigid(MarvelOriginalCollisionCtorField k){return k==MARVEL_ORIGINAL_COLLISION_CTOR_ACTIVE_RIGID_1FBE||k==MARVEL_ORIGINAL_COLLISION_CTOR_NEED_TEST_1FC8;}
static bool unique_owned(void*p,const MarvelOriginalListOfUniqueRef*r,Ref occ){Combined*c=p;return c->f.own&&eq(r->collection,c->unique_ref.collection)&&eq(r->element_type,c->unique_ref.element_type)&&eq(occ,c->unique_occ);}
static bool unique_new(void*p,const MarvelOriginalCollisionConstructorRef*r,MarvelOriginalCollisionCtorField k,uint32_t ts,MarvelOriginalListOfUniqueRef*out,Ref*occ,const MarvelOriginalListOfUniqueCtorOps**ops){
 Combined*c=p;assert(own_collision_child(p,r)&&(unsigned)k==c->collision_news&&ts==(rigid(k)?1202u:1205u));Ref object;
 if(!collision_alloc(c,rigid(k)?'r':'g',&object))return false;
 c->unique_field=k;c->unique_type=ts;c->unique_ref=(MarvelOriginalListOfUniqueRef){object,xr(c,(ts==1202u?0:1)+(c->bad_unique?80:0))};c->unique_occ=xr(c,30+k);
 *out=c->unique_ref;*occ=c->unique_occ;*ops=&c->unique_ops;return true;
}
static bool unique_qualified(void*p,const MarvelOriginalCollisionConstructorRef*r,MarvelOriginalCollisionCtorField k,uint32_t ts,const MarvelOriginalListOfUniqueRef*l,Ref occ){
 Combined*c=p;return own_collision_child(p,r)&&k==c->unique_field&&ts==c->unique_type&&eq(l->element_type,xr(c,ts==1202u?0:1))&&unique_owned(p,l,occ);
}
static bool new_list(void*p,Ref type,Ref*out){Combined*c=p;assert(eq(type,c->unique_ref.element_type));*out=xr(c,50+2*c->unique_field);return visit(p,'l');}
static bool store_list(void*p,Ref list,Ref value){Combined*c=p;assert(eq(list,c->unique_ref.collection)&&eq(value,xr(c,50+2*c->unique_field)));return visit(p,'L');}
static bool new_set(void*p,Ref type,Ref*out){Combined*c=p;assert(eq(type,c->unique_ref.element_type));*out=xr(c,51+2*c->unique_field);return visit(p,'p');}
static bool store_set(void*p,Ref list,Ref value){Combined*c=p;assert(eq(list,c->unique_ref.collection)&&eq(value,xr(c,51+2*c->unique_field)));return visit(p,'P');}
static bool unique_base(void*p,Ref list){Combined*c=p;assert(eq(list,c->unique_ref.collection));if(!visit(p,'b'))return false;++c->unique_done;return true;}
static void reset(Combined*c){
 memset(c,0,sizeof*c);c->f.own=true;c->f.empty_hud=true;c->f.loading=true;
 c->registry_ops=(MarvelOriginalRegistryConstructorOps){c,own_registry_child,registry_base,registry_map,registry_store};
 c->unique_ops=(MarvelOriginalListOfUniqueCtorOps){c,unique_owned,new_list,store_list,new_set,store_set,unique_base};
 c->unique_binding=(MarvelOriginalCollisionUniqueCtorBinding){c,unique_new,unique_qualified};
 c->collision_ops=(MarvelOriginalCollisionConstructorOps){c,own_collision_child,forbidden_unique,new_rigid_set,forbidden_unique,new_object_set,new_ints,new_dict,new_mutex,col_store,col_base,&c->unique_binding};
}
static MarvelOriginalSceneCtorPrefixResult composed_run(Combined*c){
 MarvelOriginalSceneConstructorOps o=ops(&c->f);o.ctx=c;o.new_source_object=original_other;
 MarvelOriginalSceneCollectionCtorBinding binding={c,registry_new,registry_qualified,collision_new,collision_qualified};o.collection_ctor_binding=&binding;
 MarvelOriginalSceneHudTypeOps h=hops(&c->f);h.ctx=c;MarvelOriginalSceneConstructorRef r={ref(&c->f,0),ref(&c->f,1)};
 MarvelOriginalSceneReadyOwner owner={0};MarvelOriginalSceneReadyRef rr={&c->f.id[0],&c->f.ready,1};MarvelOriginalSceneReadyOps ro={c,owns_ready,get_ready,set_ready};
 return marvel_original_scene_constructor_prefix(&r,&o,&h,&owner,&rr,&ro);
}
int main(void){
 Combined c;reset(&c);
 const char*trace="aNANBb0NCNDNENFNG1234NbmwHNIcCvokKTSNJHEdh!psNKNLNrlLpPbAhBglLpPbCglLpPbDglLpPbEglLpPbFsGiHrlLpPbIdJmKBMFtLlyx";
 T(composed_run(&c)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_AWAITING_EMPTY_PIXEL);
 if(strcmp(c.f.trace,trace))fprintf(stderr,"actual %s\n",c.f.trace);
 T(!strcmp(c.f.trace,trace)&&c.registry_done==1&&c.collision_done==1&&c.unique_done==6&&c.f.stored_objects==13&&c.collision_stores==11&&c.f.ready_writes==1&&!c.f.active_writes&&!c.f.hud_inits);
 for(unsigned i=1;i<=c.f.used;i++){Combined x;reset(&x);x.f.fail=i;T(composed_run(&x)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&x.f.locks==x.f.unlocks);}
 reset(&c);c.deny_registry=true;T(composed_run(&c)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&c.f.stored_objects==7&&c.registry_done==0);
 reset(&c);c.deny_collision=true;T(composed_run(&c)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&c.f.stored_objects==12&&c.collision_done==0&&!c.f.ready_writes);
 reset(&c);c.bad_unique=true;T(composed_run(&c)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&c.f.stored_objects==12&&c.collision_stores==0&&!c.f.ready_writes);
 reset(&c);c.collision_ops.ctx=NULL;T(composed_run(&c)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&c.f.stored_objects==12&&!c.f.ready_writes);
 reset(&c);c.registry_ops.ctx=NULL;T(composed_run(&c)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&c.f.stored_objects==7);
 printf("PASS %u original Scene direct collection constructor composition checks\n",checks);
}
