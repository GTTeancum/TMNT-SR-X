#include "marvel_original_game_object_construction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[32];static const char empty[]="",idprop[]="ID",emptyprop[]="IsEmpty";
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static MarvelOriginalRepresentativeRef S(const char*s){return (MarvelOriginalRepresentativeRef){s,s?1u:0u};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[200];size_t n,fail,lose;bool own,bad_target,indexed;int zero3,priorities,clears,infos,writes,empty_reads;MarvelOriginalRepresentativeRef current;}F;
static F reset(void){F f={0};f.own=true;return f;}
static bool step(F*f,char c){f->trace[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,const MarvelOriginalGameObjectCtorRef*r){return ((F*)p)->own&&eq(r->object,R(0))&&eq(r->occurrence,R(1));}
#define B(name,code,value) static bool name(void*p,MarvelOriginalRepresentativeRef r,bool v){assert(eq(r,R(0))&&v==value);return step(p,code);}
B(active,'a',true) B(start,'b',true) B(focus,'h',true) B(flip,'f',false) B(dirty,'d',false)
B(mark,'m',false) B(locked,'l',false) B(hidden,'e',false) B(selected,'s',false) B(force,'Q',true) B(send,'q',false)
static bool scope(void*p,MarvelOriginalRepresentativeRef r,int32_t n){assert(eq(r,R(0))&&n==3);return step(p,'k');}
#define NEW(name,code,id) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(id);return step(p,code);}
NEW(hits,'H',2) NEW(now,'t',3) NEW(props,'p',6) NEW(children,'c',7)
#define WRITE(name,code,id) static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(0))&&eq(v,R(id)));return step(p,code);}
WRITE(whits,'I',2) WRITE(wtime,'T',3) WRITE(wpriority,'R',4) WRITE(woverride,'V',5) WRITE(wprops,'P',6) WRITE(wchildren,'C',7)
static bool object_ctor(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(0)));return step(p,'B');}
static bool zero3(void*p,MarvelOriginalScreenVec3*out){F*f=p;*out=(MarvelOriginalScreenVec3){(float)f->zero3++,0,0};return step(p,'z');}
static bool vec3(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalGameObjectCtorVecField field,MarvelOriginalScreenVec3 v){F*f=p;assert(eq(r,R(0))&&field==(MarvelOriginalGameObjectCtorVecField)(0x1839+f->zero3-1)&&v.x==(float)(f->zero3-1));return step(p,'w');}
static bool zero2(void*p,MarvelOriginalScreenVec2*out){*out=(MarvelOriginalScreenVec2){0,0};return step(p,'2');}
static bool sector(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenVec2 v){assert(eq(r,R(0))&&!v.x&&!v.y);return step(p,'S');}
static bool guid(void*p,MarvelOriginalGroupGuid*out){*out=(MarvelOriginalGroupGuid){0x11223344,0x5566,0x7788,{9,10,11,12,13,14,15,16}};return step(p,'g');}
static bool setid(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalGroupGuid v){assert(eq(r,R(0))&&v.a==0x11223344&&v.b==0x5566&&v.c==0x7788&&v.d[7]==16);return step(p,'G');}
static bool filename(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(0)));return step(p,'E');}
static bool newpriority(void*p,const MarvelOriginalGameObjectCtorRef*r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(own(p,r));*out=R(4+f->priorities++);return step(p,'n');}
static bool ownpriority(void*p,const MarvelOriginalGameObjectCtorRef*r,MarvelOriginalRepresentativeRef id){F*f=p;return own(p,r)&&eq(id,R(3+f->priorities));}
static bool ownid(void*p,MarvelOriginalRepresentativeRef id){F*f=p;return f->own&&eq(id,R(3+f->priorities));}
static bool indexed(void*p,MarvelOriginalRepresentativeRef id){return ownid(p,id)&&((F*)p)->indexed;}
static bool idbase(void*p,MarvelOriginalRepresentativeRef id){assert(ownid(p,id));return step(p,'o');}
static bool def(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){assert(ownid(p,id));out->token=R(8);return step(p,'D');}
static bool target(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionStringSetTarget*out){F*f=p;assert(ownid(p,id));*out=f->bad_target?MARVEL_ORIGINAL_COLLECTION_STRING_SET_BASE:MARVEL_ORIGINAL_COLLECTION_STRING_SET_RENDER_PRIORITY_ID;return step(p,'u');}
static bool clear(void*p,MarvelOriginalRepresentativeRef id,bool b){F*f=p;assert(ownid(p,id)&&!b);++f->clears;return step(p,'x');}
static bool info(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef v){F*f=p;assert(ownid(p,id)&&!v.object&&!v.lifetime);++f->infos;return step(p,'i');}
static bool writeid(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue v){F*f=p;assert(ownid(p,id)&&eq(v.token,R(8)));f->current=S(empty);++f->writes;return step(p,'Y');}
static bool property(void*p,MarvelOriginalCollectionProperty prop,MarvelOriginalRepresentativeRef*out){*out=S(prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?idprop:emptyprop);return step(p,prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'j':'J');}
static bool equal(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){*out=a.object&&b.object&&!strcmp(a.object,b.object);return step(p,'X');}
static bool current(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=p;assert(ownid(p,id));*out=f->current;return step(p,'y');}
static bool emptystring(void*p,MarvelOriginalRepresentativeRef*out){F*f=p;*out=S(empty);++f->empty_reads;return step(p,'0');}
static bool objecttype(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(0))&&eq(v,S(empty)));return step(p,'O');}
static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(0))&&eq(v,S(empty)));return step(p,'N');}
static bool initial(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenVec3 v){F*f=p;assert(eq(r,R(0))&&f->zero3==5&&v.x==4);return step(p,'A');}
int main(void){
 F f=reset();MarvelOriginalGameObjectCtorRef r={R(0),R(1)};
 MarvelOriginalParisObjectCtorOps base={&f,own,scope,focus,props,wprops,object_ctor};
 MarvelOriginalCollectionStringOps coll={.setter={.collection={.ctx=&f,.owns_collection_id=ownid,.write_id_value=writeid,.get_default_value=def}},.owns_string_raise=ownid,.get_property_literal=property,.source_string_equal=equal,.virtual_get_id=current,.resolve_virtual_set_target=target,.base_object_ctor=idbase,.owns_indexed_id=indexed,.owns_render_priority_id=ownid,.write_render_priority_cached=clear,.write_render_priority_info=info};
 MarvelOriginalGameObjectCtorOps o={&f,own,active,start,zero3,vec3,hits,whits,zero2,sector,guid,setid,filename,now,wtime,newpriority,ownpriority,&coll,wpriority,woverride,&base,flip,children,wchildren,dirty,emptystring,objecttype,name,mark,initial,locked,hidden,selected,force,send};
 MarvelOriginalGameObjectCtorBoundary out={0};
 T(marvel_original_paris_object_construct(&r,&base)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"khpPB"));
 f=reset();
 const char*trace="abzwzwzwzwHI2SgGEtTnoDuxiYjjXyJjXjjXyRnoDuxiYjjXyJjXjjXyVkhpPBfcCd0O0NmzAlesQq";
 T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_AWAIT_DISPOSED);
 if(strcmp(f.trace,trace))fprintf(stderr,"actual %s\n",f.trace);
 T(!strcmp(f.trace,trace)&&f.priorities==2&&f.clears==2&&f.infos==2&&f.writes==2&&f.empty_reads==2);
 T(out.method==9330&&out.call_il==0xf3&&out.callee==9358&&out.disposed&&eq(out.actual.object,R(0))&&eq(out.actual.occurrence,R(1)));
 for(size_t i=1;i<=strlen(trace);i++){f=reset();f.fail=i;out=(MarvelOriginalGameObjectCtorBoundary){0};T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE&&!out.method&&f.n==i&&!strncmp(f.trace,trace,i));f=reset();f.lose=i;T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE&&!out.method&&f.n==i&&!strncmp(f.trace,trace,i));}
 f=reset();f.bad_target=true;T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE&&f.trace[f.n-1]=='u');
 f=reset();f.indexed=true;T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE&&f.trace[f.n-1]=='n');
 f=reset();base.ctx=NULL;T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE&&f.trace[f.n-1]=='V');base.ctx=&f;
 f=reset();coll.setter.collection.ctx=NULL;T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE&&f.trace[f.n-1]=='T');coll.setter.collection.ctx=&f;
 f=reset();r.occurrence.lifetime++;T(marvel_original_game_object_construct_prefix(&r,&o,&out)==MARVEL_ORIGINAL_GO_CTOR_UNAVAILABLE&&!f.n);
 printf("PASS %u original GameObject2d constructor prefix checks\n",checks);
}
