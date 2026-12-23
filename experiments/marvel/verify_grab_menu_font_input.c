/* Source-only host verifier. The dimension arguments come from full
 * private source XNB texture decoder, not fabricated live resource IDs. */
#include "marvel_grab_menu_font_input.h"
#include "marvel_paged_font_geometry.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static MarvelCookedBytes read_file(const char*p){
    FILE*f=fopen(p,"rb");assert(f);
    assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
    uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    return (MarvelCookedBytes){b,(size_t)n};
}
static bool inside(const int32_t r[4],int w,int h)
{return r[0]>=0&&r[1]>=0&&r[2]>=0&&r[3]>=0&&r[0]<=w&&r[1]<=h&&r[2]<=w-r[0]&&r[3]<=h-r[1];}
typedef struct Area{int64_t pixels;size_t pieces;} Area;
static bool piece(void*u,const MarvelPagedFontPiece*p){
    Area*a=u;assert(p->width>0&&p->height>0&&p->local_x>=0&&p->local_y>=0&&
      p->local_x+p->width<=MARVEL_FONT_TILE_SIZE&&p->local_y+p->height<=MARVEL_FONT_TILE_SIZE);
    assert(p->source_x==(int32_t)p->tile_x*MARVEL_FONT_TILE_SIZE+p->local_x&&
      p->source_y==(int32_t)p->tile_y*MARVEL_FONT_TILE_SIZE+p->local_y);
    a->pixels+=(int64_t)p->width*p->height;a->pieces++;return true;
}
int main(int argc,char**argv){
    assert(argc==7);MarvelCookedBytes a=read_file(argv[1]),b=read_file(argv[2]),paths[32];
    MarvelOriginalFontList l={0};assert(marvel_original_font_list_read(a,paths,32,&l));
    assert(l.count==8&&marvel_cooked_string_equals(paths[0],"Fonts\\NutshellNewsSettings"));
    MarvelOriginalFontGlyph *g=calloc(65536,sizeof(*g));uint8_t *seen=calloc(8192,1);
    assert(g&&seen);MarvelOriginalGameFont f={0};
    assert(marvel_original_game_font_read(b,g,65536,seen,&f));
    assert(f.glyph_count==32784&&f.texture_count==2&&marvel_cooked_string_equals(f.texture_prefix,"Fonts/NutshellNewsTexture"));
    int w[]={atoi(argv[3]),atoi(argv[5])},h[]={atoi(argv[4]),atoi(argv[6])};
    MarvelOriginalFontPage pages[2]={{.width=w[0],.height=h[0]},{.width=w[1],.height=h[1]}};
    size_t pieces=0,split=0;
    for(size_t i=0;i<f.glyph_count;i++){
      assert(g[i].main_texture>=0&&g[i].main_texture<2&&g[i].outline_texture>=0&&g[i].outline_texture<2&&g[i].gradient_texture>=0&&g[i].gradient_texture<2);
      assert(inside(g[i].zone,w[g[i].main_texture],h[g[i].main_texture]));
      assert(inside(g[i].outline_zone,w[g[i].outline_texture],h[g[i].outline_texture]));
      assert(inside(g[i].gradient_zone,w[g[i].gradient_texture],h[g[i].gradient_texture]));
      const int32_t*rects[]={g[i].zone,g[i].outline_zone,g[i].gradient_zone};
      for(size_t k=0;k<3;k++){
        Area a={0};assert(marvel_paged_font_glyph_pieces(&f,&g[i],(MarvelOriginalGlyphLayer)k,pages,2,piece,&a));
        assert(a.pixels==(int64_t)rects[k][2]*rects[k][3]);pieces+=a.pieces;if(a.pieces>1)split++;
      }
    }
    printf("Actual FontList %zu ordered rows, default exact font %zu glyphs spacing=%d size=%d space=%d, %zu pages, %zu rects in bounds, no native lease\n",
      l.count,f.glyph_count,f.spacing,f.font_size,f.space_size,f.texture_count,f.glyph_count*3);
    printf("Exact paged geometry: %zu pieces over %zu crossing glyph rects; no lost pixels.\n",pieces,split);
    MarvelOriginalGameFont keep=f;
    assert(!marvel_original_game_font_read((MarvelCookedBytes){b.data,b.size-1},g,65536,seen,&f));assert(f.glyph_count==keep.glyph_count);
    assert(!marvel_original_font_list_read((MarvelCookedBytes){a.data,a.size-1},paths,32,&l));
    free(g);free(seen);free((void*)a.data);free((void*)b.data);return 0;
}
