/* Actual source MissionSelect controls and current original English source
 * loc rows, actual complete native font file hashes. Host text geometry;
 * no renderer/context/input selection or user action. */
#include "marvel_native_dialog_ordinary.h"
#include "marvel_original_localization.h"
#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u}
static const char*root;
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
static MarvelCookedBytes path(const char*r,const char*k,const char*ext){char p[1024];int n=snprintf(p,sizeof p,"%s/%s%s",r,k,ext);assert(n>0&&(size_t)n<sizeof p);return file(p);}
void*dataReadFile(const char*key,size_t*n){MarvelCookedBytes b=path(root,key,"");*n=b.size;return(void*)b.data;}
int main(int argc,char**argv){
 assert(argc==4);const char*r=argv[1],*content=argv[2];MarvelCookedBytes list=path(r,"font-decoded-private/FontList",".decoded"),loc=path(r,"loc-decoded-private/English",".decoded"),menu=file(argv[3]);
 MarvelOriginalLocOwner l={0};assert(marvel_original_loc_load(&l,0,loc,1));MarvelFrontendMenu m={.nodes=calloc(128,sizeof*m.nodes),.fields=calloc(4096,sizeof*m.fields),.capacity=128,.field_capacity=4096};assert(marvel_cooked_frontend_menu_read(B("Menu\\Project\\MissionSelect"),menu,&m));
 /* Actual source UpdateStageInfo original StageData.LocationName and
  * generated StageData.StageName LocIDs verified by original reader owner. */
 const char*names[]={"StageName","Location","MenuTextControl"},*font[]={"Groundhog","PommeTiltThin","Groundhog"},*manifest[]={"font-groundhog-private","font-pommetiltthin-private","font-groundhog-private"},*native[]={"native-font-groundhog-private-v1","native-font-pommetiltthin-private-v1","native-font-groundhog-private-v1"},*key[]={"locNewYork","lvlStage01","mnuMissionSelect"};
 for(size_t i=0;i<3;i++){
  const size_t ordinals[]={26,27,41};size_t ord=ordinals[i];
  assert(ord<m.count&&marvel_cooked_string_equals(m.nodes[ord].base.name,names[i]));
  if(i==2){const MarvelFrontendField*t=marvel_cooked_frontend_field(&m,ord,"Text");assert(t&&t->kind==MARVEL_FRONTEND_STRING&&marvel_cooked_string_equals(t->value.text,key[i]));}
  assert(ord<m.count);const MarvelFrontendField*tf=marvel_cooked_frontend_field(&m,ord,"TextFont"),*cs=marvel_cooked_frontend_field(&m,ord,"Case");assert(tf&&tf->kind==MARVEL_FRONTEND_FONT&&marvel_cooked_string_equals(tf->value.text,font[i])&&cs&&cs->kind==MARVEL_FRONTEND_I32);
  char k[128],nativeRoot[1024];snprintf(k,sizeof k,"font-decoded-private/%sSettings",font[i]);snprintf(nativeRoot,sizeof nativeRoot,"%s/%s",r,native[i]);root=nativeRoot;
  MarvelCookedBytes decoded=path(r,k,".decoded"),receipt=path(r,manifest[i],".mfnb");MarvelNativePagedFont f={0};assert(marvel_native_paged_font_prepare(&f,receipt,list,decoded,1,8u<<20));MarvelCookedBytes pages[64];for(size_t j=0;j<f.page_count;j++){pages[j]=path(content,f.pages[j].source_key,".zxnb");assert(marvel_native_paged_font_register_page(&f,j,pages[j]));}assert(marvel_native_paged_font_init(&f)&&marvel_native_paged_font_live(&f));
  int idx=marvel_original_loc_index(&l,(MarvelCookedBytes){(const uint8_t*)key[i],strlen(key[i])});assert(idx>=0);MarvelCookedBytes t=l.languages[0].rows[idx].value;assert(t.size<256);uint8_t upper[256];memcpy(upper,t.data,t.size);if(cs->value.i[0]==2)for(size_t j=0;j<t.size;j++){assert(upper[j]<128);if(upper[j]>='a'&&upper[j]<='z')upper[j]-=32;}else assert(cs->value.i[0]==0);
  if(i==1){const MarvelFrontendField*box=marvel_cooked_frontend_field(&m,ord,"BoxSize"),*off=marvel_cooked_frontend_field(&m,ord,"TextOffset"),*step=marvel_cooked_frontend_field(&m,ord,"LineOffset"),*pad=marvel_cooked_frontend_field(&m,ord,"AutoPadButtonLinesEnable");assert(box&&off&&step&&pad);MarvelNativeDialogOrdinary d={0};assert(marvel_native_dialog_ordinary_parse(&d,&f,t,box->value.f[0]-2*off->value.f[0],(unsigned)cs->value.i[0]));float h;assert(marvel_native_dialog_ordinary_selection_height(&d,step->value.f[1],pad->value.flag,&h)&&d.count==1);printf("Actual MissionSelect %s source loc %s, one source line width %.0f of %.0f, height %.0f\n",names[i],key[i],d.lines[0].width,d.width,h);marvel_native_dialog_ordinary_release(&d);}
  else {MarvelNativeFontLineMeasure q;assert(marvel_native_font_measure_line(&f,(MarvelCookedBytes){upper,t.size},false,false,&q)&&q.width>0);printf("Actual MissionSelect %s source loc %s width %.0f height %.0f\n",names[i],key[i],q.width,q.height);}
  size_t np=f.page_count;assert(marvel_native_paged_font_release_unloaded(&f));for(size_t j=0;j<np;j++)free((void*)pages[j].data);free((void*)decoded.data);free((void*)receipt.data);
 }
 marvel_original_loc_release(&l);free(m.nodes);free(m.fields);free((void*)list.data);free((void*)loc.data);free((void*)menu.data);puts("Actual source font/loc/control geometry and complete native font files PASS; no gameplay/menu state commit.");return 0;
}
