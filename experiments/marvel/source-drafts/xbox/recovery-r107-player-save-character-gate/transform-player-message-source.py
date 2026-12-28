#!/usr/bin/env python3
from pathlib import Path
import sys
p=Path(sys.argv[1])/'egr-stage/experiments/marvel/marvel_original_product_message_system.c'
s=p.read_text()
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
s=one(s,'#include "marvel_product_initial_save_owner.h"','#include "marvel_product_initial_save_owner.h"\n#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION\n#include "marvel_product_process_ctor.h"\n#endif')
s=one(s,'!d->players_constructed||!marvel_source_players_owns_constructor(p,id,true)||!m->saving_hud||m->players||m->link_count!=1)return false;','''!d->players_constructed||!marvel_source_players_owns_constructor(p,id,true)||m->players)return false;
 bool prior=m->saving_hud&&m->link_count==1;
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 /* Actual typed Saving GameMenu has no alternate legacy SavingHUD
    identity/Link0. Exact already completed original Saving source and
    actual source Init caller admit original PlayerManager Links2/1
    against this same message singleton's real empty link list. */
 const MarvelProductProcessCtor*c=m->globals->binary_process;
 if(!prior&&c&&r->ops->read_init_editor&&c->globals==m->globals&&!m->saving_hud&&!m->link_count&&
    m->constructed&&m->identity&&m->saves9==2&&c->early_menu_phase==4&&c->saving_cache.phase==10&&
    marvel_product_process_early_menu_owns_completed(c,0,c->early_menu_item,c->early_menu_source,c->early_menu_content)&&
    marvel_product_process_saving_owns_anim(c,c->saving_cache.animation,c->saving_cache.anim_identity)&&
    marvel_product_process_saving_owns_texture(c,c->saving_cache.texture,c->saving_cache.texture_identity))prior=true;
#endif
 if(!prior)return false;''')
p.write_text(s)
