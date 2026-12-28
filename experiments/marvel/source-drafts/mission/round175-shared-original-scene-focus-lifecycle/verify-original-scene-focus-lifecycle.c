#include "marvel_original_scene_focus_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[24];bool own,hud,info,null_actor,changed_count,hud_disappears;
 unsigned n,counts,used,failed,regained,post_regained,lost,hud_reads,pos,pt;
 char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref s){F *f=v;return f->own&&eq(s,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool objects(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,0)));*out=ref(f,1);return ev(f,'O');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,1)));*out=f->n;if(f->changed_count&&f->counts)*out+=1;++f->counts;return ev(f,'N');}
static bool item(void *v,Ref l,int32_t i,Ref *out){F *f=v;assert(eq(l,ref(f,1))&&i>=0);f->pos=i;*out=ref(f,2+i);return ev(f,(char)('0'+i));}
static bool actor(void *v,Ref data,Ref *out){F *f=v;assert(eq(data,ref(f,2+f->pos)));*out=f->null_actor?(Ref){0}:ref(f,5+f->pos+f->counts*3);return ev(f,'A');}
static bool regain(void *v,Ref a){F *f=v;
 if(f->hud_reads==2){assert(eq(a,ref(f,16)));return ev(f,'h');}
 assert(eq(a,ref(f,5+f->pos+f->counts*3)));if(!ev(f,'R'))return false;++f->regained;return true;}
static bool post(void *v,Ref a){F *f=v;assert(eq(a,ref(f,5+f->pos+f->counts*3)));if(!ev(f,'P'))return false;++f->post_regained;return true;}
static bool lose(void *v,Ref a){F *f=v;
 if(f->hud_reads==2){assert(eq(a,ref(f,16)));return ev(f,'l');}
 assert(eq(a,ref(f,5+f->pos+f->counts*3)));if(!ev(f,'L'))return false;++f->lost;return true;}
static bool hud(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,0)));++f->hud_reads;*out=!f->hud||(f->hud_disappears&&f->hud_reads==2)?(Ref){0}:ref(f,14+f->hud_reads);return ev(f,'H');}
static bool playfield(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,0)));*out=ref(f,18);return ev(f,'F');}
static bool tick(void *v,Ref p,float delta){F *f=v;assert(eq(p,ref(f,18))&&delta==0.0f);if(!ev(f,'T'))return false;++f->pt;return true;}
static bool info(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,0)));*out=f->info?ref(f,19):(Ref){0};return ev(f,'I');}
static bool info_regain(void *v,Ref s){F *f=v;assert(eq(s,ref(f,19)));return ev(f,'r');}
static bool info_lose(void *v,Ref s){F *f=v;assert(eq(s,ref(f,19)));return ev(f,'q');}
static MarvelOriginalSceneFocusOps ops(F *f){return (MarvelOriginalSceneFocusOps){f,owns,objects,count,item,actor,regain,post,lose,hud,playfield,tick,info,info_regain,info_lose};}
static unsigned run(F base,bool gain,const char *trace)
{
 F f=base;MarvelOriginalSceneFocusOps o=ops(&f);
 assert(marvel_original_scene_focus(ref(&f,0),&o,gain)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace));
 if(gain)assert(f.regained==f.n&&f.post_regained==f.n+(f.changed_count?1:0)&&f.pt==1&&!f.lost);
 else assert(f.lost==f.n&&!f.regained&&!f.post_regained&&!f.pt);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);
  assert(marvel_original_scene_focus(ref(&t,0),&o,gain)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true},true,"ONONHFTI");
 passed+=run((F){.own=true,.n=2,.changed_count=true,.hud=true,.info=true},true,"ONO1ARO0ARONO2APO1APO0APHHhFTIr");
 passed+=run((F){.own=true,.n=2,.hud=true,.info=true},false,"ONO1ALO0ALHHlIq");
 passed+=run((F){.own=true},false,"ONHI");
 F f={.own=true,.n=1,.null_actor=true};MarvelOriginalSceneFocusOps o=ops(&f);
 assert(marvel_original_scene_regain_focus(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"ONO0A"));++passed;
 f=(F){.own=true,.hud=true,.hud_disappears=true};o=ops(&f);
 assert(marvel_original_scene_lose_focus(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"ONHH"));++passed;
 f=(F){.own=true};o=ops(&f);Ref stale=ref(&f,0);stale.lifetime++;
 assert(marvel_original_scene_lose_focus(stale,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);++passed;
 printf("PASS %u shared original Scene focus lifecycle cases\n",passed);return 0;
}
