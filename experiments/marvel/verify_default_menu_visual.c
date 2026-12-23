/* HOST actual original EngineSettings/Global InputActionSets/Menu/Player
 * typed data. Isolated settings missing-slot and context proofs; no guest
 * raw device, user save, EULA or gameplay progression. */
#include "marvel_stage01_source_default_menu_visual.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool native_absent=true,native_available=true;
/* Explicit isolated HOST sample fixture, never built into native product. */
bool tmnxOriginalPadRead(unsigned i,TmnxOriginalPadSample*p){assert(i==0&&p);if(!native_available)return false;*p=(TmnxOriginalPadSample){.scan_epoch=1,.attached=!native_absent};return true;}
typedef struct Host {MarvelCookedBytes root,menu,player;bool missing;} Host;
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);fseek(f,0,2);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
static bool content(void*ctx,uint64_t gen,MarvelCookedBytes key,MarvelCookedBytes b)
{
 Host*h=ctx;assert(gen==1);MarvelCookedBytes actual={0};
 if(marvel_cooked_string_equals(key,"Global\\InputActionSets"))actual=h->root;
 else if(marvel_cooked_string_equals(key,"InputActions\\Menu"))actual=h->menu;
 else if(marvel_cooked_string_equals(key,"InputActions\\Player"))actual=h->player;
 return b.size==actual.size&&b.data==actual.data;
}
static bool missing(void*ctx,uint64_t s,uint64_t gen,MarvelCookedBytes f)
{Host*h=ctx;return h->missing&&s==2&&gen==1&&marvel_cooked_string_equals(f,"Settings.cfg");}
static bool defaults(void*ctx,uint64_t settings,uint64_t gen){return ((Host*)ctx)->missing&&settings==44&&gen==1;}
static bool visit(void*ctx,uint64_t c,uint64_t context,uint64_t v){(void)ctx;return c&&context&&v;}
static bool tick(void*ctx,uint64_t c,uint64_t v){(void)ctx;return c&&v;}
int main(int argc,char**argv)
{
 assert(argc==5);MarvelCookedBootEngineSettings engine;assert(marvel_cooked_boot_engine_settings(file(argv[1]),&engine));
 Host h={.root=file(argv[2]),.menu=file(argv[3]),.player=file(argv[4]),.missing=true};
 MarvelSourceInputRegistryOps ops={.ctx=&h,.owns_original_content=content,.owns_missing_settings=missing,
    .owns_settings_input_defaults=defaults,.owns_controller_visit=visit,.owns_controller_tick=tick};
 MarvelSourceInputRegistry*o=calloc(1,sizeof *o);assert(o);uint64_t seq=100;
 assert(marvel_source_input_registry_load(o,&ops,&seq,1,&engine,h.root,h.menu,h.player));
 assert(o->record_count==32&&o->menu.action_count==17&&o->player.action_count==15);
 assert(!marvel_source_input_owns_menu(o,&o->menu)); /* settings owner not yet ready */
 assert(marvel_source_input_registry_fresh_settings(o,44,2));
 
 MarvelSourceDefaultMenuVisual d={0};assert(marvel_source_default_menu_visual_prepare(&d,o,&seq));
 MarvelOriginalEffectiveAction a={0};const char*id="MenuStart";
 assert(marvel_source_default_menu_visual_effective(&d,(MarvelCookedBytes){(const uint8_t*)id,strlen(id)},d.id,&a));
 MarvelOriginalActionCombo combo={0};assert(marvel_source_default_menu_visual_owns(&d,&a)&&marvel_native_action_combo_select(&a,&combo));
 assert(combo.count==1&&combo.family==0&&combo.ids[0]==4);assert(!o->controller&&!o->gameplay);
 printf("HOST actual source default MenuController MenuStart: %zu rows actual source combo button=%d Windows family=%d, display only; disconnected source sample isolated fixture, no guest device.\n",a.input_count,combo.ids[0],combo.family);
 native_absent=false;assert(!marvel_source_default_menu_visual_owns(&d,&a));native_absent=true;
 native_available=false;assert(!marvel_source_default_menu_visual_owns(&d,&a));native_available=true;
 const MarvelSourceMenuAction*start=marvel_source_menu_action(&o->menu,"MenuStart");assert(start);
 assert(marvel_source_input_registry_invalidate_default(o,&start->base,true,false,0));
 assert(!marvel_source_default_menu_visual_effective(&d,(MarvelCookedBytes){(const uint8_t*)id,strlen(id)},d.id,&a));
 return 0;
}
