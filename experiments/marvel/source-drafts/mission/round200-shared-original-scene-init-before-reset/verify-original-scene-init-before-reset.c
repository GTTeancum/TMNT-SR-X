#include "marvel_original_scene_init_before_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int id[32];bool own,deny_view,fail_acquired;
 unsigned values,index,opened,closed,maps,adds,new_lists,used,fail,view_checks,locks,unlocks,obj_open,obj_close,obj_next,unregisters,registers;
 Ref actor_scene;MarvelOriginalGameObjectSceneOps actor;char trace[128];
}F;
static Ref ref(F*f,int n){return(Ref){&f->id[n],(uint64_t)n+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool owns_collision(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,0));}
static bool map(void*v,Ref r,Ref*out){F*f=v;assert(owns_collision(v,r));*out=ref(f,1);f->maps++;return visit(f,'M');}
static bool clear(void*v,Ref r){F*f=v;assert(eq(r,ref(f,1)));return visit(f,'C');}
static bool type(void*v,Ref*out){F*f=v;*out=ref(f,2);return visit(f,'T');}
static bool values(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,2)));*out=ref(f,3);return visit(f,'V');}
static bool cast(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,3)));*out=ref(f,4);return visit(f,'X');}
static bool en(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,4)));if(!visit(f,'E'))return false;f->opened++;*out=ref(f,5);return true;}
static bool next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,5)));*out=f->index++<f->values;return visit(f,'n');}
static int32_t flag(unsigned i){const int32_t a[]={0,1,32};assert(i<3);return a[i];}
static bool current(void*v,Ref e,int32_t*out){F*f=v;assert(eq(e,ref(f,5))&&f->index>0&&f->index<=3);*out=flag(f->index-1);return visit(f,'i');}
static bool new_list(void*v,Ref*out){F*f=v;assert(f->new_lists<3);*out=ref(f,6+(int)f->new_lists);if(!visit(f,'N'))return false;f->new_lists++;return true;}
static bool add(void*v,Ref m,int32_t x,Ref l){F*f=v;assert(eq(m,ref(f,1))&&x==flag(f->adds)&&eq(l,ref(f,6+(int)f->adds)));if(!visit(f,'A'))return false;f->adds++;return true;}
static bool dispose(void*v,Ref r){F*f=v;assert(eq(r,ref(f,5)));f->closed++;return visit(f,'D');}
static MarvelOriginalCollisionInitOps cops(F*f){return(MarvelOriginalCollisionInitOps){f,owns_collision,map,clear,type,values,cast,en,next,current,dispose,new_list,add};}
static unsigned check_collision(F seed,const char*trace){
 F f=seed;MarvelOriginalCollisionInitOps o=cops(&f);assert(marvel_original_collision_manager_init(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.adds==f.values&&f.new_lists==f.values&&f.maps==f.values+1&&f.closed==1);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;o=cops(&x);assert(marvel_original_collision_manager_init(ref(&x,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.opened==x.closed);n++;}
 return n;
}
/* Abstract Init occurrence for neutral rebind only, not root or actual
 * view completion; no pre-Reset continuation called with good receipt. */
static bool owns_init(void*v,const MarvelOriginalSceneInitPrefixRef*r){F*f=v;return f->own&&eq(r->scene,ref(f,10))&&eq(r->actual_init_occurrence,ref(f,11));}
static bool owns_view(void*v,const MarvelOriginalSceneInitPrefixRef*r,const MarvelOriginalSceneInitViewReceipt*s){F*f=v;assert(owns_init(v,r)&&eq(s->actual_view_resource_occurrence,ref(f,12)));f->view_checks++;return !f->deny_view;}
static bool mutex(void*v,Ref s,Ref*out){F*f=v;assert(eq(s,ref(f,10)));*out=ref(f,15);return visit(f,'L');}
static bool enter(void*v,Ref m,bool*out){F*f=v;assert(eq(m,ref(f,15)));bool ok=visit(f,'l');*out=f->fail_acquired||ok;if(*out)f->locks++;return ok&&!f->fail_acquired;}
static bool exit_lock(void*v,Ref m){F*f=v;assert(eq(m,ref(f,15)));f->unlocks++;return visit(f,'x');}
static bool objects(void*v,Ref s,Ref*out){F*f=v;assert(eq(s,ref(f,10)));*out=ref(f,16);return visit(f,'O');}
static bool obj_en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,16)));if(!visit(f,'E'))return false;f->obj_open++;*out=ref(f,17);return true;}
static bool obj_next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,17)));*out=f->obj_next++==0;return visit(f,'n');}
static bool obj_current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,17)));*out=ref(f,18);return visit(f,'c');}
static bool obj_dispose(void*v,Ref e){F*f=v;assert(eq(e,ref(f,17)));f->obj_close++;return visit(f,'D');}
static bool actor_get(void*v,Ref d,Ref*out){F*f=v;assert(eq(d,ref(f,18)));*out=ref(f,19);return visit(f,'a');}
static bool owns_actor(void*v,Ref a){F*f=v;return f->own&&eq(a,ref(f,19));}
static bool field(void*v,Ref a,Ref*out){F*f=v;assert(owns_actor(v,a));*out=f->actor_scene;return visit(f,'s');}
static bool unreg(void*v,Ref a,bool value){F*f=v;assert(owns_actor(v,a)&&!value);if(!visit(f,'U'))return false;f->unregisters++;return true;}
static bool store(void*v,Ref a,Ref s){F*f=v;assert(owns_actor(v,a)&&eq(s,ref(f,10)));if(!visit(f,'T'))return false;f->actor_scene=s;return true;}
static bool guid(void*v,Ref a,MarvelOriginalGroupGuid*out){assert(owns_actor(v,a));*out=(MarvelOriginalGroupGuid){.a=7};return visit(v,'I');}
static bool reg(void*v,Ref a,MarvelOriginalGroupGuid id){F*f=v;assert(owns_actor(v,a)&&id.a==7);if(!visit(f,'R'))return false;f->registers++;return true;}
static bool actor_bind(void*v,Ref a,const MarvelOriginalGameObjectSceneOps**out){F*f=v;assert(owns_actor(v,a));*out=&f->actor;return visit(f,'b');}
static bool rebind_only(F*f){
 f->actor=(MarvelOriginalGameObjectSceneOps){f,owns_actor,field,unreg,store,guid,reg};f->actor_scene=ref(f,10);
 MarvelOriginalSceneInitPrefixRef r={ref(f,10),ref(f,11)};MarvelOriginalSceneInitBeforeResetOps o={.ctx=f,.owns_init_occurrence=owns_init};
 MarvelOriginalSceneInitRebindAuthority auth={&r,&o};
 MarvelOriginalSceneObjectRebindOps b={f,&auth,msibr_rebind_owned,mutex,enter,exit_lock,objects,obj_en,obj_next,obj_current,obj_dispose,actor_get,actor_bind};
 return marvel_original_scene_rebind_objects(r.scene,&b);
}
int main(void){
 unsigned n=check_collision((F){.own=true,.values=3},"MCTVXEniMNAniMNAniMNAnD"); /* expected full sequence below */
 n+=check_collision((F){.own=true},"MCTVXEnD");
 F f={.own=true};assert(rebind_only(&f)&&f.locks==1&&f.unlocks==1&&f.obj_open==1&&f.obj_close==1&&f.unregisters==1&&f.registers==1&&!strcmp(f.trace,"LlOEncaabsUTsIRnDx"));n++;
 unsigned used=f.used;
 for(unsigned i=1;i<=used;i++){F x={.own=true,.fail=i};assert(!rebind_only(&x)&&x.locks==x.unlocks&&x.obj_open==x.obj_close);n++;}
 f=(F){.own=true,.fail_acquired=true};assert(!rebind_only(&f)&&f.locks==1&&f.unlocks==1&&!f.obj_open);n++;
 f=(F){.own=true};MarvelOriginalSceneInitPrefixRef r={ref(&f,10),ref(&f,11)};
 MarvelOriginalSceneInitBeforeResetOps o={.ctx=&f,.owns_init_occurrence=owns_init,.owns_actual_view_completion=owns_view};
 MarvelOriginalSceneInitViewReceipt v={.scene=r.scene,.actual_init_occurrence=r.actual_init_occurrence,.actual_view_resource_occurrence=ref(&f,12),.actual_hud_views=ref(&f,13),.actual_wipe_views=ref(&f,14),.original_method=13169,.begin_il=0x0055,.end_il=0x0128,.source_completed=true};
 assert(marvel_original_scene_init_view_receipt_qualifies(&r,&o,&v)&&f.view_checks==1&&!f.used);n++;
#define BAD(change) do{MarvelOriginalSceneInitViewReceipt x=v;change;unsigned c=f.view_checks;assert(!marvel_original_scene_init_view_receipt_qualifies(&r,&o,&x)&&f.view_checks==c);n++;}while(0)
 BAD(x.scene.lifetime++);BAD(x.actual_init_occurrence.lifetime++);BAD(x.actual_view_resource_occurrence=(Ref){0});BAD(x.actual_view_resource_occurrence=r.actual_init_occurrence);BAD(x.actual_hud_views=(Ref){0});BAD(x.actual_wipe_views=x.actual_hud_views);BAD(x.original_method=13172);BAD(x.begin_il=0x0047);BAD(x.end_il=0x013b);BAD(x.source_completed=false);
#undef BAD
 f.deny_view=true;assert(marvel_original_scene_init_before_reset(&r,&o,&v)==MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_UNAVAILABLE&&!f.used);n++;
 assert(marvel_original_scene_init_before_reset(&r,&o,NULL)==MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original Init dependency/receipt cases (no full logical segment or source Reset return)\n",n);
}
