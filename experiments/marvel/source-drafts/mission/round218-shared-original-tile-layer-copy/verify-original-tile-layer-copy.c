#include "marvel_original_tile_layer_copy.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[128];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{
 char log[256];size_t n,fail,lose;bool own,zero_outer,null_map,null_row,null_filename;
 int source_maps,dest_maps,row_index,tiles,src_size,src_scale;
 MarvelOriginalLayerCtorOps base;MarvelOriginalTileCtorOps tile;MarvelOriginalTileLayerCtorOps ctor;
}F;
static bool s(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,const MarvelOriginalLayerCtorRef*r){return ((F*)p)->own&&eq(r->layer,R(0))&&eq(r->occurrence,R(1));}
static bool copyown(void*p,const MarvelOriginalLayerCtorRef*r,MarvelOriginalRepresentativeRef source){return own(p,r)&&(eq(source,R(2))||!source.object);}
static bool tileown(void*p,MarvelOriginalRepresentativeRef r){F*f=p;return f->own&&eq(r,R(80+f->tiles));}
static bool size(void*p,MarvelOriginalRepresentativeRef r,int32_t x){F*f=p;assert(eq(r,R(0))&&(x==8||x==f->src_size));return s(f,'s');}
static bool scale(void*p,MarvelOriginalRepresentativeRef r,int32_t x){F*f=p;assert(eq(r,R(0))&&(x==8||x==f->src_scale));return s(f,'S');}
#define SIMPLE(name,c) static bool name(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(0)));return s(p,c);}
SIMPLE(filename,'f') SIMPLE(info,'i') SIMPLE(desc,'D') SIMPLE(base,'B')
#define NEW(name,c,num) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(num);return s(p,c);}
NEW(tex,'t',3) NEW(ind,'n',4)
#define WRITE(name,c,num) static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(0))&&eq(v,R(num)));return s(p,c);}
WRITE(wtex,'T',3) WRITE(wind,'N',4) WRITE(wpri,'P',5) WRITE(wmap,'V',6)
static bool zero(void*p,MarvelOriginalScreenVec2*out){*out=(MarvelOriginalScreenVec2){0,0};return s(p,'z');}
static bool pos(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenVec2 v){assert(eq(r,R(0))&&!v.x&&!v.y);return s(p,'p');}
static bool speed(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalScreenVec2 v){assert(eq(r,R(0))&&!v.x&&!v.y);return s(p,'v');}
static bool priority(void*p,const char*v,MarvelOriginalRepresentativeRef*out){assert(!strcmp(v,"Background"));*out=R(5);return s(p,'r');}
static bool source_map(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(2)));*out=f->null_map?(MarvelOriginalRepresentativeRef){0}:R(10+f->source_maps++);return s(p,'m');}
static bool srcrow(void*p,MarvelOriginalRepresentativeRef map,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(map,R(9+f->source_maps))&&i>=0&&i<2);*out=f->null_row?(MarvelOriginalRepresentativeRef){0}:R(30+i);return s(f,'j');}
static bool len(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;if(eq(r,R(30)))*out=2;else if(eq(r,R(31)))*out=0;else {assert(eq(r,R(9+f->source_maps)));*out=f->zero_outer?0:2;}return s(p,'l');}
static bool newmap(void*p,int32_t n,MarvelOriginalRepresentativeRef*out){F*f=p;assert(n==(f->zero_outer?0:2));*out=R(6);return s(p,'A');}
static bool newrow(void*p,int32_t n,MarvelOriginalRepresentativeRef*out){F*f=p;assert(n==(f->row_index?0:2));*out=R(50+f->row_index);return s(p,'a');}
static bool destmap(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(0)));*out=R(40+f->dest_maps++);return s(p,'g');}
static bool storerow(void*p,MarvelOriginalRepresentativeRef map,int32_t i,MarvelOriginalRepresentativeRef row){F*f=p;assert(eq(map,R(39+f->dest_maps))&&i==f->row_index&&eq(row,R(50+i)));++f->row_index;return s(p,'R');}
static bool destrow(void*p,MarvelOriginalRepresentativeRef map,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(map,R(39+f->dest_maps))&&i==0);*out=R(60+f->tiles);return s(p,'J');}
static bool newtile(void*p,MarvelOriginalRepresentativeRef*out,const MarvelOriginalTileCtorOps**o){F*f=p;*out=R(80+f->tiles);*o=&f->tile;return s(f,'k');}
static bool tilebase(void*p,MarvelOriginalRepresentativeRef r){assert(tileown(p,r));return s(p,'O');}
static bool tileid(void*p,MarvelOriginalRepresentativeRef r,int32_t v){assert(tileown(p,r)&&v==0);return s(p,'I');}
static bool storetile(void*p,MarvelOriginalRepresentativeRef row,int32_t j,MarvelOriginalRepresentativeRef tile){F*f=p;assert(eq(row,R(60+f->tiles))&&eq(tile,R(80+f->tiles))&&j==f->tiles);++f->tiles;return s(f,'K');}
static bool srcsize(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(eq(r,R(2)));*out=f->src_size;return s(f,'x');}
static bool srcscale(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(eq(r,R(2)));*out=f->src_scale;return s(f,'y');}
static bool srcfilename(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(2)));*out=f->null_filename?(MarvelOriginalRepresentativeRef){0}:R(7);return s(p,'F');}
static void reset(F*f){
 memset(f,0,sizeof*f);f->own=true;f->src_size=16;f->src_scale=32;
 f->base=(MarvelOriginalLayerCtorOps){.ctx=f,.owns_constructor=own,.write_empty_description=desc,.object_ctor=base};
 f->tile=(MarvelOriginalTileCtorOps){f,tileown,tilebase,tileid};
 f->ctor=(MarvelOriginalTileLayerCtorOps){.ctx=f,.owns_constructor=own,.write_tile_size=size,.write_empty_tileset_filename=filename,.new_texture_list=tex,.write_texture_list=wtex,.write_tile_scale=scale,.new_index_list=ind,.write_index_list=wind,.vector2_zero=zero,.write_super_parallax_position=pos,.write_empty_tileset_info_path=info,.write_super_parallax_speed=speed,.new_render_priority_id=priority,.write_priority=wpri,.base=&f->base,.new_tilemap=newmap,.write_tilemap_field=wmap,.read_tilemap_field=destmap,.new_tile_row=newrow,.store_map_row=storerow,.read_map_row=destrow,.new_tile_receiver=newtile,.store_row_tile=storetile};
}
int main(void){
 F f;reset(&f);MarvelOriginalLayerCtorRef r={R(0),R(1)};
 MarvelOriginalTileLayerCopyOps o={&f,copyown,&f.ctor,source_map,len,srcrow,srcsize,srcscale,srcfilename};
 MarvelOriginalTileLayerCopyBoundary b={0};
 const char*trace="sftTSnNzpizvrPDBmlAVmlgmjlaRmjlgJkOIKmjlgJkOIKmjlmlgmjlaRmjlmlxsySF";
 T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_AWAIT_TILESET_FILENAME);
 if(strcmp(f.log,trace))fprintf(stderr,"actual %s\n",f.log);
 T(!strcmp(f.log,trace)&&f.tiles==2&&f.row_index==2);
 T(b.source_method==16602&&b.call_il==0xe7&&b.callee_method==16605&&eq(b.destination.layer,R(0))&&eq(b.destination.occurrence,R(1))&&eq(b.source,R(2))&&eq(b.filename,R(7)));
 for(size_t i=1;i<=strlen(trace);i++){reset(&f);f.fail=i;b=(MarvelOriginalTileLayerCopyBoundary){0};T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE&&!b.source_method&&f.n==i&&!strncmp(f.log,trace,i));reset(&f);f.lose=i;T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE&&!b.source_method&&f.n==i&&!strncmp(f.log,trace,i));}
 reset(&f);f.zero_outer=true;T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_AWAIT_TILESET_FILENAME&&!f.tiles&&!f.row_index&&!strcmp(f.log,"sftTSnNzpizvrPDBmlAVmlxsySF"));
 reset(&f);f.null_filename=true;T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_AWAIT_TILESET_FILENAME&&!b.filename.object&&!b.filename.lifetime);
 reset(&f);f.null_map=true;T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE&&!strcmp(f.log,"sftTSnNzpizvrPDBm"));
 reset(&f);f.null_row=true;T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE&&!strcmp(f.log,"sftTSnNzpizvrPDBmlAVmlgmj"));
 reset(&f);T(marvel_original_tile_layer_construct_copy_before_filename(&r,(MarvelOriginalRepresentativeRef){0},&o,&b)==MARVEL_ORIGINAL_TILE_COPY_INCOMPLETE&&!strcmp(f.log,"sftTSnNzpizvrPDB"));
 reset(&f);r.occurrence.lifetime++;T(marvel_original_tile_layer_construct_copy_before_filename(&r,R(2),&o,&b)==MARVEL_ORIGINAL_TILE_COPY_UNAVAILABLE&&!f.n);
 printf("PASS %u original TileLayer copy boundary checks\n",checks);
}
