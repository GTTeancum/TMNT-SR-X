#include "marvel_original_frontend_retained_metadata.h"
#include <assert.h>
#include <stdio.h>
typedef struct T {int visread,parents,visits,fail;bool leaf,ancestor,panelnull;MarvelOriginalAnimatorRef p1,p2,anim,panels;} T;
static bool own(void *x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){(void)x;return a->object&&a->source_visit&&(m==14071||m==14058||m==15117);}
static bool visible(void*x,const MarvelOriginalAnimatedObjectCall*a,bool*r){T*t=x;++t->visread;*r=a->object==1?t->leaf:t->ancestor;return true;}
static bool parent(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){T*t=x;++t->parents;*r=a->object==1?(t->parents==1?t->p1:t->p2):0;return true;}
static bool visit(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned*m,MarvelOriginalAnimatedObjectCall*v){T*t=x;++t->visits;*m=t->fail==1?999:14071;*v=(MarvelOriginalAnimatedObjectCall){t->fail==2?r+1:r,a->source_visit+1};return true;}
static bool animator(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){(void)a;*r=((T*)x)->anim;return true;}
static bool pown(void*x,const MarvelSelectionPanelCall*a,unsigned m){(void)x;return a->panel==10&&(m==1684||m==1688||m==1699||m==1696||m==1698);}
static bool pbool(void*x,const MarvelSelectionPanelCall*a,unsigned m,bool*r){(void)x;(void)a;*r=m!=1688;return true;}
static bool pfield(void*x,const MarvelSelectionPanelCall*a,unsigned m,MarvelOriginalAnimatorRef*r){(void)a;assert(m==1696||m==1698);*r=((T*)x)->panelnull?0:1;return true;}
static bool control(void*x,const MarvelSelectionPanelCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatedObjectCall*v){T*t=x;assert(m==14071||m==15117);++t->visits;*v=(MarvelOriginalAnimatedObjectCall){r,a->source_visit+(t->fail==3?0:1)};return true;}
static bool cown(void*x,const MarvelSelectionContainerCall*a,unsigned m){(void)x;return a->container==20&&(m==2091||m==2092);}
static bool panels(void*x,const MarvelSelectionContainerCall*a,MarvelOriginalAnimatorRef*r){(void)a;*r=((T*)x)->panels;return true;}
static bool maxplayers(void*x,const MarvelSelectionContainerCall*a,int32_t*r){(void)x;(void)a;*r=-3;return true;}
static bool sown(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){(void)x;return a->object==30&&m==1629;}
static bool changed(void*x,const MarvelOriginalAnimatedObjectCall*a,bool*r){(void)x;(void)a;*r=true;return true;}
int main(void){T t={0};MarvelMenuObjectMetadataOps mo={own,visible,parent,visit,animator};MarvelFrontendRetainedOps o={&mo,pown,pbool,pfield,control,cown,panels,maxplayers,sown,changed};MarvelOriginalAnimatedObjectCall a={1,100},s={30,300};MarvelSelectionPanelCall p={10,1000};MarvelSelectionContainerCall c={20,2000};bool b=true;MarvelOriginalAnimatorRef r=99;int32_t n=0;unsigned checks=0;
#define CK(q) do{assert(q);++checks;}while(0)
CK(marvel_original_menu_object_get_visible(&mo,&t,&a,&b)&&!b&&t.parents==0&&t.visread==1);
t=(T){.leaf=true};CK(marvel_original_menu_object_get_visible(&mo,&t,&a,&b)&&b&&t.parents==1);
t=(T){.leaf=true,.p1=2,.p2=3};CK(marvel_original_menu_object_get_visible(&mo,&t,&a,&b)&&!b&&t.parents==2&&t.visread==2&&t.visits==1);
t=(T){.leaf=true,.p1=2,.p2=3,.ancestor=true};CK(marvel_original_menu_object_get_visible(&mo,&t,&a,&b)&&b&&t.parents==3&&t.visread==2);
t=(T){.leaf=true,.p1=2,.p2=3,.fail=1};b=true;CK(!marvel_original_menu_object_get_visible(&mo,&t,&a,&b)&&b&&t.visread==1);
t=(T){.leaf=true,.p1=2,.p2=3,.fail=2};CK(!marvel_original_menu_object_get_visible(&mo,&t,&a,&b)&&b);
t=(T){0};CK(marvel_original_menu_object_get_parent(&mo,&t,&a,&r)&&r==0);
t=(T){.panelnull=true};CK(marvel_original_selection_panel_metadata_bool(&o,&t,&p,1696,&b)&&!b&&t.visread==0);
t=(T){.leaf=true};CK(marvel_original_selection_panel_metadata_bool(&o,&t,&p,1696,&b)&&b&&t.visits==1);
CK(marvel_original_selection_panel_metadata_bool(&o,&t,&p,1684,&b)&&b&&marvel_original_selection_panel_metadata_bool(&o,&t,&p,1688,&b)&&!b&&marvel_original_selection_panel_metadata_bool(&o,&t,&p,1699,&b)&&b);
t=(T){.anim=77};CK(marvel_original_selection_panel_get_animator(&o,&t,&p,&r)&&r==77);
t=(T){0};CK(marvel_original_selection_panel_get_animator(&o,&t,&p,&r)&&r==0);
t=(T){.fail=3,.anim=77};r=99;CK(!marvel_original_selection_panel_get_animator(&o,&t,&p,&r)&&r==99);
t=(T){.panels=55};CK(marvel_original_selection_container_get_panels(&o,&t,&c,&r)&&r==55&&marvel_original_selection_container_get_max_player_allowed(&o,&t,&c,&n)&&n==-3);
t=(T){0};CK(marvel_original_selection_container_get_panels(&o,&t,&c,&r)&&r==0);
CK(marvel_original_character_select_get_modifiers_changed(&o,&t,&s,&b)&&b);
printf("PASS %u frontend retained metadata source checks\n",checks);return 0;
}
