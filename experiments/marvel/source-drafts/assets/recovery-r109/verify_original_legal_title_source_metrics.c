#include "marvel_original_localization.h"
#include "marvel_grab_menu_font_input.h"
#include "cooked_stage01_frontend_menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};
}
static const MarvelOriginalFontGlyph *find(const MarvelOriginalGameFont*f,int c){
 for(size_t i=0;i<f->glyph_count;i++)if(f->glyphs[i].code==c)return f->glyphs+i;return NULL;
}
static bool within(int32_t a[4],int w,int h){return a[0]>=0&&a[1]>=0&&a[2]>=0&&a[3]>=0&&a[0]<=w&&a[2]<=w-a[0]&&a[1]<=h&&a[3]<=h-a[1];}
static void source_line(const MarvelOriginalGameFont*f,const int*code,size_t units,size_t bytes,int width,int baseline,int height){
 int w=0,base=0,h=0;
 for(size_t i=0;i<units;i++){
  if(code[i]==32||code[i]==160){w+=f->space_size;continue;}
  const MarvelOriginalFontGlyph*g=find(f,code[i]);assert(g);
  w+=g->zone[2]+(i+1<units?f->spacing+g->kerning:0);if(-g->offset_y>base)base=-g->offset_y;if(g->zone[3]>h)h=g->zone[3];
 }
 assert(w==width&&base==baseline&&h==height);
 printf("source line bytes%zu units%zu width%d baseline%d draw%d\n",bytes,units,w,base,h);
}
int main(int argc,char**argv){
 assert(argc==6);
 MarvelCookedBytes loc=file(argv[1]),list=file(argv[2]),menu=file(argv[3]);MarvelOriginalLocOwner l={0};assert(marvel_original_loc_load(&l,0,loc,1));int idx=marvel_original_loc_index(&l,B("mnuTitleLegal"));assert(idx>=0);
 MarvelCookedBytes text=l.languages[0].rows[idx].value;assert(text.size==73);
 int code[2][128];size_t units[2]={0},bytes[2]={0},nl=0,copy=0;
 for(size_t i=0;i<text.size;i++){
  unsigned c=text.data[i];if(c=='\n'){assert(++nl==1);continue;}
  if(c==0xc2){assert(i+1<text.size&&text.data[i+1]==0xa9);i++;c=0xa9;bytes[nl]++;copy++;}
  else assert(c<128&&c!='['&&c!='\r');
  assert(units[nl]<128);code[nl][units[nl]++]=c;bytes[nl]++;
 }
 assert(copy==2&&nl==1&&units[0]==14&&units[1]==56&&bytes[0]==15&&bytes[1]==57);
 printf("Exact original English %zu rows, mnuTitleLegal ordinal%d, source bytes%zu, source UTF16 units71 including newline, 2 copyright symbols; no text output\n",l.languages[0].count,idx,text.size);
 MarvelCookedBytes paths[8];MarvelOriginalFontList f_list={0};assert(marvel_original_font_list_read(list,paths,8,&f_list)&&f_list.count==8&&marvel_cooked_string_equals(paths[0],"Fonts\\NutshellNewsSettings")&&marvel_cooked_string_equals(paths[2],"Fonts\\AverageJoeSettings"));
 MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(4096,sizeof *m.fields),.capacity=128,.field_capacity=4096};
 assert(m.nodes&&m.fields&&marvel_cooked_frontend_menu_read(B("Menu\\Project\\MainMenu"),menu,&m)&&m.count==38&&m.field_count==479);
 assert(marvel_cooked_string_equals(m.nodes[34].base.name,"LegalLines")&&m.nodes[34].parent==32);
 assert(marvel_cooked_string_equals(marvel_cooked_frontend_field(&m,34,"Text")->value.text,"mnuTitleLegal")&&marvel_cooked_string_equals(marvel_cooked_frontend_field(&m,34,"TextFont")->value.text,"AverageJoe"));
 const char*empty[]={"BoxTexturePath","MoreArrowPath","TextSound"};for(size_t i=0;i<3;i++)assert(!marvel_cooked_frontend_field(&m,34,empty[i])->value.text.size);
 assert(marvel_cooked_frontend_field(&m,34,"BoxSize")->value.f[0]==440&&marvel_cooked_frontend_field(&m,34,"BoxSize")->value.f[1]==40);
 for(size_t i=0;i<2;i++){
  MarvelCookedBytes b=file(argv[4+i]);MarvelOriginalFontGlyph*g=calloc(65536,sizeof *g);uint8_t seen[8192];MarvelOriginalGameFont f={0};
  assert(g&&marvel_original_game_font_read(b,g,65536,seen,&f));
  assert(f.texture_count==(i?1:2));int heights[]={i?2876:4096,299};
  for(size_t j=0;j<f.glyph_count;j++){
   MarvelOriginalFontGlyph*q=g+j;assert(q->main_texture>=0&&(size_t)q->main_texture<f.texture_count&&q->gradient_texture>=0&&(size_t)q->gradient_texture<f.texture_count&&q->outline_texture>=0&&(size_t)q->outline_texture<f.texture_count);
   assert(within(q->zone,4096,heights[q->main_texture])&&within(q->gradient_zone,4096,heights[q->gradient_texture])&&within(q->outline_zone,4096,heights[q->outline_texture]));
  }
  printf("source font ordinal%zu glyphs%zu pages%zu spacing%d font_size%d space%d all source bounds\n",i?2:0,f.glyph_count,f.texture_count,f.spacing,f.font_size,f.space_size);
  source_line(&f,code[0],units[0],bytes[0],i?68:76,i?9:10,i?10:11);
  source_line(&f,code[1],units[1],bytes[1],i?273:296,i?9:10,i?10:11);
  free(g);free((void*)b.data);
 }
 marvel_original_loc_release(&l);free(m.nodes);free(m.fields);free((void*)loc.data);free((void*)list.data);free((void*)menu.data);
 puts("Exact original raw source metric projection only; no native font tile or actual selected locale owner.");
}
