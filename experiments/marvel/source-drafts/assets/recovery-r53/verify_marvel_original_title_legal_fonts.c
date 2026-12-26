#include "marvel_native_dialog_ordinary.h"
#include "marvel_original_localization.h"
#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static const char*native;
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");if(!f){fprintf(stderr,"open %s\n",p);abort();}assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static MarvelCookedBytes path(const char*r,const char*k,const char*ext){char p[1024];int n=snprintf(p,sizeof p,"%s/%s%s",r,k,ext);assert(n>0&&(size_t)n<sizeof p);for(char*q=p;*q;q++)if(*q=='\\')*q='/';return file(p);}
void*dataReadFile(const char*key,size_t*n){MarvelCookedBytes b=path(native,key,"");*n=b.size;return(void*)b.data;}
int main(int argc,char**argv){assert(argc==5);const char*w=argv[1],*orig=argv[2];native=argv[3];MarvelCookedBytes list=path(w,"FontList",".decoded"),loc=path(w,"English",".decoded"),menu=file(argv[4]);
 MarvelOriginalLocOwner l={0};assert(marvel_original_loc_load(&l,0,loc,1));int idx=marvel_original_loc_index(&l,B("mnuTitleLegal"));assert(idx>=0);MarvelCookedBytes text=l.languages[0].rows[idx].value;size_t ncopyright=0;for(size_t i=0;i+1<text.size;i++)if(text.data[i]==0xc2&&text.data[i+1]==0xa9)++ncopyright;assert(ncopyright==2);
 MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(4096,sizeof *m.fields),.capacity=128,.field_capacity=4096};assert(marvel_cooked_frontend_menu_read(B("Menu\\Project\\MainMenu"),menu,&m)); assert(m.count==38&&m.field_count==479);size_t o=34;assert(marvel_cooked_string_equals(m.nodes[o].base.name,"LegalLines"));
 const MarvelFrontendField *box=marvel_cooked_frontend_field(&m,o,"BoxSize"),*off=marvel_cooked_frontend_field(&m,o,"TextOffset"),*mode=marvel_cooked_frontend_field(&m,o,"Case"),*dy=marvel_cooked_frontend_field(&m,o,"LineOffset");
 assert(box&&off&&mode&&dy);assert(box->value.f[0]==440&&box->value.f[1]==40&&off->value.f[0]==0&&off->value.f[1]==0&&dy->value.f[1]==12&&mode->value.i[0]==0);
 const char*names[]={"NutshellNews","AverageJoe"};for(size_t i=0;i<2;i++){char k[128];snprintf(k,sizeof k,"manifest/ScopeFont%s",names[i]);MarvelCookedBytes rec=path(native,k,".mfnb"),fd=path(w,names[i],".decoded"),pages[64];MarvelNativePagedFont f={0};assert(marvel_native_paged_font_prepare(&f,rec,list,fd,1,8u<<20));assert(f.font_index==(i?2:0));
 for(size_t j=0;j<f.page_count;j++){pages[j]=path(orig,f.pages[j].source_key,".zxnb");assert(marvel_native_paged_font_register_page(&f,j,pages[j]));}
 size_t pc=f.page_count;assert(marvel_native_paged_font_init(&f)&&marvel_native_paged_font_live(&f));MarvelNativeDialogOrdinary q={0};assert(marvel_native_dialog_ordinary_parse(&q,&f,text,box->value.f[0],(unsigned)mode->value.i[0]));size_t units=0,bytes=0;for(size_t j=0;j<q.count;j++){units+=q.lines[j].code_units;bytes+=q.lines[j].size;printf("font %s line %zu bytes %zu UTF16 units %zu width %.0f baseline %.0f draw %.0f\n",names[i],j,q.lines[j].size,q.lines[j].code_units,q.lines[j].width,q.lines[j].baseline_height,q.lines[j].draw_height);}assert(bytes-units==2);printf("PASS exact source font ordinal %zu pages%zu tiles%zu textbytes%zu source units%zu generated lines%zu.\n",f.font_index,f.page_count,f.tile_count,text.size,units,q.count);
 marvel_native_dialog_ordinary_release(&q);assert(marvel_native_paged_font_release_unloaded(&f));for(size_t j=0;j<pc;j++)free((void*)pages[j].data);free((void*)rec.data);free((void*)fd.data);}
 marvel_original_loc_release(&l);free(m.nodes);free(m.fields);free((void*)menu.data);free((void*)list.data);free((void*)loc.data);puts("Actual source/native identity and original Dialog ordinary copyright codeunit both fonts PASS.");return 0;}
