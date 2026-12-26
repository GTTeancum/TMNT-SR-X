#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Actual original typed source hierarchy fixture. Verifies the forward
 * parent/child traversal and SubMenuControl.Uninit's nested GameMenu
 * order from #14015/#14082/#14412. No MessageSystem, source manager or
 * native lifecycle is simulated by this host test. */
typedef struct Tree {
 MarvelFrontendMenu menu;
 MarvelCookedBytes source;
 bool visited[128];
 size_t count;
} Tree;
static Tree load(const char*base,const char*name,const char*key){
 char p[1024];assert(snprintf(p,sizeof p,"%s/%s.decoded",base,name)>0);
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);
 Tree t={.source={b,(size_t)n},.menu={.nodes=calloc(128,sizeof(MarvelFrontendNode)),.fields=calloc(2048,sizeof(MarvelFrontendField)),.capacity=128,.field_capacity=2048}};
 assert(t.menu.nodes&&t.menu.fields&&marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)key,strlen(key)},t.source,&t.menu));return t;
}
static size_t total,panels_done;
static const size_t panel_ord[]={3,7,11,15};
static void walk_tree(Tree*,Tree*);
static void walk_node(Tree*t,size_t i,Tree*panels){
 assert(i<t->menu.count&&!t->visited[i]);t->visited[i]=true;t->count++;total++;
 const MarvelFrontendNode*n=t->menu.nodes+i;
 for(size_t k=i+1;k<t->menu.count;k++)if(t->menu.nodes[k].parent==i)walk_node(t,k,panels);
 if(marvel_cooked_string_equals(n->base.reader_name,"ParisSerializer.SubMenuControlReadWriter")){
  assert(panels&&panels_done<4&&i==panel_ord[panels_done]);
  const MarvelFrontendField*f=marvel_cooked_frontend_field(&t->menu,i,"MenuPath");
  assert(f&&f->kind==MARVEL_FRONTEND_STRING&&marvel_cooked_string_equals(f->value.text,"Menu\\Project\\CharacterSelectPanel"));
  size_t index=panels_done++;printf("root SubMenu ordinal%zu, now nested GameMenu%zu forward roots\n",i,index);
  walk_tree(panels+index,NULL);
 }
}
static void walk_tree(Tree*t,Tree*panels){
 assert(!t->count);
 for(size_t j=0;j<t->menu.count;j++)if(t->menu.nodes[j].parent==SIZE_MAX)walk_node(t,j,panels);
 assert(t->count==t->menu.count);
}
static void release(Tree*t){free(t->menu.nodes);free(t->menu.fields);free((void*)t->source.data);}
int main(int argc,char**argv){
 assert(argc==2);
 Tree mission=load(argv[1],"MissionSelect","Menu\\Project\\MissionSelect");
 assert(mission.menu.count==92&&mission.menu.field_count==920);walk_tree(&mission,NULL);
 assert(total==92&&panels_done==0);printf("MissionSelect typed source forward Uninit tree %zu controls\n",total);release(&mission);
 total=panels_done=0;
 Tree hero=load(argv[1],"CharacterSelect","Menu\\Project\\CharacterSelect"),panels[4];
 assert(hero.menu.count==39&&hero.menu.field_count==294);
 for(size_t i=0;i<4;i++){panels[i]=load(argv[1],"CharacterSelectPanel","Menu\\Project\\CharacterSelectPanel");assert(panels[i].menu.count==18&&panels[i].menu.field_count==150);
   for(size_t k=0;k<i;k++)assert(panels[i].source.data!=panels[k].source.data&&panels[i].menu.nodes!=panels[k].menu.nodes);}
 walk_tree(&hero,panels);assert(total==111&&panels_done==4);printf("CharacterSelect typed source forward Uninit %zu controls, 4 independent retained nested GameMenus\n",total);
 release(&hero);for(size_t i=0;i<4;i++)release(panels+i);
 puts("Actual typed source hierarchy and original nested lifetime order HOST fixture PASS; no message callbacks or actual source context retirement.");
}
