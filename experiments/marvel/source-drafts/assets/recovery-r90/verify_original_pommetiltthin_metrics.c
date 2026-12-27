/* Read-only exact source glyph metric/extent qualification, no GPU or live owner. */
#include "marvel_grab_menu_font_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};}
static bool within(const int32_t a[4]){return a[0]>=0&&a[1]>=0&&a[2]>=0&&a[3]>=0&&a[0]<=4096&&a[2]<=4096-a[0]&&a[1]<=2862&&a[3]<=2862-a[1];}
int main(int argc,char**argv){assert(argc==3);MarvelCookedBytes l=file(argv[1]),f=file(argv[2]);MarvelCookedBytes paths[8];MarvelOriginalFontList list={0};assert(marvel_original_font_list_read(l,paths,8,&list)&&list.count==8&&marvel_cooked_string_equals(paths[5],"Fonts\\PommeTiltThinSettings"));
MarvelOriginalFontGlyph*g=calloc(32797,sizeof*g);uint8_t*seen=calloc(8192,1);MarvelOriginalGameFont font={0};assert(g&&seen&&marvel_original_game_font_read(f,g,32797,seen,&font)&&font.glyph_count==32797&&font.spacing==-1&&font.font_size==8&&font.space_size==4&&font.texture_count==1&&marvel_cooked_string_equals(font.texture_prefix,"Fonts/PommeTiltThinTexture"));
unsigned ascii=0;int wmin=INT_MAX,wmax=INT_MIN,kmin=INT_MAX,kmax=INT_MIN;for(size_t i=0;i<font.glyph_count;i++){const MarvelOriginalFontGlyph*q=g+i;assert(q->gradient_texture==0&&q->main_texture==0&&q->outline_texture==0&&within(q->zone)&&within(q->gradient_zone)&&within(q->outline_zone));if(q->code>=33&&q->code<=126){ascii++;if(q->zone[2]<wmin)wmin=q->zone[2];if(q->zone[2]>wmax)wmax=q->zone[2];if(q->kerning<kmin)kmin=q->kerning;if(q->kerning>kmax)kmax=q->kerning;}}
assert(ascii==94);printf("Exact independent source typed metrics: font ordinal5/8, %zu glyphs, spacing%d size%d space%d, one page4096x2862, all bounds, %u ASCII non-space glyphs widths%d..%d kerning%d..%d\n",font.glyph_count,font.spacing,font.font_size,font.space_size,ascii,wmin,wmax,kmin,kmax);free(g);free(seen);free((void*)l.data);free((void*)f.data);}
