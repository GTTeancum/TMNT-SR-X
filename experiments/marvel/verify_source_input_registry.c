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
 bool flick=true;assert(marvel_source_input_registry_sprint_analog_flick(o,&flick)&&!flick);
 MarvelSourceControllerOwnerOps mops={.ctx=o,.owns_menu_catalog=marvel_source_input_owns_menu,
    .read_custom_input_count=marvel_source_input_menu_custom_count,.read_override_present=marvel_source_input_menu_override_present,
    .read_priority_absent=marvel_source_input_menu_priority_absent,.owns_context_visit=marvel_source_input_owns_visit,
    .virtual_buttons=marvel_stage01_xbox_fna_virtual_buttons,.axis_just=marvel_stage01_xbox_fna_axis_just,.held_value=marvel_stage01_xbox_menu_held_value};
 MarvelSourceControllerOwner m={0};assert(marvel_source_controller_create(&m,&seq,0,1,&o->menu,&mops));
 assert(marvel_source_input_registry_bind_controller(o,&m));
 MarvelSourceGameplayControllerOps gops={.ctx=o,.owns_original_action_sets=marvel_source_input_owns_sets,
    .owns_actual_controller_visit=marvel_source_input_owns_player_visit,.read_priority=marvel_source_input_player_priority,
    .read_custom_count=marvel_source_input_player_custom_count,.read_override_present=marvel_source_input_player_override_present,
    .source_game_pause_absent=marvel_source_input_game_pause_absent,.owns_player_controller_tick=marvel_source_input_owns_player_tick};
 MarvelSourceGameplayController g={0};assert(marvel_source_gameplay_controller_bind(&g,&m,&o->player,&gops,&seq));
 assert(marvel_source_input_registry_bind_gameplay(o,&g)&&g.controller==m.id);
 bool pr,alt;size_t custom;
 assert(marvel_source_input_player_priority(o,m.id,o->player.actions,false,&pr)&&!pr);
 assert(marvel_source_input_player_custom_count(o,m.id,o->player.actions,&custom)&&custom==0);
 assert(marvel_source_input_player_override_present(o,m.id,o->player.actions,&alt)&&!alt);
 assert(marvel_source_input_game_pause_absent(o,m.id)&&marvel_source_menu_action(&o->menu,"MenuPause"));
 assert(marvel_source_input_registry_global_reset(o)&&m.actions[0].just_reset&&g.action[0].was_just_reset);
 assert(marvel_source_input_registry_global_tick(o)&&!m.actions[0].just_reset&&!g.action[0].was_just_reset);
 assert(marvel_source_input_registry_invalidate_default(o,o->player.actions,true,true,2));
 assert(marvel_source_input_player_custom_count(o,m.id,o->player.actions,&custom)&&custom==2);
 assert(marvel_source_input_player_override_present(o,m.id,o->player.actions,&alt)&&alt);
 assert(!marvel_source_input_player_priority(o,m.id,o->player.actions,false,&pr));
 MarvelSourceInputRegistry*bad=calloc(1,sizeof *bad);assert(bad);
 assert(!marvel_source_input_registry_load(bad,&ops,&seq,1,&engine,(MarvelCookedBytes){h.root.data,h.root.size-1},h.menu,h.player));
 assert(!bad->ready);
 memset(bad,0,sizeof *bad);assert(marvel_source_input_registry_load(bad,&ops,&seq,1,&engine,h.root,h.menu,h.player));
 h.missing=false;assert(!marvel_source_input_registry_fresh_settings(bad,44,2)&&!bad->settings_ready);
 puts("HOST original typed Global ActionSets185 Menu4226 Player3320: complete 32 action/4 direction registry, actual same controller identity, missing GamePause vs MenuPause, ctor flags, fresh settings proof gate, reset/tick and invalidated default refusal; truncated/existing settings blocked. No native input or consent.");
 free(o);free(bad);return 0;
}
/* Host only link shim for unreachable native pad paths. No sample can be
 * supplied; this test never calls the live input begin or action query. */
bool tmnxOriginalPadRead(unsigned seat,TmnxOriginalPadSample*out){(void)seat;(void)out;return false;}
