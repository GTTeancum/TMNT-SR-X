/* HOST ONLY: actual decoded original assets, isolated mock UI/controller
 * event sequence. Does not mount a real frontend or claim Xbox input. */
#include "marvel_stage01_source_selection_panel.h"
#include "cooked_game_settings.h"
#include "marvel_stage01_native_menu_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char *p){FILE *f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t *b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
typedef struct Fixture {
    MarvelSourcePlayerManager manager;MarvelSourceCharacterCatalog catalog;
    MarvelSourcePanelRead panel;MarvelSourceMenuButtonSample sample;
    unsigned packet10,packet14,begin14,added,energy;
    unsigned effects[32];size_t n;
    int32_t hp,energy_per_bar,limit;
    uint64_t serial;
    MarvelNativeMenuTree tree; MarvelNativeHeroGrid grid;
} Fixture;
static bool inventory(void *ctx,uint64_t m,uint64_t content,const MarvelStage01CharacterInfo *const *rows,size_t n)
{(void)ctx;return m==10&&content==11&&rows&&n==15;}
static bool owns_catalog(void *ctx,const MarvelSourceCharacterCatalog *c){return &((Fixture*)ctx)->catalog==c;}
static bool owns_join(void *ctx,uint64_t v,unsigned i,uint64_t c,uint64_t save){(void)ctx;return v==1&&i==0&&c==22&&save==23;}
static bool added(void *ctx,const MarvelSourcePlayer *p){Fixture *f=ctx;++f->added;return p==f->manager.rows&&p->heroes[0].character_index==-1;}
static bool settings(void *ctx,unsigned *max,unsigned *limit,int32_t *hp,int32_t *energy)
{Fixture *f=ctx;*max=4;*limit=f->limit;*hp=f->hp;*energy=f->energy_per_bar;return true;}
static bool mode(void *ctx,unsigned *mode){(void)ctx;*mode=0;return true;}
static bool rank(void *ctx,uint64_t save,int32_t index,int32_t *hp,int32_t *energy){(void)ctx;assert(save==23&&index>=0);*hp=*energy=0;return true;}
static bool energy(void *ctx,const MarvelSourcePlayer *p){Fixture*f=ctx;++f->energy;return p==f->manager.rows;}
static bool packet10(void *ctx,const MarvelSourcePlayer *p){Fixture*f=ctx;++f->packet10;return p==f->manager.rows;}
static bool field(void *ctx,const MarvelCookedGlobalField *r)
{Fixture*f=ctx;if(!r->list&&!strcmp(r->name,"EnergyPerBar")){assert(r->kind==MARVEL_GLOBAL_I32);f->energy_per_bar=r->u.ints[0];}return true;}
static bool panel_read(void *ctx,uint64_t id,MarvelSourcePanelRead *r)
{Fixture*f=ctx;*r=f->panel;return id==r->panel;}
static bool available(void *ctx,uint64_t id,int32_t i,bool *out)
{Fixture*f=ctx;return marvel_native_hero_grid_available(&f->grid,id,i,out);}
static bool effect(void *ctx,const MarvelSourcePanelRead *r,MarvelSourcePanelEffect e,int32_t arg,unsigned slot)
{Fixture*f=ctx;(void)arg;(void)slot;assert(r->panel==f->panel.panel&&f->n<32);f->effects[f->n++]=e;if(e==MARVEL_PANEL_UPDATE_ENABLED)return marvel_native_hero_grid_update_enabled(&f->grid,f->manager.rows);return true;}
static bool read_move(void *ctx,uint64_t ctl,uint64_t visit,float*x,float*y)
{Fixture*f=ctx;assert(ctl==22&&visit==f->sample.visit);*x=*y=0;return true;}
static bool move_cursor(void *ctx,uint64_t id,float x,float y,bool pressed,bool *changed)
{Fixture*f=ctx;if(!marvel_native_hero_grid_move(&f->grid,id,x,y,pressed,changed))return false;f->panel.cursor=f->grid.panels[0].selection;return true;}
static bool set_cursor(void *ctx,uint64_t id,int32_t index)
{Fixture*f=ctx;if(!marvel_native_hero_grid_set(&f->grid,id,index))return false;f->panel.cursor=index;return true;}
static bool state(void *ctx,uint64_t id,unsigned state){Fixture*f=ctx;assert(id==f->panel.panel);f->panel.state=state;return true;}
static bool begin(void *ctx,uint64_t c,uint8_t panel,uint8_t cursor,uint8_t slot)
{Fixture*f=ctx;assert(c==f->panel.container&&panel==0&&cursor==f->panel.cursor&&slot==f->begin14);++f->begin14;return true;}
static bool finish(void *ctx,uint64_t c,uint8_t cursor)
{Fixture*f=ctx;assert(c==f->panel.container&&cursor==f->panel.cursor);++f->packet14;return true;}
static bool owns_action(void *ctx,uint64_t c,const MarvelSourceMenuCatalog *m,const MarvelSourceMenuAction *a)
{(void)ctx;return c==22&&a>=m->actions&&a<m->actions+m->action_count;}
static const MarvelSourceMenuCatalog *catalog;
static bool read_gate(void *ctx,uint64_t c,const MarvelSourceMenuAction *a,bool *reset,bool *prior,const MarvelCookedPlayerInputData **rows,size_t*n)
{(void)ctx;assert(c==22);*reset=*prior=false;*rows=catalog->inputs+a->base.first_input;*n=a->base.input_count;return true;}
static bool sample(void *ctx,uint64_t c,MarvelSourceMenuButtonSample *s){Fixture*f=ctx;*s=f->sample;return c==s->controller;}
static bool mask(void *ctx,uint64_t c,int32_t b,uint32_t *out){(void)ctx;if(c!=22||b<0||b>=31)return false;*out=1u<<b;return true;}
static void tick(Fixture*f,MarvelSourceSelectionPanel*p,uint64_t visit,uint32_t old,uint32_t now)
{f->panel.tick_visit=visit;f->sample.visit=visit;f->sample.previous=old;f->sample.current=now;assert(marvel_source_panel_tick(p,visit));}
static bool own_menu(void *ctx,uint64_t content,const MarvelFrontendMenu*m){(void)ctx;return content==11&&m->source.data;}
static bool control(void *ctx,const MarvelNativeMenuControl*c){(void)ctx;return c->id&&c->source&&c->live;}
static bool place_control(void *ctx,const MarvelNativeMenuControl*c,float x,float y){(void)ctx;return c->x==x&&c->y==y;}
static bool pressed(void *ctx,uint64_t id,float x,float y){(void)ctx;(void)x;(void)y;return id!=0;}
static bool locked(void *ctx,uint64_t save,const MarvelStage01CharacterInfo*c,bool*out){(void)ctx;assert(save==23&&c);*out=false;return true;}
static bool recommended(void *ctx,const MarvelStage01CharacterInfo*c,bool*out){(void)ctx;assert(c);*out=false;return true;}
static bool grid_item(void *ctx,const MarvelNativeHeroGridItem*i){(void)ctx;return i->item&&i->bg&&i->hero&&i->character;}
static bool create_item(void *ctx,uint64_t zone,const MarvelNativeHeroGridItem*i,const char*a,const char*s,const char*l)
{return zone&&grid_item(ctx,i)&&!strcmp(a,"Animations\\Menu\\CharacterSelect\\HeroGrid\\HeroGrid")&&!strcmp(s,"DropShadow")&&!l;}
int main(int argc,char **argv)
{
    assert(argc==19);Fixture f={.serial=100};
    MarvelSourceMenuCatalog *m=calloc(1,sizeof *m);assert(m);MarvelCookedBytes mb=file(argv[1]);
    size_t bad;assert(!marvel_source_menu_catalog_read((MarvelCookedBytes){mb.data,mb.size-1},m,&bad));
    assert(marvel_source_menu_catalog_read(mb,m,&bad));
    assert(m->action_count==17&&m->direction_count==2);
    const MarvelSourceMenuAction *accept=marvel_source_menu_action(m,"MenuAccept");
    const MarvelSourceMenuAction *start=marvel_source_menu_action(m,"MenuStart");
    assert(accept&&!accept->held&&start&&marvel_cooked_string_equals(start->base.alternate_action_name,"MenuPause"));
    for(unsigned i=0;i<4;++i){const MarvelSourceMenuAction *d=marvel_source_menu_action(m,(const char*[]){"MenuMoveUp","MenuMoveDown","MenuMoveLeft","MenuMoveRight"}[i]);assert(d&&d->held&&d->initial_delay==.25f&&d->repeat_delay==.08f);}
    catalog=m;MarvelCookedStage01Globals g={0};MarvelCookedGameSettingsOps gs={.ctx=&f,.field=field};
    assert(marvel_cooked_game_settings_read(file(argv[2]),&gs,&g,NULL)==MARVEL_GAME_SETTINGS_OK);
    f.hp=g.starting_hp;f.limit=g.max_heroes_per_seat;assert(f.hp>0&&f.energy_per_bar>0&&f.limit==2);
    MarvelStage01CharacterInfo *data=calloc(15,sizeof *data);const MarvelStage01CharacterInfo *rows[15];
    assert(data);
    for(size_t i=0;i<15;++i){MarvelCookedRoleField *fields=calloc(512,sizeof *fields);assert(fields);assert(marvel_stage01_character_info_decode(file(argv[4+i]),1000+i,11,fields,512,data+i));rows[i]=data+i;}
    assert(marvel_source_character_catalog_load(&f.catalog,10,11,rows,15,inventory,&f));
    printf("typed actual Menu actions=%zu inputs=%zu directions=%zu; StartingHP=%d EnergyPerBar=%d Heroes=%d\n",m->action_count,m->input_count,m->direction_count,f.hp,f.energy_per_bar,f.limit);
    for(size_t i=0;i<f.catalog.count;++i){const MarvelStage01CharacterInfo*c=f.catalog.rows[i];const MarvelCookedRoleField *r=marvel_stage01_character_info_field(c,"ListPriority");printf("catalog[%zu]=%.*s ListPriority=%d\n",i,(int)c->internal_name.size,c->internal_name.data,r->value.intv[0]);}
    MarvelSourcePlayerOps ops={.ctx=&f,.owns_catalog=owns_catalog,.owns_join=owns_join,.player_added_message=added,
       .read_settings=settings,.read_game_mode=mode,.read_rank_rewards=rank,.energy_bar_filled=energy,.write_player_packet10=packet10};
    assert(marvel_source_players_init(&f.manager,12,&f.serial,&f.catalog,&ops));
    MarvelSourcePlayer *p=NULL;assert(marvel_source_players_add_local(&f.manager,1,0,22,23,&p)&&f.added==1);
    /* Diagnostic chooses arbitrary real catalog cursors, not recommended heroes;
     * this mock UI validates reached source edge and sync callback order only. */
    MarvelFrontendMenu ui_menu={.nodes=calloc(128,sizeof *ui_menu.nodes),.fields=calloc(1024,sizeof *ui_menu.fields),.capacity=128,.field_capacity=1024};
    const char *key="Menu\\Project\\CharacterSelect";
    assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)key,strlen(key)},file(argv[3]),&ui_menu));
    MarvelNativeMenuArtOps art={.ctx=&f,.owns_loaded_menu=own_menu,.init_control_base=control,.init_control_derived=control,.owns_control=control,.set_control_position=place_control,.base_pressed=pressed,.read_locked=locked,.read_recommended=recommended,.create_grid_item=create_item,.owns_grid_item=grid_item};
    assert(marvel_native_menu_tree_init(&f.tree,&ui_menu,11,&f.serial,&art));
    assert(marvel_native_hero_grid_init(&f.grid,&f.tree,&f.catalog,23,&f.serial,&art));
    uint64_t ctl=f.grid.panels[0].selection_control;
    assert(marvel_native_hero_grid_set(&f.grid,ctl,2));
    printf("actual source hero grid first=(%.0f,%.0f) last=(%.0f,%.0f), count=%zu\n",f.grid.items[0].x,f.grid.items[0].y,f.grid.items[14].x,f.grid.items[14].y,f.grid.count);
    f.panel=(MarvelSourcePanelRead){.panel=31,.container=32,.participant=p->id,.selection_control=ctl,.panel_index=0,.state=1,.cursor=2,.visible=true,.confirm_callback=true};
    f.sample=(MarvelSourceMenuButtonSample){.controller=22,.attachment_generation=1,.scan_epoch=1,.connected=true,.previous_connected=true};
    MarvelSourceMenuInputOps in={.ctx=&f,.owns_actual_action=owns_action,.read_action_gate=read_gate,.read_actual_xbox_sample=sample,.xbox_button_mask=mask};
    MarvelSourcePanelOps ui={.ctx=&f,.read_actual_panel=panel_read,.read_available=available,.effect=effect,.read_menu_move=read_move,.move=move_cursor,.set_cursor=set_cursor,.change_state=state,.begin_packet14=begin,.finish_packet14=finish};
    MarvelSourceSelectionPanel panel={0}; assert(marvel_source_panel_bind(&panel,&f.manager,m,&in,&ui,31,32,0,p->id));
    tick(&f,&panel,1,0,0);assert(p->heroes[0].character_index==-1);
    tick(&f,&panel,2,0,1);assert(p->heroes[0].character_index==2&&p->heroes[1].character_index==-1&&f.panel.cursor==3&&!p->started);
    tick(&f,&panel,3,1,1);assert(!p->started&&f.packet14==1);
    tick(&f,&panel,4,1,0);tick(&f,&panel,5,0,1);
    assert(marvel_source_panel_ready(&panel)&&p->heroes[1].character_index==3&&p->started&&f.packet10==1&&f.packet14==2&&f.energy==2);
    assert(p->heroes[0].hp==f.hp&&p->heroes[1].hp==f.hp&&p->heroes[0].energy==f.energy_per_bar&&p->heroes[1].energy==f.energy_per_bar);
    assert(f.effects[0]==MARVEL_PANEL_RUMBLE_SELECTION&&f.effects[1]==MARVEL_PANEL_UPDATE_HERO_ICONS&&f.effects[2]==MARVEL_PANEL_PLAY_SELECT_ANIM);
    printf("isolated normal input source sequence: 2 separate accept edges, maintained arbitrary source indices 2/3, source virtual StartLevel + packet10, 2 energy messages, packet14 x2; no Xbox frontend/runtime claim\n");
    return 0;
}
