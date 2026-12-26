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
static MarvelCookedBytes loc(const MarvelOriginalLocOwner*l,const char*k){int idx=marvel_original_loc_index(l,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)});assert(idx>=0);printf("loc %s ordinal %d source UTF8 bytes%zu\n",k,idx,l->languages[0].rows[idx].value.size);return l->languages[0].rows[idx].value;}
int main(int argc,char**argv){assert(argc==4);const char*w=argv[1],*orig=argv[2];native=argv[3];MarvelCookedBytes list=path(w,"FontList",".decoded"),source_loc=path(w,"English",".decoded"),menu=path(w,"Popup",".decoded");
 MarvelOriginalLocOwner l={0};assert(marvel_original_loc_load(&l,0,source_loc,1));
 MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(4096,sizeof *m.fields),.capacity=128,.field_capacity=4096};assert(marvel_cooked_frontend_menu_read(B("Menu\\Project\\Popup"),menu,&m));assert(m.count==7&&m.field_count==114);
 const char*names[]={"Groundhog","AverageJoe"},*labels[]={"eulaTitle","eulaMessage"};for(size_t i=0;i<2;i++){char k[128];snprintf(k,sizeof k,"manifest/ScopeFont%s",names[i]);MarvelCookedBytes rec=path(native,k,".mfnb"),fd=path(w,names[i],".decoded"),pages[64];MarvelNativePagedFont f={0};assert(marvel_native_paged_font_prepare(&f,rec,list,fd,1,8u<<20));
 for(size_t j=0;j<f.page_count;j++){pages[j]=path(orig,f.pages[j].source_key,".zxnb");assert(marvel_native_paged_font_register_page(&f,j,pages[j]));}
 size_t pc=f.page_count;assert(marvel_native_paged_font_init(&f)&&marvel_native_paged_font_live(&f));size_t o=i?4:3;const MarvelFrontendField*box=marvel_cooked_frontend_field(&m,o,"BoxSize"),*off=marvel_cooked_frontend_field(&m,o,"TextOffset"),*mode=marvel_cooked_frontend_field(&m,o,"Case"),*dy=marvel_cooked_frontend_field(&m,o,"LineOffset"),*pad=marvel_cooked_frontend_field(&m,o,"AutoPadButtonLinesEnable");assert(box&&off&&mode&&dy&&pad);
 MarvelCookedBytes text=loc(&l,labels[i]);MarvelNativeDialogOrdinary q={0};assert(marvel_native_dialog_ordinary_parse(&q,&f,text,box->value.f[0]-2*off->value.f[0],(unsigned)mode->value.i[0]));float height;assert(marvel_native_dialog_ordinary_selection_height(&q,dy->value.f[1],pad->value.flag,&height));
 printf("font %s ordinal%zu pages%zu tiles%zu source box %.0fx%.0f text width %.0f lineY %.0f case%d autoPad%d selectionHeight%.0f lines%zu\n",names[i],f.font_index,pc,f.tile_count,box->value.f[0],box->value.f[1],q.width,dy->value.f[1],mode->value.i[0],pad->value.flag,height,q.count);
 for(size_t j=0;j<q.count;j++)printf(" line %zu bytes%zu units%zu width%.0f baseline%.0f draw%.0f\n",j,q.lines[j].size,q.lines[j].code_units,q.lines[j].width,q.lines[j].baseline_height,q.lines[j].draw_height);
 if(!i){const char*ids[]={"mnuAccept","mnuRefuse"};for(size_t z=0;z<2;z++){MarvelCookedBytes b=loc(&l,ids[z]);uint8_t*up=malloc(b.size);assert(up);for(size_t x=0;x<b.size;x++)up[x]=(b.data[x]>='a'&&b.data[x]<='z')?b.data[x]-32:b.data[x];MarvelNativeFontLineMeasure base,draw;assert(marvel_native_font_measure_line(&f,(MarvelCookedBytes){up,b.size},false,true,&base)&&marvel_native_font_measure_line(&f,(MarvelCookedBytes){up,b.size},false,false,&draw));printf(" option %s uppercase %.*s width%.0f baseline%.0f draw%.0f\n",ids[z],(int)b.size,up,draw.width,base.height,draw.height);free(up);}}
 marvel_native_dialog_ordinary_release(&q);assert(marvel_native_paged_font_release_unloaded(&f));for(size_t j=0;j<pc;j++)free((void*)pages[j].data);free((void*)rec.data);free((void*)fd.data);}
 marvel_original_loc_release(&l);free(m.nodes);free(m.fields);free((void*)menu.data);free((void*)list.data);free((void*)source_loc.data);puts("Actual source/native Popup font identity and measure PASS, no guest draw/input.");return 0;}
