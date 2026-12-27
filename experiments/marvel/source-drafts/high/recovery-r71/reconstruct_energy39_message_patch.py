"""Restore the narrow R68 Message39 source successor only against the
coherent prior R53/R58 native source MessageSystem, not the canonical old
base. Writes a separate output directory, never alters predecessor."""
from pathlib import Path
import argparse
p=argparse.ArgumentParser()
p.add_argument("predecessor",type=Path)
p.add_argument("output",type=Path)
a=p.parse_args()
assert a.predecessor.resolve()!=a.output.resolve()
def replace(s,old,new):
    assert s.count(old)==1, f"not exact source predecessor: {old!r}"
    return s.replace(old,new)
hf="marvel_original_product_message_system.h";cf="marvel_original_product_message_system.c"
h=(a.predecessor/hf).read_text();c=(a.predecessor/cf).read_text()
assert "marvel_original_product_messages_owns_title_player_notice" in c
assert "title_notice_inflight" in h and "owns_actual_title_player_removed5" in h
assert "MARVEL_SOURCE_MSG_HERO_ENERGY39" not in h and "marvel_original_product_messages_hero_energy39" not in c
h=replace(h,"MARVEL_SOURCE_MSG_TITLE_PLAYER_ADDED}","MARVEL_SOURCE_MSG_TITLE_PLAYER_ADDED,MARVEL_SOURCE_MSG_HERO_ENERGY39}")
h=replace(h,"bool (*owns_actual_title_player_added3)(void*,const MarvelSourcePlayer*);",'''bool (*owns_actual_title_player_added3)(void*,const MarvelSourcePlayer*);
 /* Actual #110 energy setter crossing a source integer bar within
    real HeroInfo.StartLevel. Existing focused HUD listeners and global
    Context/GameInfo tails must still be visited by the actual dispatcher. */
 bool (*owns_actual_hero_energy39)(void*,const MarvelSourcePlayer*);''')
h=replace(h,"const MarvelOriginalGlobalMessage *title_notice_inflight;",'''const MarvelOriginalGlobalMessage *title_notice_inflight;
 const MarvelOriginalGlobalMessage *energy39_inflight;
 uint64_t energy39_visits;''')
h=replace(h,"#endif\n",'''bool marvel_original_product_messages_hero_energy39(void*,const MarvelSourcePlayer*);
bool marvel_original_product_messages_owns_hero_energy39(const MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalMessage*);
#endif
''')
c=replace(c,"q->id!=25&&q->id!=29))return false;","q->id!=25&&q->id!=29&&q->id!=39))return false;")
assert "static bool send_locked(MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q)" in c
c+='''

/* Game.exe #110: source null sender, message ID39, distinct actual
   PlayerMessageExtraInfo ctor #211 with PlayerInfo owner, both flags false.
   No direct HUD callback shortcut: actual linked reverse visitation and
   Context/GameInfo/Achievement original tails use send_locked. */
bool marvel_original_product_messages_owns_hero_energy39(const MarvelOriginalProductMessageSystem*m,const MarvelOriginalGlobalMessage*q)
{
 const MarvelSourcePlayer*p=q?q->player_info:NULL;
 return live(m)&&q&&m->energy39_inflight==q&&q->id==39&&q->origin==MARVEL_SOURCE_MSG_HERO_ENERGY39&&
    p&&q->actual_origin==p&&q->origin_identity==p->id&&!q->audio&&p->live&&p->local&&
    m->players&&m->players==&m->globals->data->players&&m->players_identity==m->players->id&&
    marvel_source_player((MarvelSourcePlayerManager*)m->players,p->id)==p&&
    m->ops->owns_actual_hero_energy39&&m->ops->owns_actual_hero_energy39(m->ops->ctx,p);
}
bool marvel_original_product_messages_hero_energy39(void*u,const MarvelSourcePlayer*p)
{
 MarvelOriginalProductMessageSystem*m=u;
 if(!live(m)||!p||!m->ops->owns_actual_hero_energy39||
    !m->ops->owns_actual_hero_energy39(m->ops->ctx,p)||SDL_LockMutex(m->native_transport_lock))return false;
 const MarvelOriginalGlobalMessage q={.id=39,.origin=MARVEL_SOURCE_MSG_HERO_ENERGY39,.actual_origin=p,.origin_identity=p->id,.player_info=p};
 bool ok=!m->energy39_inflight&&m->energy39_visits!=UINT64_MAX;
 if(ok){m->energy39_inflight=&q;ok=marvel_original_product_messages_owns_hero_energy39(m,&q)&&send_locked(m,&q);
    m->energy39_inflight=NULL;if(ok)++m->energy39_visits;}
 return !SDL_UnlockMutex(m->native_transport_lock)&&ok;
}
'''
assert not a.output.exists(), "Refuse replacing existing output"
a.output.mkdir(parents=True)
(a.output/hf).write_text(h);(a.output/cf).write_text(c)
