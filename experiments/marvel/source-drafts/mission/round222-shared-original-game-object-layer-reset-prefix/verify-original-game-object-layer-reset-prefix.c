#include "marvel_original_game_object_layer_reset_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[32];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{
 char trace[80];size_t n,fail,lose;bool own,null_scene,old_override,dirty;int maps,scales,bounds_write;
 MarvelOriginalScreenRect bounds;MarvelOriginalPlayfieldMetadataOps pf;MarvelOriginalTileLayerMetadataOps tile;MarvelOriginalLayerBoundsMetadataOps override;
}F;
static bool step(F*f,char c){f->trace[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,const MarvelOriginalGameObjectLayerResetRef*r){return ((F*)p)->own&&same(r->layer,R(0))&&same(r->occurrence,R(1));}
#define OWN(name,num) static bool name(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&same(r,R(num));}
OWN(ownpf,4) OWN(owntile,7) OWN(ownlayer,0)
static bool force(void*p,MarvelOriginalRepresentativeRef r,bool b){assert(same(r,R(0))&&!b);return step(p,'F');}
static bool names(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(same(r,R(0)));*out=R(2);return step(p,'H');}
static bool clear(void*p,MarvelOriginalRepresentativeRef r){assert(same(r,R(2)));return step(p,'C');}
static bool active(void*p,MarvelOriginalRepresentativeRef*out){F*f=p;*out=f->null_scene?(MarvelOriginalRepresentativeRef){0}:R(3);return step(p,'A');}
static bool getpf(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(same(r,R(3)));*out=R(4);return step(p,'P');}
static bool bindpf(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalPlayfieldMetadataOps**out){F*f=p;assert(same(r,R(4)));*out=&f->pf;return step(p,'B');}
static bool list(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(same(r,R(4)));*out=R(5);return step(p,'L');}
static bool item(void*p,MarvelOriginalRepresentativeRef r,int32_t i,MarvelOriginalRepresentativeRef*out){assert(same(r,R(5))&&i==0);*out=R(7);return step(p,'I');}
static bool cast(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(same(r,R(7)));*out=r;return step(p,'K');}
static bool bindtile(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalTileLayerMetadataOps**out){F*f=p;assert(same(r,R(7)));*out=&f->tile;return step(p,'T');}
static bool map(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(7)));*out=R(10+f->maps++);return step(p,'M');}
static bool len(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){assert(same(r,R(10))||same(r,R(12))||same(r,R(13)));*out=same(r,R(13))?5:3;return step(p,'N');}
static bool row(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(same(r,R(11)));*out=R(13);return step(p,'J');}
static bool scale(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(same(r,R(7)));*out=f->scales++?4:8;return step(p,'S');}
static bool wbounds(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenRect v){F*f=p;assert(same(r,R(0))&&v.x==0&&v.y==0&&v.width==40&&v.height==12);f->bounds=v;++f->bounds_write;return step(p,'W');}
static bool rbounds(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenRect*out){F*f=p;assert(same(r,R(0)));*out=f->bounds;return step(p,'R');}
static bool offset(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenVec2*out){assert(same(r,R(3)));*out=(MarvelOriginalScreenVec2){3.9f,-8.9f};return step(p,'O');}
static bool localrect(void*p,MarvelOriginalScreenRect*r,int32_t x,int32_t y){assert(r->x==0&&r->y==0&&r->width==40&&r->height==12&&x==3&&y==-8);r->x+=x;r->y+=y;return step(p,'X');}
static bool bindover(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalLayerBoundsMetadataOps**out){F*f=p;assert(same(r,R(0)));*out=&f->override;return step(p,'V');}
static bool readover(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalNullableLayerRect*out){F*f=p;assert(same(r,R(0)));*out=(MarvelOriginalNullableLayerRect){f->old_override,{1,2,3,4}};return step(p,'G');}
static bool writeover(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalNullableLayerRect v){assert(same(r,R(0))&&!v.has_value);return step(p,'U');}
static bool dirty(void*p,MarvelOriginalRepresentativeRef r,bool b){F*f=p;assert(same(r,R(0)));f->dirty=b;return step(p,b?'+':'-');}
static void reset(F*f){memset(f,0,sizeof *f);f->own=true;f->old_override=true;f->pf=(MarvelOriginalPlayfieldMetadataOps){.ctx=f,.owns_playfield=ownpf,.get_layer_list=list,.layer_item=item,.cast_tile_layer=cast};f->tile=(MarvelOriginalTileLayerMetadataOps){f,owntile,map,len,row,scale};f->override=(MarvelOriginalLayerBoundsMetadataOps){.ctx=f,.owns_layer=ownlayer,.read_override=readover,.write_override=writeover,.write_collision_bounds_dirty=dirty};}
int main(void){
 F f;reset(&f);MarvelOriginalGameObjectLayerResetRef r={R(0),R(1)};
 MarvelOriginalGameObjectLayerResetOps o={&f,own,force,names,clear,active,getpf,bindpf,bindtile,wbounds,rbounds,offset,localrect,bindover,dirty};
 MarvelOriginalGameObjectLayerResetBoundary b={0};const char*trace="FHCAPBLIKTMNMJNSMNSWROXVGU+-";
 T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_AWAIT_ACTOR_LOOP);
 T(!strcmp(f.trace,trace)&&f.bounds_write==1&&!f.bounds.x&&!f.bounds.y&&!f.dirty);
 T(b.method==16435&&b.next_il==0x5e&&same(b.actual.layer,R(0))&&same(b.actual.occurrence,R(1))&&same(b.retained_active_scene,R(3)));
 for(size_t i=1;i<=strlen(trace);i++){reset(&f);f.fail=i;b=(MarvelOriginalGameObjectLayerResetBoundary){0};T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE&&!b.method&&f.n==i&&!strncmp(f.trace,trace,i));reset(&f);f.lose=i;T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE&&!b.method&&f.n==i&&!strncmp(f.trace,trace,i));}
 reset(&f);f.old_override=false;T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_AWAIT_ACTOR_LOOP&&!strcmp(f.trace,"FHCAPBLIKTMNMJNSMNSWROXVG-")&&!f.dirty);
 reset(&f);f.null_scene=true;T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE&&!strcmp(f.trace,"FHCA"));
 reset(&f);f.pf.ctx=NULL;T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE&&!strcmp(f.trace,"FHCAPB"));
 reset(&f);f.tile.ctx=NULL;T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE&&!strcmp(f.trace,"FHCAPBLIKT"));
 reset(&f);f.override.ctx=NULL;T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_INCOMPLETE&&f.trace[f.n-1]=='V');
 reset(&f);r.occurrence.lifetime++;T(marvel_original_game_object_layer_reset_prefix(&r,&o,&b)==MARVEL_ORIGINAL_LAYER_RESET_PREFIX_UNAVAILABLE&&!f.n);
 printf("PASS %u original GameObjectLayer.Reset metadata prefix checks\n",checks);
}
