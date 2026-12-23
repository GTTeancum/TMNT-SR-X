/* HOST ONLY source-precondition diagnostic. Real StageData/Menu asset
 * bytes, isolated source context/save/audio/popup/controller test owners.
 * Does not accept legal EULA, launch guest or claim actual active frontend. */
#include "marvel_stage01_source_frontend_flow.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {
    MarvelFrontendFlow flow;MarvelNYNativeContextOwner context;
    MarvelNativeMenuTree tree;MarvelStageDataCatalogOwner stages;
    MarvelSourcePlayerManager players;
    MarvelSourceMenuCatalog *menu;
    MarvelNYNativeCurrentContext active;
    uint64_t serial;
    unsigned stage_calls,music,packets,sounds,moves,view_ticks;
    const MarvelStageDataObject *actual_stage;
} Fixture;
static MarvelCookedBytes bytes(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static bool active(void *ctx,MarvelNYNativeCurrentContext*out){*out=((Fixture*)ctx)->active;return true;}
/* Host context request observation is not real Xbox fade or stage entry. */
bool marvel_ny_native_context_request_frontend(MarvelNYNativeContextOwner *o,const MarvelNYNativeFrontendSwitch *r,MarvelStage01Id *t)
{
    Fixture*f=o->ops->ctx;assert(marvel_frontend_flow_owns_switch(&f->flow,&f->active,r,0));
    assert(r->target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&r->source_context==f->active.actual_context&&r->duration==1&&!r->fade_out_music);
    *t=++f->serial;return true;
}
static bool loaded(void*ctx,uint64_t id,const MarvelFrontendMenu*m){(void)ctx;return id&&m->source.data;}
static bool ctl(void*ctx,const MarvelNativeMenuControl*c){(void)ctx;return c->id&&c->live;}
static bool create_item(void*ctx,const MarvelStageDataObject*s,MarvelNativeMenuControl*n,uint64_t*id)
{Fixture*f=ctx;assert(n->source&&s->handle);*id=++f->serial;return true;}
static bool lock(void*ctx,uint64_t save,const MarvelStageDataObject*s,bool*out)
{(void)ctx;assert(save==9);/* Explicit fresh-save host fixture, not actual save implementation */*out=!marvel_cooked_string_equals(s->occurrence.row.name,"Stage01")&&!marvel_cooked_string_equals(s->occurrence.row.name,"Prologue");return true;}
static bool read_save(void*ctx,uint64_t save,bool*progress,MarvelCookedBytes*last)
{(void)ctx;assert(save==9);*progress=false;*last=(MarvelCookedBytes){0};return true;}
static bool selected(void*ctx,const MarvelFrontendMissionItem*i,bool on)
{(void)ctx;(void)on;assert(i->item);return true;}
static bool stage_info(void*ctx,uint64_t c,const MarvelFrontendMissionItem*i)
{Fixture*f=ctx;assert(c==f->active.actual_context&&i->item);return true;}
static bool music(void*ctx,const char*s){Fixture*f=ctx;++f->music;return !strcmp(s,"HeroAndMapSelectionMusic");}
static bool sound(void*ctx,const char*s){Fixture*f=ctx;++f->sounds;return !strcmp(s,"MenuConfirmSound")||!strcmp(s,"MenuMoveCursorSound");}
static bool set_stage(void*ctx,const MarvelStageDataObject*s){Fixture*f=ctx;f->actual_stage=s;++f->stage_calls;return true;}
static bool packet(void*ctx,uint64_t c,unsigned msg,MarvelCookedBytes stage)
{Fixture*f=ctx;assert(c==f->active.actual_context&&(msg==0||msg==1)&&(marvel_cooked_string_equals(stage,"Stage01")||marvel_cooked_string_equals(stage,"Prologue")));++f->packets;return true;}
static bool enabled(void*ctx,uint64_t c,bool*out){Fixture*f=ctx;assert(c==f->active.actual_context);*out=true;return true;}
static bool move(void*ctx,uint64_t c,uint64_t visit,float*x,float*y)
{Fixture*f=ctx;assert(c==8&&visit==f->flow.visit);*x=*y=0;
    if(f->active.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&(visit==1||visit==2)){
        const MarvelFrontendMissionItem *from=f->flow.items+f->flow.selected,*to=NULL;
        for(size_t i=0;i<f->flow.item_count;++i)if(marvel_cooked_string_equals(f->flow.items[i].stage->occurrence.row.name,visit==1?"Prologue":"Stage01"))to=f->flow.items+i;
        assert(to);*x=to->x-from->x;*y=from->y-to->y;
    }return true;}
static bool begin_move(void*ctx,const MarvelFrontendMissionItem*i,float dt){Fixture*f=ctx;assert(i->item&&dt==.2f);++f->moves;return true;}
static bool view_tick(void*ctx,const MarvelFrontendMissionItem*i,float dt){Fixture*f=ctx;assert(i->item&&dt>=0&&dt<=.2f);++f->view_ticks;return true;}
static bool bg(void*ctx,uint64_t c,bool anim){Fixture*f=ctx;return c==f->active.actual_context&&anim;}
static bool owns(void*ctx,uint64_t c,const MarvelSourceMenuCatalog*m,const MarvelSourceMenuAction*a)
{Fixture*f=ctx;return c==8&&m==f->menu&&a>=m->actions&&a<m->actions+m->action_count;}
static bool gate(void*ctx,uint64_t c,const MarvelSourceMenuAction*a,bool*r,bool*p,const MarvelCookedPlayerInputData**rows,size_t*n)
{Fixture*f=ctx;assert(c==8);*r=*p=false;*rows=f->menu->inputs+a->base.first_input;*n=a->base.input_count;return true;}
static bool sample(void*ctx,uint64_t c,MarvelSourceMenuButtonSample*s)
{Fixture*f=ctx;assert(c==8);*s=(MarvelSourceMenuButtonSample){.visit=f->flow.visit,.controller=c,.attachment_generation=1,.scan_epoch=f->flow.visit,.connected=true,.previous_connected=true,.current=(f->active.kind==MARVEL_NY_NATIVE_MISSION_SELECT?f->flow.visit==3:f->flow.visit==2)?1:0};return true;}
static bool mask(void*ctx,uint64_t c,int32_t id,uint32_t*out){(void)ctx;assert(c==8&&id>=0&&id<31);*out=1u<<id;return true;}
static bool title_press(void*ctx,uint64_t c,uint64_t v,MarvelFrontendTitlePress*out)
{(void)ctx;(void)c;(void)v;(void)out;return false;}
static bool title_join(void*ctx,const MarvelFrontendTitlePress*r,unsigned *i,uint64_t*c,uint64_t*s)
{(void)ctx;(void)r;(void)i;(void)c;(void)s;return false;}
static bool controller_ready(void*ctx,uint64_t c,uint64_t s,bool*loaded,bool*eula)
{(void)ctx;assert(c==8&&s==9);*loaded=true;*eula=false;return true;}
static bool eula_prompt(void*ctx,uint64_t c,uint64_t controller,const char*title,const char*message,const char*a,const char*r,uint64_t*out)
{Fixture*f=ctx;assert(c==f->active.actual_context&&controller==8&&!strcmp(title,"eulaTitle")&&!strcmp(message,"eulaMessage")&&!strcmp(a,"mnuAccept")&&!strcmp(r,"mnuRefuse"));*out=++f->serial;return true;}
static bool popup_move(void*ctx,uint64_t p,float x,float y){(void)ctx;(void)p;(void)x;(void)y;return true;}
static bool popup_cursor(void*ctx,uint64_t p,unsigned*out){(void)ctx;assert(p);*out=0;return true;}
static bool no_consent(void*ctx,uint64_t popup,uint64_t visit,bool*out){(void)ctx;assert(popup&&visit==2);*out=false;return true;}
static bool never_write(void*ctx,uint64_t save){(void)ctx;(void)save;assert(!"diagnostic must never accept EULA");return false;}
int main(int argc,char**argv)
{
    assert(argc==4);Fixture*f=calloc(1,sizeof *f);assert(f);f->serial=100;
    MarvelStageDataObject *objects=calloc(64,sizeof *objects);assert(objects);
    assert(marvel_stage_data_catalog_capture(&f->stages,file(argv[1]),objects,64,&f->serial));
    MarvelFrontendMenu *m=calloc(1,sizeof *m);assert(m);
    m->nodes=calloc(128,sizeof *m->nodes);m->fields=calloc(4096,sizeof *m->fields);m->capacity=128;m->field_capacity=4096;
    assert(marvel_cooked_frontend_menu_read(bytes("Menu\\Project\\MissionSelect"),file(argv[2]),m));
    f->menu=calloc(1,sizeof *f->menu);assert(f->menu&&marvel_source_menu_catalog_read(file(argv[3]),f->menu,NULL));
    MarvelNativeMenuArtOps art={.ctx=f,.owns_loaded_menu=loaded,.init_control_base=ctl,.init_control_derived=ctl,.owns_control=ctl};
    assert(marvel_native_menu_tree_init(&f->tree,m,11,&f->serial,&art));
    MarvelFrontendFlowOps ops={.ctx=f,.read_host_save=read_save,.read_original_stage_lock=lock,.construct_mission_item=create_item,
        .set_mission_item_selected=selected,.update_mission_stage_info=stage_info,.ensure_menu_music=music,.play_menu_sound=sound,
        .set_current_stage=set_stage,.mission_packet14=packet,.read_context_input_enabled=enabled,.read_menu_direction=move,.begin_mission_move=begin_move,.tick_mission_view=view_tick,.mission_set_bg=bg};
    MarvelNYNativeContextOps context={.ctx=f,.read_active=active};
    MarvelSourceMenuInputOps input={.ctx=f,.owns_actual_action=owns,.read_action_gate=gate,.read_actual_xbox_sample=sample,.xbox_button_mask=mask};
    f->context.ops=&context;f->active=(MarvelNYNativeCurrentContext){MARVEL_NY_NATIVE_MISSION_SELECT,20};
    f->players.count=1; /* scoped precondition: actual product owner not asserted */
    f->flow=(MarvelFrontendFlow){.ops=&ops,.players=&f->players,.contexts=&f->context,.stages=&f->stages,.menu=f->menu,.input=&input,
        .save=9,.controller=8,.request_live=true,.requested={.target=MARVEL_NY_NATIVE_MISSION_SELECT}};
    assert(marvel_frontend_flow_mission_enter(&f->flow,20,&f->tree,bytes("Stage01")));
    assert(f->flow.item_count>=15&&marvel_cooked_string_equals(f->flow.items[f->flow.selected].stage->occurrence.row.name,"Stage01"));
    assert(f->flow.items[f->flow.selected].x==269&&f->flow.items[f->flow.selected].y==109);
    assert(marvel_frontend_flow_mission_tick(&f->flow,1,1.0f/60)&&!f->flow.request_live&&!f->stage_calls);
    assert(marvel_cooked_string_equals(f->flow.items[f->flow.selected].stage->occurrence.row.name,"Prologue"));
    assert(marvel_frontend_flow_mission_tick(&f->flow,2,1.0f/60)&&!f->flow.request_live&&f->moves==2);
    assert(marvel_cooked_string_equals(f->flow.items[f->flow.selected].stage->occurrence.row.name,"Stage01"));
    assert(marvel_frontend_flow_mission_tick(&f->flow,3,1.0f/60)&&f->flow.request_live&&f->stage_calls==1&&f->packets==3&&f->sounds==3&&f->view_ticks==3);
    assert(f->actual_stage==f->flow.chosen_stage&&f->flow.requested_ticket);
    printf("HOST scoped MissionSelect: actual catalog %zu, authored map items %zu, actual Stage01 source position 269,109; actual directional Prologue and Stage01 round trip, one real code edge selects retained StageData and requests CharacterSelect; no actual guest or EULA acceptance\n",
        f->stages.count,f->flow.item_count);
    /* Independent source precondition at actual state2: even a diagnostic
     * accept edge on the genuine EULA Accept cursor cannot write consent. */
    ops.read_title_press=title_press;ops.prepare_title_join=title_join;ops.controller_ready=controller_ready;
    ops.show_eula_prompt=eula_prompt;ops.popup_move=popup_move;ops.read_popup_cursor=popup_cursor;
    ops.user_eula_consent=no_consent;ops.write_eula_accepted=never_write;
    f->active=(MarvelNYNativeCurrentContext){MARVEL_NY_NATIVE_MAIN_MENU,21};
    f->flow.current=f->active;f->flow.visit=0;f->flow.request_live=false;f->flow.main_state=MARVEL_MAIN_WAIT_SAVE;
    assert(marvel_frontend_flow_title_tick(&f->flow,1,1.0f/60)&&f->flow.eula_prompt);
    assert(marvel_frontend_flow_title_tick(&f->flow,2,1.0f/60)&&f->flow.eula_prompt&&f->flow.main_state==MARVEL_MAIN_WAIT_SAVE);
    printf("HOST scoped EULA state2 genuine source prompt IDs and diagnostic accept edge explicitly blocked by absent user consent; no saved EULA write or context bypass\n");
    return 0;
}
