/* Pure host source contract fixture; actual typed MainMenu, no live native
 * renderer, user/controller edge, title audio, EULA, Story or selection. */
#include "marvel_product_main_menu_init.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool menu(void*u,uint64_t id,const MarvelFrontendMenu*m){return u&&id&&m&&m->count==38;}
static bool ctl(void*u,const MarvelNativeMenuControl*c){return u&&c&&c->live;}
static bool ctx(void*u,uint64_t id,const MarvelNativeMenuTree*t){return u&&id==4&&t&&t->live;}
static bool dash(void*u,uint64_t id,bool b){return u&&id==4&&b;}
static bool arrow(void*u,uint64_t id,const char*k,uint64_t*r){assert(u&&id==4);*r=!strcmp(k,"HUD\\ArrowLeft")?5:!strcmp(k,"HUD\\ArrowRight")?6:0;return *r!=0;}
static bool ownsarrow(void*u,uint64_t id,const char*k,uint64_t r){uint64_t v;return arrow(u,id,k,&v)&&r==v;}
static bool state(void*u,MarvelProductMainMenuSettings*s){
 assert(u);*s=(MarvelProductMainMenuSettings){.language=0,.language_count=13,.filter=0,.display_mode=1,.display_width=640,.display_height=480,.game_width=480,.game_height=270,.game_scale=1.33333f,.volume={1,1,1,1},.subtitles=true,.vibration=true,.shaking=true,.damage_numbers=true,.vsync=true};return true;}
static bool language(void*u,size_t i,const char**n){static const char*names[]={"English","French","Japanese","German","Chinese","Spanish","SpanishLATAM","Italian","PortugueseBR","Korean","ChineseTrad","Russian","Ukranian"};assert(u&&i<13);*n=names[i];return true;}
static bool style(void*u,const MarvelProductMainMenuStyle*s){return u&&!strcmp(s->font,"Groundhog")&&s->source_case==2&&s->shadow_y==1;}
static bool button(void*u,uint64_t id,const char*f,uint32_t text,uint32_t line,uint32_t grad,float x,float y,unsigned c){return u&&id==4&&!strcmp(f,"PommeTilt")&&text==0xffffffff&&line==0xff000000&&!grad&&!x&&y==1&&c==2;}
static bool reset(void*u,uint64_t id,MarvelNativeMenuTree*t){return ctx(u,id,t);}
static bool save(void*u,unsigned*s){assert(u);*s=255;return true;}
static bool version(void*u,const char**s){assert(u);*s="1.0.0.12208";return true;}
static bool ver(void*u,uint64_t id,const char*s){return u&&id&&s&&!strcmp(s,"1.0.0.12208");}
static bool color(void*u,uint64_t id,uint32_t c){return u&&id&&!c;}
static bool press(void*u,uint64_t id,float a,float b){return u&&id&&a>=0&&a<=1&&b>=0&&b<=1;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));size_t n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==n);fclose(f);
 MarvelFrontendNode nodes[128];MarvelFrontendField fields[1024];MarvelFrontendMenu m={.nodes=nodes,.fields=fields,.capacity=128,.field_capacity=1024};
 const char*k="Menu\\Project\\MainMenu";assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},(MarvelCookedBytes){b,n},&m));
 uint64_t seq=10;int fixture=1;MarvelNativeMenuTree t={0};MarvelNativeMenuArtOps a={.ctx=&fixture,.owns_loaded_menu=menu,.init_control_base=ctl,.init_control_derived=ctl,.owns_control=ctl};
 assert(marvel_native_menu_tree_init(&t,&m,1,&seq,&a));
 MarvelProductMainMenuInit p={0};MarvelProductMainMenuInitOps o={&fixture,ctx,ctx,dash,arrow,ownsarrow,state,language,style,button,reset,save,version,ver,color,press};
 assert(marvel_product_main_menu_init(&p,&o,4,&t,&seq)&&p.count==30&&p.items[4].hidden&&p.items[2].type==MARVEL_MAIN_NOTIFICATION_ITEM);
 assert(p.items[9].type==MARVEL_MAIN_NOTIFICATION_ITEM&&p.items[10].type==MARVEL_MAIN_NOTIFICATION_ITEM);
 assert(p.items[14].value_count==21&&p.items[14].value==20&&!p.items[14].values_wrap);
 assert(!strcmp(p.items[24].choices[0].raw,"480x270")&&!p.items[24].enabled);
 assert(marvel_product_main_menu_reset_title(&p)&&marvel_product_main_menu_init_owns(&p)&&p.title->visible&&!p.main_group->visible);
 bool input=false;assert(marvel_product_main_menu_title_visual_tick(&p,.016f,&input)&&input);
 p.delay_tick=true;float timer=p.title_timer;assert(marvel_product_main_menu_title_visual_tick(&p,.016f,&input)&&!input&&p.title_timer==timer);
 free(b);puts("actual typed MainMenu 38 controls, source dynamic 30 items/17 options, title reset/alpha/delay source contract PASS (host fixtures)");return 0;
}
