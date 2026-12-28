#include "marvel_original_derived_player_add_states.h"
static bool own(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && o->owns_body && o->owns_body(o->ctx,c,method);}
#define ADD(row,virt) marvel_original_player_register_source_state(o,c,row,virt)
/* Original Game.exe #9970: actual base Player then shared Web additions. */
bool marvel_original_web_using_player_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{
    return own(o,c,9970) && marvel_original_player_add_states(o,c) &&
        ADD(9997,false) && ADD(9993,false) && ADD(9995,false) && ADD(9996,true);
}
/* Original #10003/#10024 invoke actual WebUsingPlayer nonvirtual base. */
bool marvel_original_venom_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,10003) && marvel_original_web_using_player_add_states(o,c) && ADD(10012,false);}
bool marvel_original_spiderman_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,10024) && marvel_original_web_using_player_add_states(o,c) && ADD(10029,false);}
/* Other actual original class overrides, not per-hero copies of base. */
bool marvel_original_black_panther_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,9131) && marvel_original_player_add_states(o,c) && ADD(9138,false);}
bool marvel_original_cosmic_ghost_rider_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{
    /* #9183 directly calls Player, never WebUsingPlayer; preserve own
     * chain states and original nonnumeric source order. */
    return own(o,c,9183) && marvel_original_player_add_states(o,c) &&
        ADD(9206,false) && ADD(9207,false) && ADD(9208,false) && ADD(9201,false) && ADD(9203,false);
}
bool marvel_original_phoenix_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,9221) && marvel_original_player_add_states(o,c) && ADD(9235,false);}
bool marvel_original_silver_surfer_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,9273) && marvel_original_player_add_states(o,c) && ADD(9280,false) && ADD(9283,false);}
bool marvel_original_phyla_vell_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,9316) && marvel_original_player_add_states(o,c) && ADD(9326,true) && ADD(9327,true);}
bool marvel_original_rocket_racoon_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,9345) && marvel_original_player_add_states(o,c);} /* actual body only calls base */
bool marvel_original_captain_america_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,9373) && marvel_original_player_add_states(o,c) && ADD(9394,false);}
bool marvel_original_wolverine_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,10050) && marvel_original_player_add_states(o,c) && ADD(10061,true) && ADD(10059,true) && ADD(10063,false);}
#undef ADD
