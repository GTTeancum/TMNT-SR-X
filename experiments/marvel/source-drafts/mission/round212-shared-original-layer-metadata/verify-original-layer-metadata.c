#include "marvel_original_layer_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[10];
static MarvelOriginalRepresentativeRef ref(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[32];int n,fail,lose,map_reads,scale_reads;bool own,empty,null_map,null_row;int32_t width,height,s1,s2;MarvelOriginalNullableLayerRect old,written;bool dirty;}F;
static F reset(void){F f={0};f.own=true;f.width=7;f.height=3;f.s1=8;f.s2=12;return f;}
static bool step(F*f,char c){f->log[f->n++]=c;if(f->lose==f->n)f->own=false;return f->fail!=f->n;}
static bool own(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,ref(0));}
static bool map(void*p,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(l,ref(0)));*out=f->null_map?(MarvelOriginalRepresentativeRef){0}:ref(1+f->map_reads++);return step(f,'M');}
static bool len(void*p,MarvelOriginalRepresentativeRef a,int32_t*out){F*f=p;if(eq(a,ref(5)))*out=f->width;else{assert(eq(a,ref(f->map_reads)));*out=f->empty?0:f->height;}return step(f,'L');}
static bool row(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(a,ref(2)));*out=f->null_row?(MarvelOriginalRepresentativeRef){0}:ref(5);return step(f,'R');}
static bool scale(void*p,MarvelOriginalRepresentativeRef l,int32_t*out){F*f=p;assert(eq(l,ref(0)));*out=f->scale_reads++?f->s2:f->s1;return step(f,'S');}
static bool read_override(void*p,MarvelOriginalRepresentativeRef l,MarvelOriginalNullableLayerRect*out){F*f=p;assert(eq(l,ref(0)));*out=f->old;return step(f,'G');}
static bool same_rect(MarvelOriginalScreenRect a,MarvelOriginalScreenRect b){return a.x==b.x&&a.y==b.y&&a.width==b.width&&a.height==b.height;}
static bool neq(void*p,MarvelOriginalScreenRect a,MarvelOriginalScreenRect b,bool*out){*out=!same_rect(a,b);return step(p,'N');}
static bool write(void*p,MarvelOriginalRepresentativeRef l,MarvelOriginalNullableLayerRect r){F*f=p;assert(eq(l,ref(0)));f->written=r;return step(f,'W');}
static bool dirty(void*p,MarvelOriginalRepresentativeRef l,bool b){F*f=p;assert(eq(l,ref(0))&&b);f->dirty=b;return step(f,'D');}
int main(void){
 F f=reset();MarvelOriginalTileLayerMetadataOps o={&f,own,map,len,row,scale};
 int32_t n=-1;MarvelOriginalScreenVec2 size;MarvelOriginalScreenRect rect={1,2,3,4};
 T(marvel_original_tile_layer_width(ref(0),&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&n==7);T(!strcmp(f.log,"MLMRL"));
 f=reset();f.empty=true;T(marvel_original_tile_layer_width(ref(0),&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&n==0);T(!strcmp(f.log,"ML"));
 f=reset();T(marvel_original_tile_layer_height(ref(0),&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&n==3);T(!strcmp(f.log,"ML"));
 f=reset();T(marvel_original_tile_layer_size(ref(0),&o,&size)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&size.x==7&&size.y==3);T(!strcmp(f.log,"MLMRLML"));
 f=reset();T(marvel_original_tile_layer_rect(ref(0),&o,&rect)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same_rect(rect,(MarvelOriginalScreenRect){0,0,56,36}));T(!strcmp(f.log,"MLMRLSMLS"));
 for(int i=1;i<=9;i++){f=reset();f.fail=i;rect=(MarvelOriginalScreenRect){1,2,3,4};T(marvel_original_tile_layer_rect(ref(0),&o,&rect)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);T(same_rect(rect,(MarvelOriginalScreenRect){1,2,3,4}));f=reset();f.lose=i;T(marvel_original_tile_layer_rect(ref(0),&o,&rect)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);T(same_rect(rect,(MarvelOriginalScreenRect){1,2,3,4}));}
 f=reset();f.width=INT32_MAX;f.s1=2;f.height=INT32_MAX;f.s2=-2;T(marvel_original_tile_layer_rect(ref(0),&o,&rect)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&rect.width==-2&&rect.height==2);
 f=reset();f.null_map=true;T(marvel_original_tile_layer_width(ref(0),&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"M"));
 f=reset();f.null_row=true;T(marvel_original_tile_layer_width(ref(0),&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"MLMR"));
 f=reset();f.width=-1;T(marvel_original_tile_layer_width(ref(0),&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);
 f=reset();T(marvel_original_tile_layer_width(ref(1),&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 MarvelOriginalLayerBoundsMetadataOps b={&f,own,read_override,neq,write,dirty};
 MarvelOriginalNullableLayerRect absent={false,{99,99,99,99}},present={true,{1,2,3,4}};
 f=reset();T(marvel_original_layer_set_override_bounds(ref(0),&b,absent)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"G")&&!f.dirty);
 f=reset();T(marvel_original_layer_set_override_bounds(ref(0),&b,present)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"GWD")&&f.dirty&&f.written.has_value&&same_rect(f.written.value,present.value));
 f=reset();f.old=present;T(marvel_original_layer_set_override_bounds(ref(0),&b,absent)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"GWD")&&f.dirty&&!f.written.has_value);
 f=reset();f.old=present;T(marvel_original_layer_set_override_bounds(ref(0),&b,present)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"GN")&&!f.dirty);
 f=reset();f.old=present;f.old.value.x=3;T(marvel_original_layer_set_override_bounds(ref(0),&b,present)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"GNWD")&&f.dirty);
 for(int i=1;i<=4;i++){f=reset();f.old=present;f.old.value.x=3;f.fail=i;T(marvel_original_layer_set_override_bounds(ref(0),&b,present)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);f=reset();f.old=present;f.old.value.x=3;f.lose=i;T(marvel_original_layer_set_override_bounds(ref(0),&b,present)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 printf("PASS %u original retained layer metadata checks\n",checks);
}
