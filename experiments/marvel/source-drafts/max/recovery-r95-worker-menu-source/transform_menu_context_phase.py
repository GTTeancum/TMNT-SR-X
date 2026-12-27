#!/usr/bin/env python3
import hashlib,sys
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert p.resolve()!=out.resolve();out.mkdir(parents=True,exist_ok=False)
h=(p/'marvel_product_menu_context.h').read_text()
c=(p/'marvel_product_menu_context.c').read_text()
def r(s,a,b):assert s.count(a)==1;return s.replace(a,b)
h=r(h,'typedef struct MarvelProductMenuContext {','''enum {MARVEL_MENU_RESET_GET_COUNT=1,MARVEL_MENU_RESET_GET_CONTROLLER=2,
 MARVEL_MENU_RESET_GET_ENUM=3,MARVEL_MENU_RESET_SET_ACTIVE=4};
typedef struct MarvelProductMenuContext {''')
h=r(h,'} MarvelProductMenuContext;','    unsigned reset_controller_phase,reset_controller_getters;\n    const MarvelSourcePlayer *reset_controller_player;\n} MarvelProductMenuContext;')
a=c.index('bool marvel_product_menu_context_reset_controller_actual(')
b=c.index('bool marvel_product_menu_context_set_focus',a)
c=c[:a]+'''bool marvel_product_menu_context_reset_controller_actual(MarvelProductMenuContext*m){
 if(!live(m)||m->reset_controller_live||m->reset_controller_phase||m->reset_controller_player)return false;
 m->reset_controller_live=true;m->reset_controller_getters=0;MarvelStage01ProductGlobalData*d=m->globals->data;
 m->reset_controller_phase=MARVEL_MENU_RESET_GET_COUNT;
 bool ok=marvel_product_global_services_player_singleton(m->globals)&&d->players_constructed&&marvel_source_players_owns_constructor(&d->players,d->player_manager,false);
 m->reset_controller_phase=0;if(ok)++m->reset_controller_getters;
 if(ok&&d->players.count){
    m->reset_controller_phase=MARVEL_MENU_RESET_GET_CONTROLLER;
    ok=marvel_product_global_services_player_singleton(m->globals)&&d->players.rows[0].live&&d->players.rows[0].controller;
    m->reset_controller_phase=0;if(ok)++m->reset_controller_getters;
    if(ok){m->controller=d->players.rows[0].controller;ok=marvel_product_menu_context_set_button_controller(m,m->controller);}
 }
 if(ok){
    m->reset_controller_phase=MARVEL_MENU_RESET_GET_ENUM;
    ok=marvel_product_global_services_player_singleton(m->globals);
    m->reset_controller_phase=0;if(ok)++m->reset_controller_getters;
 }
 for(size_t i=0;ok&&i<d->players.count;++i){
    m->reset_controller_phase=MARVEL_MENU_RESET_SET_ACTIVE;m->reset_controller_player=d->players.rows+i;
    ok=d->players.rows[i].live&&m->ops->source_set_player_active_menu(m->ops->ctx,d->players.rows+i);
    m->reset_controller_player=NULL;m->reset_controller_phase=0;
 }
 m->reset_controller_live=false;return ok;
}
'''+c[b:]
for n,s,hsh in [('marvel_product_menu_context.c',c,'a7e00d4b4c91e6edfe59431990d6751120b6b3eec403456befd833c640fc103a'),('marvel_product_menu_context.h',h,'356128c281557ede91d47b1aa281773345414e5efc8695b319578208731c7885')]:
 data=s.encode();assert hashlib.sha256(data).hexdigest()==hsh,(n,hashlib.sha256(data).hexdigest());(out/n).write_bytes(data)
