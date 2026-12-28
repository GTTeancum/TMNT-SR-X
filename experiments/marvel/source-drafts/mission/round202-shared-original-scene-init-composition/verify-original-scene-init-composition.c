#include "marvel_original_scene_init_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int id[32];bool own,deny_receipt,difficulty;unsigned receipt_checks,used,fail,n_groups,index,opened,closed,adds,removes,game_reads,contains_reads,temp_count;int32_t type[4],difficulty_values[4];bool contained[4];
 char trace[120];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void*v,const MarvelOriginalSceneInitPrefixRef*r){F*f=v;return f->own&&eq(r->scene,ref(f,0))&&eq(r->actual_init_occurrence,ref(f,1));}
static bool receipt(void*v,const MarvelOriginalSceneInitPrefixRef*r,const MarvelOriginalSceneInitResetReceipt*s){F*f=v;assert(owns(v,r)&&eq(s->actual_reset_occurrence,ref(f,2)));f->receipt_checks++;return !f->deny_receipt;}
static bool phase(void*v,const MarvelOriginalSceneInitPrefixRef*r,MarvelOriginalSceneInitCompositionPhase p){(void)p;return owns(v,r);}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool get_actor(void*v,Ref d,Ref*out){F*f=v;assert(eq(d,ref(f,7)));*out=ref(f,8);return visit(f,'A');}
static bool get_difficulty_groups(void*v,Ref a,Ref*out){F*f=v;assert(eq(a,ref(f,8))&&f->difficulty);*out=ref(f,9);return visit(f,'D');}
static bool get_mode_groups(void*v,Ref a,Ref*out){F*f=v;assert(eq(a,ref(f,8))&&!f->difficulty);*out=ref(f,9);return visit(f,'M');}
static bool group_en(void*v,Ref g,Ref*out){F*f=v;assert(eq(g,ref(f,9)));if(!visit(f,'E'))return false;f->opened++;*out=ref(f,10);return true;}
static bool next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,10)));*out=f->index++<f->n_groups;return visit(f,'n');}
static bool current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,10))&&f->index>0&&f->index<=4);*out=ref(f,11+(int)f->index-1);return visit(f,'c');}
static int gi(F*f,Ref g){for(int i=0;i<4;i++)if(eq(g,ref(f,11+i)))return i;assert(false);return -1;}
static bool group_type(void*v,Ref g,int32_t*out){F*f=v;*out=f->type[gi(f,g)];return visit(f,'t');}
static bool group_difficulty(void*v,Ref g,int32_t*out){F*f=v;*out=f->difficulty_values[gi(f,g)];return visit(f,'d');}
static bool game(void*v,Ref*out){F*f=v;*out=ref(f,15+(int)(f->game_reads++%2));return visit(f,'G');}
static bool difficulty(void*v,Ref g,int32_t*out){F*f=v;assert(eq(g,ref(f,15+(int)((f->game_reads-1)%2))));*out=9;return visit(f,'s');}
static bool name(void*v,Ref g,Ref*out){F*f=v;*out=ref(f,17+gi(f,g));return visit(f,'N');}
static bool mode(void*v,Ref g,Ref*out){F*f=v;assert(eq(g,ref(f,15+(int)((f->game_reads-1)%2))));*out=ref(f,21);return visit(f,'m');}
static bool contains(void*v,Ref n,Ref m,bool*out){F*f=v;assert(eq(m,ref(f,21)));for(int i=0;i<4;i++)if(eq(n,ref(f,17+i))){*out=f->contained[i];f->contains_reads++;return visit(f,'?');}assert(false);return false;}
static bool add(void*v,Ref t,Ref d){F*f=v;assert(eq(t,ref(f,6))&&eq(d,ref(f,7)));if(!visit(f,'+'))return false;f->adds++;f->temp_count++;return true;}
static bool temp_remove(void*v,Ref t,Ref d,bool*out){F*f=v;assert(eq(t,ref(f,6))&&eq(d,ref(f,7)));if(!visit(f,'-'))return false;*out=f->temp_count!=0;if(*out)--f->temp_count;f->removes++;return true;}
static bool dispose(void*v,Ref e){F*f=v;assert(eq(e,ref(f,10)));f->closed++;return visit(f,'X');}
static MarvelOriginalSceneInitFilterOps fops(F*f){return (MarvelOriginalSceneInitFilterOps){.ctx=f,.owns_init_tail=owns,.get_game_object=get_actor,.get_difficulty_groups=get_difficulty_groups,.get_game_mode_groups=get_mode_groups,.group_enumerator=group_en,.group_next=next,.group_current=current,.group_dispose=dispose,.get_group_type=group_type,.get_group_difficulty=group_difficulty,.get_game_info=game,.get_difficulty_setting=difficulty,.get_group_name=name,.get_game_mode_name=mode,.string_contains=contains,.temp_add=add,.temp_remove=temp_remove};}
static bool group_pass(F*f){MarvelOriginalSceneInitFilterOps o=fops(f);MarvelOriginalSceneInitPrefixRef r={ref(f,0),ref(f,1)};return mif_group_pass(&r,&o,ref(f,6),ref(f,7),f->difficulty);}
static unsigned check_groups(F seed,const char*trace,unsigned adds,unsigned removes,unsigned left){
 F f=seed;assert(group_pass(&f));
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s\n",f.trace);assert(false);}
 assert(f.adds==adds&&f.removes==removes&&f.temp_count==left&&f.closed==1);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(!group_pass(&x)&&x.opened==x.closed);n++;}
 return n;
}
int main(void){
 unsigned n=check_groups((F){.own=true,.difficulty=true,.n_groups=4,.type={2,2,2,2},.difficulty_values={1,2,9,3}},"ADEnctdGs+nctdGs+nctdGs-X",2,1,1);
 n+=check_groups((F){.own=true,.n_groups=4,.type={3,4,4,4},.contained={false,false,true,false}},"AMEnctnctNGm?+nctNGm?nctNGm?+nX",2,0,2);
 n+=check_groups((F){.own=true,.difficulty=true,.n_groups=1,.type={2},.difficulty_values={9}},"ADEnctdGs-X",0,1,0);
 F f={.own=true};MarvelOriginalSceneInitPrefixRef r={ref(&f,0),ref(&f,1)};
 MarvelOriginalSceneInitTailOps tail={.ctx=&f,.owns_init_tail=owns,.owns_actual_reset_return=receipt};
 MarvelOriginalSceneInitResetReceipt s={.scene=r.scene,.actual_init_occurrence=r.actual_init_occurrence,.actual_reset_occurrence=ref(&f,2),.actual_players_map=ref(&f,3),.actual_spawn_occurrence=ref(&f,4),.actual_attempted_spawn_backing=&f.id[5],.original_caller_method=13169,.original_callee_body=13172,.original_call_il=0x0265,.original_spawn_returned=true,.original_spawn_cleanup_returned=true,.original_reset_tail_returned=true,.original_reset_returned=true};
 /* Structural receipt only. Never pass this mock receipt into a
  * source-tail or composition continuation. No simulated Init return. */
 assert(marvel_original_scene_init_reset_receipt_qualifies(&r,&tail,&s)&&f.receipt_checks==1&&!f.used);n++;
#define BAD(change) do{MarvelOriginalSceneInitResetReceipt x=s;change;unsigned i=f.receipt_checks;assert(!marvel_original_scene_init_reset_receipt_qualifies(&r,&tail,&x)&&f.receipt_checks==i&&!f.used);n++;}while(0)
 BAD(x.scene.lifetime++);BAD(x.actual_init_occurrence.lifetime++);BAD(x.actual_reset_occurrence=r.actual_init_occurrence);BAD(x.actual_players_map=(Ref){0});BAD(x.actual_spawn_occurrence=x.actual_reset_occurrence);BAD(x.actual_spawn_occurrence=r.actual_init_occurrence);BAD(x.actual_attempted_spawn_backing=NULL);BAD(x.original_caller_method=13205);BAD(x.original_callee_body=19971);BAD(x.original_call_il=0x0264);BAD(x.original_spawn_returned=false);BAD(x.original_spawn_cleanup_returned=false);BAD(x.original_reset_tail_returned=false);BAD(x.original_reset_returned=false);
#undef BAD
 f.deny_receipt=true;assert(!marvel_original_scene_init_reset_receipt_qualifies(&r,&tail,&s)&&f.receipt_checks==2&&!f.used);n++;
 assert(marvel_original_scene_init_after_actual_reset(&r,&tail,&s,NULL,NULL,NULL)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 MarvelOriginalSceneInitComposition c={0};MarvelOriginalSceneInitCompositionOps o={.ctx=&f,.owns_phase=phase,.tail=&tail};
 assert(marvel_original_scene_init_composition_begin(&c,&r,&o)==MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE&&!c.begun);n++;
 assert(marvel_original_scene_init_composition_after_view(&c,NULL)==MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE&&!c.begun);n++;
 assert(marvel_original_scene_init_composition_after_reset(&c,&s)==MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE&&!c.begun);n++;
 printf("PASS %u original Init group/receipt dependency checks (no full Init/Reset return)\n",n);
}
