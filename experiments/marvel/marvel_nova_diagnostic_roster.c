#include "marvel_nova_diagnostic_roster.h"
#include <string.h>
static bool fail(MarvelNovaDiagnosticRoster*n){if(n)n->failed=true;return false;}
static bool live(const MarvelNovaDiagnosticRoster*n){return n&&n->prepared&&!n->failed&&n->ops&&n->scope&&n->ops->owns_test_scope(n->ops->ctx,n->scope,n)&&n->catalog&&n->catalog->sealed&&!n->catalog->failed&&n->catalog->count==15&&n->ops->owns_source_catalog(n->ops->ctx,n->catalog)&&n->ops->owns_source_settings(n->ops->ctx,n->generation,n->engine_source,n->game_source,n->stages);}
static bool controller(const MarvelNovaDiagnosticRoster*n){return live(n)&&n->input&&n->input->ready&&!n->input->failed&&!n->input->visual_readonly&&n->input->settings_ready&&n->input->generation==n->generation&&n->input->controller==n->controller&&n->input->gameplay==n->gameplay&&n->controller&&n->controller->live&&!n->controller->failed&&n->gameplay&&n->gameplay->live&&!n->gameplay->failed&&n->gameplay->controller==n->controller->id&&n->gameplay->menu==n->controller&&n->ops->owns_actual_controller(n->ops->ctx,n->input,n->controller,n->gameplay);}
static bool catalog(void*u,const MarvelSourceCharacterCatalog*c){MarvelNovaDiagnosticRoster*n=u;return live(n)&&c==n->catalog;}
static bool join(void*u,uint64_t v,unsigned i,uint64_t c,uint64_t s){MarvelNovaDiagnosticRoster*n=u;return controller(n)&&n->joining&&!n->constructing&&!i&&v==n->join_visit&&c==n->controller->id&&s==n->save.save.id&&n->save.source_load_complete&&n->save.save.ready&&!n->save.save.accepted_eula&&!n->save.save.used&&n->ops->owns_actual_join(n->ops->ctx,v,n);}
static bool added(void*u,const MarvelSourcePlayer*p){MarvelNovaDiagnosticRoster*n=u;return live(n)&&n->joining&&p==n->constructing&&p==n->players.rows&&n->players.count==1&&p->heroes[0].character_index==-1&&p->heroes[1].character_index==-1&&n->save.save.owner==p->id&&n->save.save.used&&n->ops->send_actual_player_added3(n->ops->ctx,p);}
static bool settings(void*u,unsigned*p,unsigned*h,int32_t*hp,int32_t*e){MarvelNovaDiagnosticRoster*n=u;if(!live(n)||!p||!h||!hp||!e)return false;*p=n->engine.max_players;*h=n->game.max_heroes_per_seat;*hp=n->game.starting_hp;*e=n->energy_per_bar;return true;}
static bool mode(void*u,unsigned*out){MarvelNovaDiagnosticRoster*n=u;return live(n)&&n->ops->read_actual_game_mode(n->ops->ctx,out);}
static bool rewards(void*u,uint64_t s,int32_t i,int32_t*h,int32_t*e){MarvelNovaDiagnosticRoster*n=u;return live(n)&&s==n->save.save.id&&marvel_source_save_rank_rewards(&n->save,s,i,h,e);}
static bool energy(void*u,const MarvelSourcePlayer*p){MarvelNovaDiagnosticRoster*n=u;return live(n)&&p==n->player&&n->ops->send_actual_energy_bar_filled(n->ops->ctx,p);}
static bool packet(void*u,const MarvelSourcePlayer*p){MarvelNovaDiagnosticRoster*n=u;return live(n)&&p==n->player&&n->ops->write_actual_packet10(n->ops->ctx,p);}
static bool earlier(void*u,uint64_t s,uint64_t p,MarvelStage01EarlierSpawnView*out){MarvelNovaDiagnosticRoster*n=u;return live(n)&&n->started&&n->player&&n->player->id==p&&n->ops->read_actual_earlier_spawn(n->ops->ctx,s,p,out);}
static bool default_template(void*u,MarvelCookedBytes*out){MarvelNovaDiagnosticRoster*n=u;if(!live(n)||!out)return false;*out=n->game.player_default_template;return out->size!=0;}
static bool resolve(void*u,uint64_t c,MarvelCookedBytes b,bool beyond,uint64_t*out){MarvelNovaDiagnosticRoster*n=u;return live(n)&&n->selected&&n->ops->resolve_actual_template(n->ops->ctx,c,b,beyond,out);}
typedef struct EnergyField{int32_t value;unsigned count;}EnergyField;
static bool energy_field(void*u,const MarvelCookedGlobalField*f){EnergyField*x=u;if(!f->list&&!strcmp(f->owner,"GameSettings")&&!strcmp(f->name,"EnergyPerBar")){if(x->count||f->kind!=MARVEL_GLOBAL_I32||f->width!=1)return false;x->value=f->u.ints[0];++x->count;}return true;}
bool marvel_nova_diagnostic_prepare(MarvelNovaDiagnosticRoster*n,const MarvelNovaDiagnosticOps*o,uint64_t scope,uint64_t generation,uint64_t storage,uint64_t*serial,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*st,MarvelCookedBytes e,MarvelCookedBytes g,MarvelSourceInputRegistry*input,const MarvelSourceSaveOps*save_ops){
 if(!n||n->prepared||n->failed||!o||!scope||!generation||!storage||!serial||*serial==UINT64_MAX||!c||!st||!st->live||!input||!save_ops||
 !o->owns_test_scope||!o->owns_source_catalog||!o->owns_source_settings||!o->owns_actual_controller||!o->owns_actual_join||!o->read_actual_ready_context||!o->send_actual_player_added3||!o->owns_authorized_test_choice||!o->owns_actual_start_game||!o->read_actual_game_mode||!o->send_actual_energy_bar_filled||!o->write_actual_packet10||!o->read_actual_earlier_spawn||!o->resolve_actual_template)return false;
 *n=(MarvelNovaDiagnosticRoster){.ops=o,.scope=scope,.generation=generation,.storage=storage,.serial=serial,.catalog=c,.stages=st,.engine_source=e,.game_source=g,.input=input,.controller=input->controller,.gameplay=input->gameplay,.save_ops=save_ops,.nova_index=-1,.partner_index=-1,.prepared=true};
 EnergyField ef={0};MarvelCookedGameSettingsOps go={.ctx=&ef,.field=energy_field};
 if(!controller(n)||!marvel_cooked_boot_engine_settings(e,&n->engine)||n->engine.max_players!=4||n->engine.save_slots!=1||
 marvel_cooked_game_settings_read(g,&go,&n->game,NULL)!=MARVEL_GAME_SETTINGS_OK||ef.count!=1||ef.value<=0||n->game.starting_hp<=0||n->game.max_heroes_per_seat!=2||!marvel_source_save_settings_read(g,&n->save_settings))return fail(n);
 n->energy_per_bar=ef.value;
 for(size_t j=0;j<c->count;j++){const MarvelStage01CharacterInfo*q=c->rows[j];
  if(marvel_cooked_string_equals(q->internal_name,"Nova")&&marvel_cooked_string_equals(q->actor_template,"Player\\Nova")){if(n->nova)return fail(n);n->nova=q;n->nova_index=(int32_t)j;}
  if(marvel_cooked_string_equals(q->internal_name,"Spiderman")&&marvel_cooked_string_equals(q->actor_template,"Player\\Spiderman")){if(n->partner)return fail(n);n->partner=q;n->partner_index=(int32_t)j;}}
 if(!n->nova||!n->partner||n->nova==n->partner)return fail(n);
 n->player_ops=(MarvelSourcePlayerOps){n,catalog,join,added,settings,mode,rewards,energy,packet,earlier,default_template,resolve};
 if(!marvel_source_players_init(&n->players,++*serial,serial,c,&n->player_ops)||
 !marvel_source_save_product_ctor_begin(&n->save,save_ops,serial,storage,generation,0,0,&n->save_settings)||
 !marvel_source_save_product_ctor_finish(&n->save,serial,c,n,catalog)||
 !marvel_source_save_product_request(&n->save,st)||!marvel_source_save_finish_missing(&n->save)||
 n->save.save.accepted_eula||n->save.save.loaded||!n->save.save.ready||n->save.save.used)return fail(n);
 return true;
}
static bool before_reset(void*u,MarvelSourcePlayer*p){MarvelNovaDiagnosticRoster*n=u;if(!live(n)||!n->joining||n->constructing||p!=n->players.rows||p->save!=n->save.save.id)return false;n->constructing=p;
 return n->ops->read_actual_ready_context(n->ops->ctx,n->scope,&p->source_ready_context)&&marvel_source_save_mark_used(&n->save,p->save,p->id);}
bool marvel_nova_diagnostic_join(MarvelNovaDiagnosticRoster*n,uint64_t v){
 if(!controller(n)||!v||n->join_visit||n->joining||n->player||!marvel_source_players_owns_constructor(&n->players,n->players.id,true))return false;
 n->join_visit=v;n->joining=true;
 if(!marvel_source_players_add_local_ordered(&n->players,v,0,n->controller->id,n->save.save.id,before_reset,n,&n->player)||n->player!=n->constructing)return fail(n);
 n->joining=false;n->constructing=NULL;return true;
}
bool marvel_nova_diagnostic_select(MarvelNovaDiagnosticRoster*n,uint64_t v,uint64_t partner_v){
 bool locked=true;
 if(!controller(n)||!n->player||n->selected||v<=n->join_visit||partner_v<=v||!n->ops->owns_authorized_test_choice(n->ops->ctx,v,0,n->nova)||
 !marvel_source_save_hero_locked(&n->save,n->save.save.id,n->nova,&locked)||locked||
 !marvel_source_hero_set_character(&n->players,n->player,0,n->nova_index)||marvel_source_player_character(&n->players,n->player,0)!=n->nova||n->player->heroes[1].character_index!=-1)return fail(n);
 n->choice_visit=v;
 /* Current hero index remains source Reset's zero. The user authorized
  * a separate test partner solely to meet actual source HeroLimit=2. */
 locked=true;
 if(!n->ops->owns_authorized_test_choice(n->ops->ctx,partner_v,1,n->partner)||
 !marvel_source_save_hero_locked(&n->save,n->save.save.id,n->partner,&locked)||locked||
 !marvel_source_hero_set_character(&n->players,n->player,1,n->partner_index)||marvel_source_player_character(&n->players,n->player,1)!=n->partner)return fail(n);
 n->partner_choice_visit=partner_v;n->selected=true;return marvel_nova_diagnostic_owns(n);
}
bool marvel_nova_diagnostic_start_game(MarvelNovaDiagnosticRoster*n,uint64_t v){
 if(!marvel_nova_diagnostic_owns(n)||n->started||v<=n->partner_choice_visit||!n->ops->owns_actual_start_game(n->ops->ctx,v,n->player)||!marvel_source_player_start_game(&n->players,n->player))return fail(n);
 n->started=true;n->start_visit=v;return marvel_nova_diagnostic_owns(n);
}
bool marvel_nova_diagnostic_owns(const MarvelNovaDiagnosticRoster*n){
 return controller(n)&&n->selected&&n->choice_visit>n->join_visit&&n->partner_choice_visit>n->choice_visit&&n->player==n->players.rows&&n->players.count==1&&!n->players.class_empty_only&&!n->players.failed&&n->player->live&&n->player->local&&n->player->controller==n->controller->id&&n->player->save==n->save.save.id&&n->player->started==n->started&&n->player->heroes[0].character_index==n->nova_index&&n->player->heroes[1].character_index==n->partner_index&&n->player->current_hero==0&&marvel_source_player_character(&n->players,n->player,0)==n->nova&&marvel_source_player_character(&n->players,n->player,1)==n->partner&&n->save.save.used&&n->save.save.owner==n->player->id&&!n->save.save.accepted_eula&&!n->save.save.request_save&&!n->save.save.request_merge&&!n->save.save.request_delete;
}
