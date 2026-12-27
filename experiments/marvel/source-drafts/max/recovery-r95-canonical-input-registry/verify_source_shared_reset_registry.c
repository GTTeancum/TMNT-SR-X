/* HOST actual original EngineSettings/Global InputActionSets/Menu/Player
 * typed data. Isolated settings missing-slot and context proofs; no guest
 * raw device, user save, EULA or gameplay progression. */
#include "marvel_stage01_source_input_registry.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
/* HOST typed source registry capability fixture, no actual device/frame. */
static bool fixture_binding(void*ctx,const MarvelSourceInputRegistry*o)
{return ctx==o&&o->source_product_ctor&&o->ready&&o->settings_ready&&!o->controller&&!o->gameplay&&o->record_count==32;}
int main(int argc,char**argv)
{
 assert(argc==5);MarvelCookedBootEngineSettings engine;assert(marvel_cooked_boot_engine_settings(file(argv[1]),&engine));
 Host h={.root=file(argv[2]),.menu=file(argv[3]),.player=file(argv[4]),.missing=true};
 MarvelSourceInputRegistryOps ops={.ctx=&h,.owns_original_content=content,.owns_missing_settings=missing,
    .owns_settings_input_defaults=defaults,.owns_controller_visit=visit,.owns_controller_tick=tick};
 MarvelSourceInputRegistry*o=calloc(1,sizeof *o);assert(o);uint64_t seq=100;
 assert(marvel_source_input_registry_product_ctor(o,1,&seq));
 assert(marvel_source_input_registry_load(o,&ops,&seq,1,&engine,h.root,h.menu,h.player));
 assert(o->record_count==32&&o->menu.action_count==17&&o->player.action_count==15);
 assert(!marvel_source_input_owns_menu(o,&o->menu)); /* settings owner not yet ready */
 assert(marvel_source_input_registry_fresh_settings(o,44,2));
 bool flick=true;assert(marvel_source_input_registry_sprint_analog_flick(o,&flick)&&!flick);
 assert(!marvel_source_input_registry_bind_shared_resets(o,NULL,fixture_binding));
 assert(!marvel_source_input_registry_bind_shared_resets(o,&h,fixture_binding));
 assert(!o->shared_reset_bound&&!o->controller&&!o->gameplay);
 assert(marvel_source_input_registry_bind_shared_resets(o,o,fixture_binding));
 assert(o->shared_reset_bound&&!marvel_source_input_registry_bind_shared_resets(o,o,fixture_binding));
 for(size_t i=0;i<32;i++)assert(o->record[i].identity&&!marvel_source_input_reset_read(&o->record[i].was_just_reset));
 assert(marvel_source_input_registry_global_reset(o));
 for(size_t i=0;i<32;i++)assert(marvel_source_input_reset_read(&o->record[i].was_just_reset));
 assert(marvel_source_input_registry_global_tick(o));
 for(size_t i=0;i<32;i++)assert(!marvel_source_input_reset_read(&o->record[i].was_just_reset));
 assert(marvel_source_input_registry_menu_set_reset(o));
 for(size_t i=0;i<32;i++)assert(marvel_source_input_reset_read(&o->record[i].was_just_reset)==(i<17));
 bool absent=true;
 assert(!marvel_source_input_shared_menu_reset_read(o,1,o->menu.actions,&absent)&&absent);
 assert(!marvel_source_input_shared_menu_reset_tick(o,1,o->menu.actions));
 assert(!marvel_source_input_shared_player_reset_read(o,1,o->player.actions,&absent)&&absent);
 assert(!marvel_source_input_shared_player_reset_tick(o,1,o->player.actions));
 for(size_t i=0;i<32;i++)assert(marvel_source_input_reset_read(&o->record[i].was_just_reset)==(i<17));
 assert(marvel_source_input_registry_global_tick(o));
 for(size_t i=0;i<32;i++)assert(!marvel_source_input_reset_read(&o->record[i].was_just_reset));
 assert(!o->controller&&!o->gameplay);
 MarvelSourceInputRegistry*bad=calloc(1,sizeof *bad);assert(bad);
 assert(!marvel_source_input_registry_load(bad,&ops,&seq,1,&engine,(MarvelCookedBytes){h.root.data,h.root.size-1},h.menu,h.player));
 assert(!bad->ready);
 memset(bad,0,sizeof *bad);assert(marvel_source_input_registry_load(bad,&ops,&seq,1,&engine,h.root,h.menu,h.player));
 h.missing=false;assert(!marvel_source_input_registry_fresh_settings(bad,44,2)&&!bad->settings_ready);
 puts("HOST typed exact canonical reset flags, Menu17 vs Player15, global32; no actual controller, frame, raw pad or consent.");
 free(o);free(bad);return 0;
}
/* Host only link shim for unreachable native pad paths. No sample can be
 * supplied; this test never calls the live input begin or action query. */
bool tmnxOriginalPadRead(unsigned seat,TmnxOriginalPadSample*out){(void)seat;(void)out;return false;}
