/* Original exact English EULA source and complete original font/page + native
 * private file SHA readback; host plain Dialog layout only, no UI/consent. */
#include "marvel_native_dialog_ordinary.h"
#include "marvel_original_localization.h"
#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u}
static const char*root;
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);uint8_t*b=malloc((size_t)n);assert(n>0&&b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static MarvelCookedBytes path(const char*r,const char*k,const char*ext){char p[1024];int n=snprintf(p,sizeof p,"%s/%s%s",r,k,ext);assert(n>0&&(size_t)n<sizeof p);return file(p);}
void*dataReadFile(const char*key,size_t*n){MarvelCookedBytes b=path(root,key,"");*n=b.size;return(void*)b.data;}
static size_t name(const MarvelFrontendMenu*m,const char*k){for(size_t i=0;i<m->count;i++)if(marvel_cooked_string_equals(m->nodes[i].base.name,k))return i;abort();}
int main(int argc,char**argv){
 assert(argc==4);const char*r=argv[1],*content=argv[2],*popup=argv[3];
 MarvelCookedBytes list=path(r,"font-decoded-private/FontList",".decoded"),loc=path(r,"loc-decoded-private/English",".decoded"),menu=file(popup);
 MarvelOriginalLocOwner l={0};assert(marvel_original_loc_load(&l,0,loc,1));
 MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(4096,sizeof*m.fields),.capacity=128,.field_capacity=4096};assert(marvel_cooked_frontend_menu_read(B("Menu\\Project\\Popup"),menu,&m));
 const char*names[]={"TitleText","DialogControl"},*font[]={"Groundhog","AverageJoe"},*manifest[]={"font-groundhog-private","font-averagejoe-private"},*native[]={"native-font-groundhog-private-v1","native-font-averagejoe-private-v1"},*key[]={"eulaTitle","eulaMessage"};
 for(size_t i=0;i<2;i++){
  size_t node=name(&m,names[i]);const MarvelFrontendField *box=marvel_cooked_frontend_field(&m,node,"BoxSize"),*off=marvel_cooked_frontend_field(&m,node,"TextOffset"),*step=marvel_cooked_frontend_field(&m,node,"LineOffset"),*cs=marvel_cooked_frontend_field(&m,node,"Case"),*pad=marvel_cooked_frontend_field(&m,node,"AutoPadButtonLinesEnable");assert(box&&off&&step&&cs&&pad);
  char k[128],nativeRoot[1024];snprintf(k,sizeof k,"font-decoded-private/%sSettings",font[i]);snprintf(nativeRoot,sizeof nativeRoot,"%s/%s",r,native[i]);root=nativeRoot;
  MarvelCookedBytes decoded=path(r,k,".decoded"),receipt=path(r,manifest[i],".mfnb");MarvelNativePagedFont f={0};
  assert(marvel_native_paged_font_prepare(&f,receipt,list,decoded,1,8u<<20));
  MarvelCookedBytes pages[64];for(size_t j=0;j<f.page_count;j++){pages[j]=path(content,f.pages[j].source_key,".zxnb");assert(marvel_native_paged_font_register_page(&f,j,pages[j]));}
  assert(marvel_native_paged_font_init(&f)&&marvel_native_paged_font_live(&f));
  int idx=marvel_original_loc_index(&l,(MarvelCookedBytes){(const uint8_t*)key[i],strlen(key[i])});assert(idx>=0);
  MarvelNativeDialogOrdinary d={0};assert(marvel_native_dialog_ordinary_parse(&d,&f,l.languages[0].rows[idx].value,box->value.f[0]-2*off->value.f[0],(unsigned)cs->value.i[0]));
  float h;assert(marvel_native_dialog_ordinary_selection_height(&d,step->value.f[1],pad->value.flag,&h));assert(d.count>0);
  printf("Actual typed %s / %s lines=%zu source zone width=%.0f height=%.0f; line metrics:",names[i],font[i],d.count,d.width,h);
  for(size_t j=0;j<d.count;j++)printf(" [len=%zu,width=%.0f,baseline=%.0f,height=%.0f]",d.lines[j].size,d.lines[j].width,d.lines[j].baseline_height,d.lines[j].draw_height);puts("");
  if(i==0)assert(d.count==1);else {assert(d.count>=3);bool empty=false;for(size_t j=0;j<d.count;j++)if(!d.lines[j].size)empty=true;assert(empty);}
  marvel_native_dialog_ordinary_release(&d);size_t pc=f.page_count;assert(marvel_native_paged_font_release_unloaded(&f));for(size_t j=0;j<pc;j++)free((void*)pages[j].data);free((void*)decoded.data);free((void*)receipt.data);
 }
 marvel_original_loc_release(&l);free(m.nodes);free(m.fields);free((void*)menu.data);free((void*)loc.data);free((void*)list.data);puts("Host source line geometry and all exact native tile file identities PASS; no guest draw or EULA response.");return 0;
}
