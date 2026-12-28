#include "marvel_original_collision_manager_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int id[20];bool own,editor,duplicate,revoke,null_value;unsigned values,iter,active_clears,value_clears,actor_field_reads,actor_clears,opened,disposed,updates,tests,peak,total,count,used,fail;
 char trace[96];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,0));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool active(void*v,Ref m,Ref*out){F*f=v;assert(owns(v,m));*out=ref(f,1);return visit(f,'A');}
static bool clear_rigid(void*v,Ref r){F*f=v;if(eq(r,ref(f,1))){if(!visit(f,'a'))return false;f->active_clears++;return true;}
 assert(eq(r,ref(f,5))||eq(r,ref(f,6))||eq(r,ref(f,7)));if(!visit(f,'c'))return false;f->value_clears++;if(f->revoke)f->own=false;return true;}
static bool cache(void*v,Ref m,Ref*out){F*f=v;assert(owns(v,m));*out=ref(f,2);return visit(f,'C');}
static bool values(void*v,Ref d,Ref*out){F*f=v;assert(eq(d,ref(f,2)));*out=ref(f,3);return visit(f,'V');}
static bool en(void*v,Ref c,Ref*out){F*f=v;assert(eq(c,ref(f,3)));if(!visit(f,'E'))return false;f->opened++;*out=ref(f,4);return true;}
static bool next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,4)));*out=f->iter++<f->values;return visit(f,'n');}
static bool current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,4))&&f->iter>0&&f->iter<=3);*out=f->null_value?(Ref){0}:ref(f,f->duplicate?5:4+(int)f->iter);return visit(f,'i');}
static bool dispose(void*v,Ref e){F*f=v;assert(eq(e,ref(f,4)));f->disposed++;return visit(f,'D');}
static bool actor_field(void*v,Ref m,MarvelOriginalCollisionActorCacheField k,Ref*out){F*f=v;assert(owns(v,m)&&(unsigned)k==f->actor_field_reads);*out=ref(f,8+k);if(!visit(f,(char)('0'+k)))return false;f->actor_field_reads++;return true;}
static bool actor_clear(void*v,Ref r){F*f=v;assert(eq(r,ref(f,8+(int)f->actor_clears)));if(!visit(f,'k'))return false;f->actor_clears++;return true;}
static bool peak(void*v,Ref m,double x){F*f=v;assert(owns(v,m)&&x==0.0);if(!visit(f,'P'))return false;f->peak++;return true;}
static bool total(void*v,Ref m,double x){F*f=v;assert(owns(v,m)&&x==0.0);if(!visit(f,'T'))return false;f->total++;return true;}
static bool count(void*v,Ref m,int32_t x){F*f=v;assert(owns(v,m)&&x==0);if(!visit(f,'N'))return false;f->count++;return true;}
static bool context(void*v,Ref*out){F*f=v;*out=ref(f,12);return visit(f,'K');}
static bool editor(void*v,Ref c,bool*out){F*f=v;assert(eq(c,ref(f,12)));*out=f->editor;return visit(f,'e');}
static bool update(void*v,Ref m){F*f=v;assert(owns(v,m)&&!f->editor);if(!visit(f,'U'))return false;f->updates++;return true;}
static bool test(void*v,Ref m){F*f=v;assert(owns(v,m)&&!f->editor&&f->updates==1);if(!visit(f,'B'))return false;f->tests++;return true;}
static MarvelOriginalCollisionResetOps ops(F*f){return (MarvelOriginalCollisionResetOps){f,owns,active,clear_rigid,cache,values,en,next,current,dispose,actor_field,actor_clear,peak,total,count,context,editor,update,test};}
static unsigned check(F seed,const char*trace){
 F f=seed;MarvelOriginalCollisionResetOps o=ops(&f);
 assert(marvel_original_collision_manager_reset(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace));
 assert(f.active_clears==1&&f.value_clears==f.values&&f.actor_clears==4&&f.peak==1&&f.total==1&&f.count==1&&f.updates==(unsigned)!f.editor&&f.tests==(unsigned)!f.editor&&f.disposed==1);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;++i){F x=seed;x.fail=i;o=ops(&x);assert(marvel_original_collision_manager_reset(ref(&x,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.disposed==x.opened);n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.values=3},"AaCVEnicnicnicnD0k1k2k3kPTNKeUB");
 n+=check((F){.own=true,.editor=true,.values=2,.duplicate=true},"AaCVEnicnicnD0k1k2k3kPTNKe");
 n+=check((F){.own=true,.editor=true},"AaCVEnD0k1k2k3kPTNKe");
 F f={.own=true,.values=1,.null_value=true};MarvelOriginalCollisionResetOps o=ops(&f);assert(marvel_original_collision_manager_reset(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.disposed==1&&!f.actor_clears);n++;
 f=(F){.own=true,.values=1,.revoke=true};o=ops(&f);assert(marvel_original_collision_manager_reset(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.disposed==1&&!f.actor_clears);n++;
 f=(F){.own=true};o=ops(&f);Ref stale=ref(&f,0);stale.lifetime++;assert(marvel_original_collision_manager_reset(stale,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original collision manager reset cases\n",n);
}
