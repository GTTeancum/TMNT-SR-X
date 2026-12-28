#include "marvel_original_scene_constructor_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;typedef MarvelOriginalScreenVec2 V2;
typedef struct F{
 int id[48];bool own,empty_hud,editor,serializing,loading,enter_fail_acquired,enter_fail_unacquired,ready;
 unsigned new_objects,stored_objects,ready_writes,open_reads,locks,unlocks,adds,active_writes,context_reads,hud_uninits,hud_inits,hud_writes,used,fail;
 Ref hud;char trace[180];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns_scene(void*v,Ref s){F*f=v;return f->own&&eq(s,ref(f,0));}
static bool owns_ctor(void*v,const MarvelOriginalSceneConstructorRef*r){F*f=v;return owns_scene(v,r->scene)&&eq(r->actual_constructor_occurrence,ref(f,1));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool string_field(void*v,Ref s,MarvelOriginalSceneCtorStringField k){assert(owns_scene(v,s)&&k>=0&&k<=2);return visit(v,(char)('a'+k));}
static bool bool_field(void*v,Ref s,MarvelOriginalSceneCtorBoolField k,bool x){assert(owns_scene(v,s)&&x&&k>=0&&k<=4);return visit(v,(char)('0'+k));}
static bool new_obj(void*v,MarvelOriginalSceneCtorObjectField k,Ref*out){F*f=v;assert((unsigned)k==f->new_objects);if(!visit(f,'N'))return false;*out=ref(f,2+k);f->new_objects++;return true;}
static bool store_obj(void*v,Ref s,MarvelOriginalSceneCtorObjectField k,Ref x){F*f=v;assert(owns_scene(v,s)&&(unsigned)k==f->stored_objects&&eq(x,ref(f,2+k)));if(!visit(f,(char)('A'+k)))return false;f->stored_objects++;return true;}
static bool base(void*v,Ref s){assert(owns_scene(v,s));return visit(v,'C');}
static bool vector(void*v,float x,float y,V2*out){assert(!x&&!y);*out=(V2){x,y};return visit(v,'v');}
static bool offset(void*v,Ref s,V2 x){assert(owns_scene(v,s)&&!x.x&&!x.y);return visit(v,'o');}
static bool color(void*v,int32_t r,int32_t g,int32_t b,int32_t a,MarvelOriginalCameraColor*out){assert(r==6&&g==44&&b==58&&a==255);*out=(MarvelOriginalCameraColor){6,44,58,255};return visit(v,'k');}
static bool bg(void*v,Ref s,MarvelOriginalCameraColor c){assert(owns_scene(v,s)&&c.r==6&&c.g==44&&c.b==58&&c.a==255);return visit(v,'K');}
static bool camera_type(void*v,Ref s,int32_t x){assert(owns_scene(v,s)&&!x);return visit(v,'T');}
static bool started(void*v,Ref s,bool x){assert(owns_scene(v,s)&&!x);return visit(v,'S');}
static bool settings(void*v,Ref*out){F*f=v;*out=ref(f,15);return visit(f,'E');}
static bool defaulthud(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,15)));*out=ref(f,16);return visit(f,'d');}
static bool pfnull(void*v,Ref s){assert(owns_scene(v,s));return visit(v,'p');}
static bool speed(void*v,Ref s,float x){assert(owns_scene(v,s)&&x==1);return visit(v,'s');}
static bool tint(void*v,Ref s){assert(owns_scene(v,s));return visit(v,'t');}
static bool open_field(void*v,Ref*out){F*f=v;assert(f->open_reads<2);*out=ref(f,17+(int)f->open_reads++);return visit(f,'L');}
static bool enter(void*v,Ref l,bool*out){F*f=v;assert(eq(l,ref(f,17)));bool ok=visit(f,'l');*out=f->enter_fail_acquired||(!f->enter_fail_unacquired&&ok);if(*out)f->locks++;return ok&&!f->enter_fail_acquired&&!f->enter_fail_unacquired;}
static bool exit_lock(void*v,Ref l){F*f=v;assert(eq(l,ref(f,17)));f->unlocks++;return visit(f,'x');}
static bool loading(void*v,bool*out){F*f=v;*out=f->loading;return visit(f,'y');}
static bool context(void*v,Ref*out){F*f=v;*out=ref(f,19+(int)f->context_reads++);return visit(f,'Q');}
static bool serializing(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,19+(int)f->context_reads-1)));*out=f->serializing;return visit(f,'z');}
static bool add(void*v,Ref l,Ref s){F*f=v;assert(eq(l,ref(f,18))&&owns_scene(v,s));if(!visit(f,'+'))return false;f->adds++;return true;}
static bool active(void*v,Ref s){F*f=v;assert(owns_scene(v,s));if(!visit(f,'Z'))return false;f->active_writes++;return true;}
static bool hud(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=f->hud;return visit(f,'h');}
static bool hud_uninit(void*v,Ref r){F*f=v;assert(eq(r,ref(f,23))||eq(r,ref(f,24)));if(!visit(f,'U'))return false;f->hud_uninits++;return true;}
static bool hud_write(void*v,Ref s,Ref r){F*f=v;assert(owns_scene(v,s)&&(!r.object||eq(r,ref(f,24))));if(!visit(f,'H'))return false;f->hud=r;f->hud_writes++;return true;}
static bool nonempty(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,16)));*out=!f->empty_hud;return visit(f,'!');}
static bool type(void*v,Ref n,Ref*out){F*f=v;assert(eq(n,ref(f,16)));*out=ref(f,25);return visit(f,'Y');}
static bool activator(void*v,Ref t,Ref*out){F*f=v;assert(eq(t,ref(f,25)));*out=ref(f,24);return visit(f,'J');}
static bool cast(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,24)));*out=r;return visit(f,'j');}
static bool editor(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,19+(int)f->context_reads-1)));*out=f->editor;return visit(f,'e');}
static bool hud_init(void*v,Ref r){F*f=v;assert(eq(r,ref(f,24)));if(!visit(f,'I'))return false;f->hud_inits++;return true;}
static bool owns_ready(void*v,const MarvelOriginalSceneReadyRef*r){F*f=v;return f->own&&r->scene==&f->id[0]&&r->lifetime==1&&r->ready_backing==&f->ready;}
static bool get_ready(void*v,const MarvelOriginalSceneReadyRef*r,bool*out){F*f=v;assert(owns_ready(v,r));*out=f->ready;return visit(f,'r');}
static bool set_ready(void*v,const MarvelOriginalSceneReadyRef*r,bool x){F*f=v;assert(owns_ready(v,r)&&!x);if(!visit(f,'F'))return false;f->ready_writes++;f->ready=x;return true;}
static MarvelOriginalSceneConstructorOps ops(F*f){return (MarvelOriginalSceneConstructorOps){f,owns_ctor,string_field,bool_field,new_obj,store_obj,base,vector,offset,color,bg,camera_type,started,settings,defaulthud,pfnull,speed,tint,open_field,enter,exit_lock,loading,context,serializing,add,active};}
static MarvelOriginalSceneHudTypeOps hops(F*f){return (MarvelOriginalSceneHudTypeOps){f,owns_scene,hud,hud_uninit,hud_write,nonempty,type,activator,cast,context,editor,serializing,hud_init};}
static MarvelOriginalSceneCtorPrefixResult run(F*f){
 MarvelOriginalSceneConstructorOps o=ops(f);MarvelOriginalSceneHudTypeOps h=hops(f);MarvelOriginalSceneConstructorRef r={ref(f,0),ref(f,1)};
 MarvelOriginalSceneReadyOwner owner={0};MarvelOriginalSceneReadyRef rr={&f->id[0],&f->ready,1};MarvelOriginalSceneReadyOps ro={f,owns_ready,get_ready,set_ready};
 return marvel_original_scene_constructor_prefix(&r,&o,&h,&owner,&rr,&ro);
}
static unsigned check(F seed,const char*trace){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_AWAITING_EMPTY_PIXEL);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s\n",f.trace);assert(false);}
 assert(f.stored_objects==13&&f.ready_writes==1&&!f.ready&&f.adds==(unsigned)(!f.loading&&!f.serializing)&&f.active_writes==f.adds&&f.locks==1&&f.unlocks==1&&f.hud_inits==(unsigned)(!f.empty_hud&&f.editor&&!f.serializing));
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&x.locks==x.unlocks);n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.empty_hud=true},"aNANBb0NCNDNENFNG1234NHNIcCvokKTSNJHEdh!psNKNLNMFtLlyQzL+Zx");
 n+=check((F){.own=true,.editor=true,.serializing=true},"aNANBb0NCNDNENFNG1234NHNIcCvokKTSNJHEdh!YJjHQeQzpsNKNLNMFtLlyQzx");
 n+=check((F){.own=true,.loading=true,.editor=true},"aNANBb0NCNDNENFNG1234NHNIcCvokKTSNJHEdh!YJjHQeQzhIpsNKNLNMFtLlyx");
 F f={.own=true,.empty_hud=true,.enter_fail_acquired=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&f.locks==1&&f.unlocks==1&&!f.active_writes);n++;
 f=(F){.own=true,.empty_hud=true,.enter_fail_unacquired=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE&&!f.locks&&!f.unlocks&&!f.active_writes);n++;
 f=(F){.own=true,.editor=true};f.hud=ref(&f,23);MarvelOriginalSceneHudTypeOps h=hops(&f);
 assert(marvel_original_scene_set_hud_type(ref(&f,0),&h,ref(&f,16))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.hud_uninits==1&&f.hud_inits==1&&f.hud_writes==2&&!strcmp(f.trace,"hhUH!YJjHQeQzhI"));n++;
 f=(F){.own=true,.empty_hud=true};f.hud=ref(&f,23);h=hops(&f);
 assert(marvel_original_scene_set_hud_type(ref(&f,0),&h,ref(&f,16))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.hud_uninits==1&&!f.hud.object&&!f.hud_inits&&!strcmp(f.trace,"hhUH!"));n++;
 printf("PASS %u original Scene constructor/HUD source cases (no actual constructor return)\n",n);
}
