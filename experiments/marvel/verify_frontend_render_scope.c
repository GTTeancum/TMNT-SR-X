/* HOST actual source menu, actual StageData/CharacterInfo/GameSettings and
 * actual native animation files. Isolated constructor state is not a guest
 * frontend context, consent, file save, user selection or input. */
#include "marvel_stage01_source_hero_grid_scope.h"
#include "animdata.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);fseek(f,0,2);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
static MarvelCookedBytes k(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool inventory(void*c,uint64_t m,uint64_t content,const MarvelStage01CharacterInfo *const *rows,size_t n){(void)c;return m&&content&&rows&&n==15;}
static bool missing(void*c,uint64_t storage,uint64_t gen,unsigned player,unsigned slot){(void)c;return storage==11&&gen==1&&player==0&&slot==0;}
static bool owners(void*c,const MarvelSourceCharacterCatalog*a,const MarvelStageDataCatalogOwner*s,const MarvelSourceSaveSettings*g){(void)c;return a&&a->sealed&&s&&s->live&&g&&g->ready;}
static bool done(void*c,uint64_t id){(void)c;return id!=0;}
static bool cheat(void*c,unsigned id,bool*out){(void)c;assert(id==51||id==52);*out=false;return true;}
static bool dlc(void*c,MarvelCookedBytes id,bool*out){(void)c;assert(id.size);*out=false;return true;}
static bool owned_menu(void*c,const MarvelFrontendMenu*m,uint64_t source){(void)c;return m&&m->count&&source==11;}
static bool grid_globals(void*c,const MarvelSourceCharacterCatalog*a,const MarvelStageDataCatalogOwner*s){(void)c;return a&&a->sealed&&s&&s->live;}
static bool owned_sc(void*c,const MarvelStageDataCatalogOwner*s){(void)c;return s&&s->live&&s->count==16;}
static bool owned_save(void*c,const MarvelSourceSaveOwner*s){(void)c;return s&&s->live&&!s->save.accepted_eula;}
static bool rect(void*c,const MarvelNativeMenuControl*n,const char*clip,int32_t out[4]){
 AnimSet*s=c;assert(n);int i=animFind(s,clip);if(i<0)return false;const TanmFrame*f=s->frames+s->anims[i].firstFrame;
 out[0]=f->rectX;out[1]=f->rectY;out[2]=f->rectW;out[3]=f->rectH;return true;}
static unsigned lines,blue;
static bool line(void*c,float x,float y,float a,float b,unsigned thickness,uint32_t rgba,float zz){
 (void)c;assert(x!=a||y!=b);assert(thickness==2&&zz==0);++lines;
 if(rgba==0xffffb219)++blue;else assert(rgba==0xff8c828c);return true;}
static MarvelFrontendMenu menu(const char*key,const char*path){
 MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(4096,sizeof *m.fields),.capacity=128,.field_capacity=4096};
 assert(marvel_cooked_frontend_menu_read(k(key),file(path),&m));return m;}
int main(int argc,char**argv)
{
 assert(argc==25);
 uint64_t serial=100;MarvelSourceSaveSettings gs;assert(marvel_source_save_settings_read(file(argv[1]),&gs));
 MarvelStageDataCatalogOwner sc={0};MarvelStageDataObject stages[64];assert(marvel_stage_data_catalog_capture(&sc,file(argv[2]),stages,64,&serial));
 MarvelStage01CharacterInfo*c=calloc(15,sizeof*c);const MarvelStage01CharacterInfo*rows[15];
 for(size_t i=0;i<15;++i){MarvelCookedRoleField*f=calloc(512,sizeof*f);assert(marvel_stage01_character_info_decode(file(argv[i+3]),1000+i,11,f,512,c+i));rows[i]=c+i;}
 MarvelSourceCharacterCatalog catalog={0};assert(marvel_source_character_catalog_load(&catalog,10,11,rows,15,inventory,NULL));
 MarvelSourceSaveOps so={.owns_missing_native_slot=missing,.owns_catalog=owners,.send_original_done_loading9=done,.read_cheat_active=cheat,.read_original_dlc_unlocked=dlc};
 MarvelSourceSaveOwner save={0};assert(marvel_source_save_create_new(&save,&so,&serial,11,1,0,0,&catalog,&sc,&gs));
 AnimSet a={0};MarvelCookedBytes ab=file(argv[18]);assert(animDataParse(&a,(void*)ab.data,ab.size));
 MarvelFrontendScopeOps ops={.ctx=&a,.owns_source_menu=owned_menu,.owns_source_catalog=owned_sc,.owns_source_save=owned_save,.frame_rect=rect};
 MarvelFrontendMenu map=menu("Menu\\Project\\MissionSelect",argv[19]),character=menu("Menu\\Project\\CharacterSelect",argv[20]),panel=menu("Menu\\Project\\CharacterSelectPanel",argv[21]);
 MarvelFrontendRenderScope*m=calloc(1,sizeof*m),*null=calloc(1,sizeof*null),*h=calloc(1,sizeof*h);assert(m&&h&&null);
 assert(marvel_frontend_render_scope_project(m,&map,11,&serial,&ops));
 assert(marvel_frontend_render_scope_mission(m,&sc,&save,k("Stage01"),480));
 assert(m->item_count==16&&m->visual_stage==stages&&!save.save.accepted_eula&&save.save.save_disabled&&!save.save.used);
 size_t locked=0,selected=0,complete=0;
 for(size_t i=0;i<m->item_count;++i){locked+=m->items[i].locked;selected+=m->items[i].selected;complete+=m->items[i].completed;}
 assert(locked==14&&selected==1&&complete==1);
 assert(marvel_cooked_string_equals(m->overrides[26].loc_id,"locNewYork")&&marvel_cooked_string_equals(m->overrides[27].loc_id,"lvlStage01"));
 assert(m->tree.node[23].x==240.f&&m->tree.node[23].y==109.f&&m->group_x==-29.f);
 for(size_t i=0;i<m->tree.count;++i)if(m->clip[i].size){char b[128];assert(m->clip[i].size<sizeof b);memcpy(b,m->clip[i].data,m->clip[i].size);b[m->clip[i].size]=0;assert(animFind(&a,b)>=0);}
 assert(marvel_frontend_render_scope_lines(m,m->tree.node+3,line,NULL)&&lines==20&&blue==1);
 assert(marvel_frontend_render_scope_project(null,&map,11,&serial,&ops)&&marvel_frontend_render_scope_mission(null,&sc,NULL,k("Stage01"),480));
 assert(null->item_count==16&&!null->visual_stage&&!null->tree.node[23].visible&&marvel_cooked_string_equals(null->clip[0],"BGLevelPrologue"));
 assert(marvel_frontend_render_scope_project(h,&character,11,&serial,&ops)&&marvel_frontend_render_scope_character(h,&sc,k("Stage01"),4));
 assert(h->source_max_players==4&&h->visual_stage==stages);
 MarvelSourceHeroGridScope nohost={0},fresh={0};
 assert(marvel_source_hero_grid_scope_prepare(&nohost,h,&catalog,NULL,NULL,grid_globals,cheat,dlc));
 assert(marvel_source_hero_grid_scope_prepare(&fresh,h,&catalog,&save,NULL,grid_globals,cheat,dlc));
 size_t nohost_locked=0,fresh_locked=0,recommended=0;
 for(size_t i=0;i<catalog.count;++i){bool n,f,r;
  assert(marvel_source_hero_grid_scope_locked(&nohost,0,catalog.rows[i],&n)&&marvel_source_hero_grid_scope_locked(&fresh,save.save.id,catalog.rows[i],&f)&&marvel_source_hero_grid_scope_recommended(&nohost,catalog.rows[i],&r));
  nohost_locked+=n;fresh_locked+=f;recommended+=r;
 }
 printf("HOST actual original CharacterInfo.IsLocked(null)=%zu locked vs constructor unaccepted fresh Save=%zu; %zu actual recommended.\n",nohost_locked,fresh_locked,recommended);
 assert(nohost_locked==0&&fresh_locked==4&&recommended==2);
 for(unsigned i=0;i<4;++i){
  MarvelFrontendRenderScope*p=calloc(1,sizeof*p);assert(p);
  assert(marvel_frontend_render_scope_project(p,&panel,11,&serial,&ops)&&marvel_frontend_render_scope_panel(p,i,4));
  assert(!p->tree.node[0].visible&&p->tree.node[16].visible&&!p->clip[16].size);
  if(i>0){char expected[128];snprintf(expected,sizeof expected,"Animations\\Menu\\CharacterSelect\\PlayerCapsule\\PlayerCapsuleP%u",i+1);assert(!strcmp(p->panel_path,expected));
    AnimSet v={0};MarvelCookedBytes vb=file(argv[21+i]);assert(animDataParse(&v,(void*)vb.data,vb.size)&&animFind(&v,"Frame")>=0);animDataFree(&v);
  }else assert(!p->panel_path[0]);free(p);
 }
 printf("HOST original map source: 16 items, 14 locked, 1 selected visual only, 1 Prologue completed, %u paths (%u blue), actual Stage01 map x=%g cursor(%g,%g), exact loc title/location. Original no-host separate no selected. Actual 4 idle panel source visibility and 3 original P2/P3/P4 Frame native clips; no user input, context, consent, or save mutation.\n",lines,blue,m->group_x,m->tree.node[23].x,m->tree.node[23].y);
 return 0;
}
