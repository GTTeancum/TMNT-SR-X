#include "marvel_original_scene_room_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int id[32];bool own,hud,should,has_playfield,same_context,bad_context;unsigned layer_count,players,layer_resets,starts,player_index,player_open,player_closed,objects_open,objects_closed,damage_clears,collisions,music,used,fail;
 MarvelOriginalPlayfieldResetOps p;MarvelOriginalDamageDisplayResetOps d;
 char trace[180];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool owns_scene(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,0));}
static bool owns_room(void*v,const MarvelOriginalSceneRoomResetRef*r){F*f=v;return owns_scene(v,r->scene)&&eq(r->actual_reset_occurrence,ref(f,1));}
static bool untagged(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,2);return visit(f,'U');}
static bool clear_untagged(void*v,Ref r){F*f=v;assert(eq(r,ref(f,2)));return visit(f,'u');}
static bool objects(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,3);return visit(f,'O');}
static bool objects_en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,3)));if(!visit(f,'E'))return false;f->objects_open++;*out=ref(f,4);return true;}
static bool objects_next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,4)));*out=false;return visit(f,'n');}
static bool objects_dispose(void*v,Ref e){F*f=v;assert(eq(e,ref(f,4)));f->objects_closed++;return visit(f,'x');}
static bool types(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,5);return visit(f,'T');}
static bool clear_types(void*v,Ref r){F*f=v;assert(eq(r,ref(f,5)));return visit(f,'t');}
static bool groups(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,6);return visit(f,'G');}
static bool groups_count(void*v,Ref l,int32_t*out){F*f=v;assert(eq(l,ref(f,6)));*out=0;return visit(f,'c');}
static bool get_hud(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=f->hud?ref(f,7):(Ref){0};return visit(f,'H');}
static bool hud_reset(void*v,Ref h){F*f=v;assert(eq(h,ref(f,7)));return visit(f,'h');}
static bool hide(void*v,Ref s,bool x){assert(owns_scene(v,s)&&!x);return visit(v,'z');}
static bool pits(void*v,Ref s,bool x){assert(owns_scene(v,s)&&!x);return visit(v,'p');}
static bool should(void*v,Ref s,bool*out){F*f=v;assert(owns_scene(v,s));*out=f->should;return visit(f,'S');}
static bool manager(void*v,Ref*out){F*f=v;*out=ref(f,8);return visit(f,'M');}
static bool players(void*v,Ref m,Ref*out){F*f=v;assert(eq(m,ref(f,8)));*out=ref(f,9);return visit(f,'P');}
static bool en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,9)));if(!visit(f,'e'))return false;f->player_open++;*out=ref(f,10);return true;}
static bool next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,10)));*out=f->player_index++<f->players;return visit(f,'m');}
static bool current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,10))&&f->player_index<=2&&f->player_index>0);*out=ref(f,10+(int)f->player_index);return visit(f,'i');}
static bool start(void*v,Ref r){F*f=v;assert(eq(r,ref(f,11))||eq(r,ref(f,12)));if(!visit(f,'s'))return false;f->starts++;return true;}
static bool dispose(void*v,Ref r){F*f=v;assert(eq(r,ref(f,10)));f->player_closed++;return visit(f,'D');}
static bool pf(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=f->has_playfield?ref(f,13):(Ref){0};return visit(f,'F');}
static bool owns_pf(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,13));}
static bool bind_pf(void*v,Ref r,const MarvelOriginalPlayfieldResetOps**out){F*f=v;assert(owns_pf(v,r));*out=&f->p;return visit(f,'B');}
static bool freeze(void*v,Ref r,bool x){assert(owns_pf(v,r)&&!x);return visit(v,'f');}
static bool overlay(void*v,Ref r,bool x){assert(owns_pf(v,r)&&!x);return visit(v,'o');}
static bool layer_list(void*v,Ref r,Ref*out){F*f=v;assert(owns_pf(v,r));*out=ref(f,14);return visit(f,'l');}
static bool layer_count(void*v,Ref l,int32_t*out){F*f=v;assert(eq(l,ref(f,14)));*out=(int32_t)f->layer_count;return visit(f,'n');}
static bool layer_item(void*v,Ref l,int32_t i,Ref*out){F*f=v;assert(eq(l,ref(f,14))&&i>=0&&i<2);*out=ref(f,15+i);return visit(f,'a');}
static bool layer_reset(void*v,Ref r){F*f=v;assert(eq(r,ref(f,15))||eq(r,ref(f,16)));if(!visit(f,'R'))return false;f->layer_resets++;return true;}
static bool dd(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,17);return visit(f,'J');}
static bool owns_dd(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,17));}
static bool bind_dd(void*v,Ref r,const MarvelOriginalDamageDisplayResetOps**out){F*f=v;assert(owns_dd(v,r));*out=&f->d;return visit(f,'j');}
static bool display_array(void*v,Ref d,Ref*out){F*f=v;assert(owns_dd(v,d));*out=ref(f,18);return visit(f,'A');}
static bool array_item(void*v,Ref ar,int32_t i,Ref*out){F*f=v;assert(eq(ar,ref(f,18))&&i>=0&&i<4&&(unsigned)i==f->damage_clears);*out=ref(f,19+i);return visit(f,(char)('0'+i));}
static bool clear_list(void*v,Ref l){F*f=v;assert(eq(l,ref(f,19+(int)f->damage_clears)));if(!visit(f,'C'))return false;f->damage_clears++;return true;}
static bool collision(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,23);return visit(f,'Q');}
static bool collision_reset(void*v,Ref r){F*f=v;assert(eq(r,ref(f,23)));if(!visit(f,'q'))return false;f->collisions++;return true;}
static bool context_manager(void*v,Ref*out){F*f=v;*out=ref(f,24);return visit(f,'K');}
static bool context(void*v,Ref m,Ref*out){F*f=v;assert(eq(m,ref(f,24)));*out=f->same_context?ref(f,0):ref(f,25);if(f->bad_context)out->lifetime++;return visit(f,'k');}
static bool music(void*v,Ref s,bool b){F*f=v;assert(owns_scene(v,s)&&!b);if(!visit(f,'Y'))return false;f->music++;return true;}
static MarvelOriginalSceneRoomResetOps ops(F*f){
 f->p=(MarvelOriginalPlayfieldResetOps){f,owns_pf,freeze,overlay,layer_list,layer_count,layer_item,layer_reset};
 f->d=(MarvelOriginalDamageDisplayResetOps){f,owns_dd,display_array,array_item,clear_list};
 return (MarvelOriginalSceneRoomResetOps){f,owns_room,get_hud,hud_reset,hide,pits,should,manager,players,en,next,current,dispose,start,pf,bind_pf,dd,bind_dd,collision,collision_reset,context_manager,context,music};
}
static MarvelOriginalGroupRepopulateOps gops(F*f){return (MarvelOriginalGroupRepopulateOps){.ctx=f,.owns_scene=owns_scene,.get_untagged=untagged,.clear_untagged=clear_untagged,.get_objects=objects,.objects_enumerator=objects_en,.objects_next=objects_next,.objects_dispose=objects_dispose,.get_groups_by_types=types,.clear_groups_by_types=clear_types,.get_groups=groups,.groups_count=groups_count};}
static MarvelOriginalRepresentativeResult run(F*f){MarvelOriginalSceneRoomResetOps o=ops(f);MarvelOriginalGroupRepopulateOps g=gops(f);MarvelOriginalSceneRoomResetRef r={ref(f,0),ref(f,1)};return marvel_original_scene_room_reset(&r,&o,&g);}
static unsigned check(F seed,const char*trace) {
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(trace,f.trace)){fprintf(stderr,"got %s\n",f.trace);assert(false);}
 assert(f.starts==(f.should?f.players:0)&&f.layer_resets==(f.has_playfield?f.layer_count:0)&&f.damage_clears==4&&f.collisions==1&&f.music==(unsigned)f.same_context);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.objects_open==x.objects_closed&&x.player_open==x.player_closed);n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.hud=true,.should=true,.players=2,.has_playfield=true,.layer_count=2,.same_context=true},"UuOEnxTtGcHhzpSMPemismismDFBfolnlaRlnlaRlnJjA0CA1CA2CA3CQqKkY");
 n+=check((F){.own=true},"UuOEnxTtGcHzpSFJjA0CA1CA2CA3CQqKk");
 n+=check((F){.own=true,.should=true,.has_playfield=true},"UuOEnxTtGcHzpSMPemDFBfolnJjA0CA1CA2CA3CQqKk");
 F f={.own=true,.same_context=true,.bad_context=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.music);n++;
 f=(F){.own=true};MarvelOriginalSceneRoomResetOps o=ops(&f);MarvelOriginalGroupRepopulateOps g=gops(&f);MarvelOriginalSceneRoomResetRef r={ref(&f,0),ref(&f,1)};r.actual_reset_occurrence.lifetime++;assert(marvel_original_scene_room_reset(&r,&o,&g)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original shared room reset cases\n",n);
}
