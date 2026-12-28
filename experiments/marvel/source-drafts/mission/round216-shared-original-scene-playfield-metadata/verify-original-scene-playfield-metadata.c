#include "marvel_original_scene_playfield_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[32];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[80];size_t n,fail;int pf_reads,hud_reads,map_reads;bool own,null_pf,null_second,null_layer,bad_cast,bad_bind,null_hud,bad_hud_second,read3d,write3d;MarvelOriginalPlayfieldMetadataOps p;MarvelOriginalTileLayerMetadataOps t;MarvelOriginalPlayfieldLayerInitOps w;}F;
static bool step(F*f,char c){f->log[f->n++]=c;return f->n!=f->fail;}
static bool ownscene(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(0));}
static bool ownpf(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&(eq(r,R(1))||eq(r,R(2)));}
static bool ownlayer(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(4));}
static bool pf(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(0)));bool second=f->pf_reads++>0;*out=(f->null_pf||(second&&f->null_second))?(MarvelOriginalRepresentativeRef){0}:R(second?2:1);return step(f,'P');}
static bool bind(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalPlayfieldMetadataOps**out){F*f=p;assert(ownpf(p,r));*out=&f->p;return step(f,'B');}
static bool layerlist(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(1)));*out=R(3);return step(p,'L');}
static bool layeritem(void*p,MarvelOriginalRepresentativeRef r,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(3))&&i==0);*out=f->null_layer?(MarvelOriginalRepresentativeRef){0}:R(4);return step(f,'I');}
static bool cast(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(4))||!r.object);*out=f->bad_cast?R(5):r;return step(f,'C');}
static bool bindrect(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalTileLayerMetadataOps**out){F*f=p;assert(eq(r,R(4)));*out=&f->t;return step(f,'T');}
static bool map(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(4)));*out=R(10+f->map_reads++);return step(f,'M');}
static bool len(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(eq(r,R(10))||eq(r,R(12))||eq(r,R(13)));*out=eq(r,R(13))?7:3;return step(f,'N');}
static bool row(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(11)));*out=R(13);return step(p,'J');}
static bool scale(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){assert(eq(r,R(4)));*out=8;return step(p,'S');}
static bool zero(void*p,MarvelOriginalScreenVec2*out){*out=(MarvelOriginalScreenVec2){0,0};return step(p,'Z');}
static bool renderlist(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(2)));*out=R(14);return step(p,'R');}
static bool read3d(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(14)));*out=f->read3d;return step(f,'G');}
static bool set3d(void*p,MarvelOriginalRepresentativeRef r,bool v){F*f=p;assert(eq(r,R(14)));f->write3d=v;return step(f,'W');}
static bool bindwrite(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalPlayfieldLayerInitOps**out){F*f=p;assert(eq(r,R(2)));*out=&f->w;return step(f,'V');}
static bool settings(void*p,MarvelOriginalRepresentativeRef*out){*out=R(15);return step(p,'E');}
static bool def(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(15)));*out=f->read3d;return step(f,'D');}
static bool hud(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(0)));bool second=f->hud_reads++>0;*out=f->null_hud||(second&&f->bad_hud_second)?(MarvelOriginalRepresentativeRef){0}:R(second?17:16);return step(f,'H');}
static bool update(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(17)));*out=f->read3d;return step(f,'U');}
static void reset(F*f){memset(f,0,sizeof *f);f->own=true;f->read3d=true;
 f->p=(MarvelOriginalPlayfieldMetadataOps){f,ownpf,layerlist,layeritem,cast,renderlist,read3d};
 f->t=(MarvelOriginalTileLayerMetadataOps){f,ownlayer,map,len,row,scale};
 f->w=(MarvelOriginalPlayfieldLayerInitOps){.ctx=f,.owns_playfield=ownpf,.get_render_list_field=renderlist,.write_render_list_is_3d=set3d};}
int main(void){
 F f;reset(&f);MarvelOriginalScenePlayfieldMetadataOps o={&f,ownscene,pf,bind,bindwrite,bindrect,zero,settings,def,hud,update};
 MarvelOriginalScreenVec2 size={4,5};bool b=false;const char*trace="PBLICTMNMJNSMNS";
 T(marvel_original_scene_get_playfield_size(R(0),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&size.x==56&&size.y==24);T(!strcmp(f.log,trace));
 for(size_t i=1;i<=strlen(trace);i++){reset(&f);f.fail=i;size=(MarvelOriginalScreenVec2){4,5};T(marvel_original_scene_get_playfield_size(R(0),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&size.x==4&&size.y==5);T(f.n==i&&!strncmp(f.log,trace,i));}
 reset(&f);f.null_pf=true;T(marvel_original_scene_get_playfield_size(R(0),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!size.x&&!size.y&&!strcmp(f.log,"PZ"));
 reset(&f);f.null_layer=true;T(marvel_original_scene_get_playfield_size(R(0),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!size.x&&!size.y&&!strcmp(f.log,"PBLICZ"));
 reset(&f);f.bad_cast=true;T(marvel_original_scene_get_playfield_size(R(0),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"PBLIC"));
 reset(&f);f.t.ctx=NULL;T(marvel_original_scene_get_playfield_size(R(0),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"PBLICT"));
 reset(&f);T(marvel_original_scene_get_is_3d(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"PPBRG"));
 reset(&f);T(marvel_original_scene_set_is_3d(R(0),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.write3d&&!strcmp(f.log,"PPVRW"));
 for(size_t i=1;i<=5;i++){reset(&f);f.fail=i;b=false;T(marvel_original_scene_get_is_3d(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!b&&f.n==i);reset(&f);f.fail=i;T(marvel_original_scene_set_is_3d(R(0),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 reset(&f);f.null_pf=true;T(marvel_original_scene_get_is_3d(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"PED"));
 reset(&f);f.null_pf=true;T(marvel_original_scene_set_is_3d(R(0),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.write3d&&!strcmp(f.log,"P"));
 reset(&f);f.null_second=true;T(marvel_original_scene_get_is_3d(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"PP"));
 reset(&f);f.null_second=true;T(marvel_original_scene_set_is_3d(R(0),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"PP"));
 reset(&f);T(marvel_original_scene_should_update_game_time(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"HHU"));
 reset(&f);f.null_hud=true;T(marvel_original_scene_should_update_game_time(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.log,"H"));
 reset(&f);f.bad_hud_second=true;T(marvel_original_scene_should_update_game_time(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"HH"));
 reset(&f);f.read3d=false;T(marvel_original_scene_should_update_game_time(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.log,"HHU"));
 reset(&f);T(marvel_original_scene_get_playfield_size(R(8),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original Scene playfield metadata checks\n",checks);
}
