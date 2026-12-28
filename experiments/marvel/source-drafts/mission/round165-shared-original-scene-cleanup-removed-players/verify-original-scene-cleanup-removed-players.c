#include "marvel_original_scene_cleanup_removed_players.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[32];MarvelOriginalCleanupPlayersRef r;MarvelOriginalRemovePlayerOps provider;
 unsigned n,di,li,added,present,used,failed,removed;
 Ref keys[3];bool own,enabled,d_entered,d_disposed,l_entered,l_disposed,wrong_bind,body_entered,body_disposed;
 char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,const MarvelOriginalCleanupPlayersRef *r){F *f=v;return f->own&&eq(r->scene,f->r.scene)&&eq(r->dictionary,f->r.dictionary)&&r->can_cleanup_backing==f->r.can_cleanup_backing;}
static bool event(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool gate(void *v,const MarvelOriginalCleanupPlayersRef *r,bool *out){F *f=v;assert(owns(v,r));*out=f->enabled;return event(f,'G');}
static bool new_list(void *v,Ref *out){F *f=v;*out=ref(f,3);return event(f,'L');}
static bool de(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,1)));*out=ref(f,4);f->d_entered=event(f,'E');return f->d_entered;}
static bool dn(void *v,Ref a,bool *more){F *f=v;assert(eq(a,ref(f,4)));*more=f->di<f->n;if(*more)++f->di;return event(f,'N');}
static bool dc(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,4))&&f->di);*out=ref(f,5+f->di);return event(f,'C');}
static bool key(void *v,Ref pair,Ref *out){F *f=v;assert(eq(pair,ref(f,5+f->di)));*out=ref(f,9+f->di);return event(f,'K');}
static bool manager(void *v,Ref *out){F *f=v;*out=ref(f,13+f->di);return event(f,'M');}
static bool players(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,13+f->di)));*out=ref(f,17+f->di);return event(f,'P');}
static bool contains(void *v,Ref a,Ref key,bool *out){F *f=v;assert(eq(a,ref(f,17+f->di))&&eq(key,ref(f,9+f->di)));*out=(f->present&(1u<<(f->di-1)))!=0;return event(f,'T');}
static bool add(void *v,Ref l,Ref a){F *f=v;assert(eq(l,ref(f,3))&&eq(a,ref(f,9+f->di))&&f->added<3);if(!event(f,'A'))return false;f->keys[f->added++]=a;return true;}
static bool dd(void *v,Ref a){F *f=v;assert(eq(a,ref(f,4))&&!f->d_disposed);f->d_disposed=true;return event(f,'F');}
static bool le(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,3))&&f->d_disposed);*out=ref(f,21);f->l_entered=event(f,'e');return f->l_entered;}
static bool ln(void *v,Ref a,bool *more){F *f=v;assert(eq(a,ref(f,21)));*more=f->li<f->added;if(*more)++f->li;return event(f,'n');}
static bool lc(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,21))&&f->li);*out=f->keys[f->li-1];return event(f,'c');}
static bool ld(void *v,Ref a){F *f=v;assert(eq(a,ref(f,21))&&!f->l_disposed);f->l_disposed=true;return event(f,'f');}
static bool remove_owns(void *v,const MarvelOriginalScenePlayersRef *r){F *f=v;return f->own&&f->d_disposed&&eq(r->scene,f->r.scene)&&eq(r->dictionary,f->r.dictionary)&&eq(r->player_info,f->keys[f->li-1]);}
static bool remove_contains(void *v,const MarvelOriginalScenePlayersRef *r,bool *found){F *f=v;assert(remove_owns(v,r));*found=f->li==1;return event(f,'h');}
static bool remove_item(void *v,const MarvelOriginalScenePlayersRef *r,Ref *out){F *f=v;assert(remove_owns(v,r));*out=ref(f,22);return event(f,'i');}
static bool body_en(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,22)));*out=ref(f,23);f->body_entered=event(f,'b');return f->body_entered;}
static bool body_next(void *v,Ref e,bool *out){F *f=v;assert(eq(e,ref(f,23)));*out=false;return event(f,'z');}
static bool body_dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,23))&&!f->body_disposed);f->body_disposed=true;return event(f,'q');}
static bool clear(void *v,Ref l){F *f=v;assert(eq(l,ref(f,22)));return event(f,'w');}
static bool remove_key(void *v,const MarvelOriginalScenePlayersRef *r,bool *out){F *f=v;assert(remove_owns(v,r));*out=false;if(!event(f,'r'))return false;++f->removed;return true;}
static bool bind(void *v,const MarvelOriginalCleanupPlayersRef *r,Ref key,MarvelOriginalScenePlayersRef *out,const MarvelOriginalRemovePlayerOps **provider)
{F *f=v;assert(owns(v,r)&&eq(key,f->keys[f->li-1]));*out=(MarvelOriginalScenePlayersRef){r->scene,r->dictionary,key};if(f->wrong_bind)out->dictionary.lifetime++;*provider=&f->provider;return true;}
static MarvelOriginalCleanupPlayersOps ops(F *f){
 f->r=(MarvelOriginalCleanupPlayersRef){ref(f,0),ref(f,1),&f->ids[2]};
 f->provider=(MarvelOriginalRemovePlayerOps){.ctx=f,.owns_scene=remove_owns,.contains_key=remove_contains,.get_item=remove_item,.get_enumerator=body_en,.move_next=body_next,.dispose=body_dispose,.clear_list=clear,.remove_key=remove_key};
 return (MarvelOriginalCleanupPlayersOps){f,owns,gate,new_list,de,dn,dc,key,manager,players,contains,add,dd,le,ln,lc,ld,bind};
}
#define RET MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED
#define INC MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE
static unsigned run(F base,const char *trace,unsigned removed)
{
 F f=base;MarvelOriginalCleanupPlayersOps o=ops(&f);
 assert(marvel_original_scene_cleanup_removed_players(&f.r,&o)==RET&&!strcmp(f.trace,trace)&&f.removed==removed);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
   F fail=base;fail.failed=i;o=ops(&fail);
   assert(marvel_original_scene_cleanup_removed_players(&fail.r,&o)==INC&&!strncmp(fail.trace,trace,i));
   if(fail.d_entered)assert(fail.d_disposed);
   if(fail.l_entered)assert(fail.l_disposed);
   if(fail.body_entered)assert(fail.body_disposed);
   ++passed;
 }
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true},"G",0);
 passed+=run((F){.own=true,.enabled=true},"GLENFenf",0);
 passed+=run((F){.own=true,.enabled=true,.n=1,.present=1},"GLENCMPKTNFenf",0);
 passed+=run((F){.own=true,.enabled=true,.n=3,.present=2},"GLENCMPKTKANCMPKTNCMPKTKANFenchibzqiwrnchrnf",2);
 F f={.own=true,.enabled=true,.n=1,.wrong_bind=true};MarvelOriginalCleanupPlayersOps o=ops(&f);
 assert(marvel_original_scene_cleanup_removed_players(&f.r,&o)==INC&&!f.removed&&f.d_disposed&&f.l_disposed&&!strcmp(f.trace,"GLENCMPKTKANFencf"));++passed;
 MarvelOriginalCleanupPlayersRef bad=f.r;bad.dictionary.lifetime++;
 assert(marvel_original_scene_cleanup_removed_players(&bad,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE);++passed;
 printf("PASS %u original cleanup-removed-players cases\n",passed);return 0;
}
