#include "marvel_original_menucontext_add_states.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
/* Original source method identities/ordinal order from six Game.exe
 * AddStates bodies, not authored/menu content or arbitrary state list.
 * All use nonvirtual ldftn, including actual distinct override bodies. */
static const unsigned main_menu[]={0x74c,0x74d,0x753,0x74e,0x74f,0x750,0x751,0x752,0x754,0x755};
static const unsigned mission_select[]={0x772,0x773,0x774};
static const unsigned character_select[]={0x677,0x678,0x679,0x67a,0x67b};
static const unsigned multiplayer_dash[]={0x7d4,0x7d5,0x7d6,0x7d7,0x7d9,0x7da,0x7db,0x7dc,0x7dd,0x7de,0x7e0,0x7df,0x7d8};
static const unsigned hero_lab[]={0x718,0x719};
static const unsigned player_hud[]={0x811};
static bool own(const MarvelOriginalMenuAddStatesOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_body,a,m);}
bool marvel_original_menu_context_add_states_base(const MarvelOriginalMenuAddStatesOps *o,const MarvelOriginalAnimatedObjectCall *a)
{return own(o,a,13926);} /* Engine #13926 literal ret. */
bool marvel_original_menu_context_add_states_override(const MarvelOriginalMenuAddStatesOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalMenuAddStatesMethod m)
{
    const unsigned *methods=0;unsigned count=0;
#define SOURCE(x) do {methods=x;count=(unsigned)(sizeof(x)/sizeof(*(x)));}while(0)
    switch(m){
    case MARVEL_MENU_ADD_STATES_MAIN_MENU:SOURCE(main_menu);break;
    case MARVEL_MENU_ADD_STATES_MISSION_SELECT:SOURCE(mission_select);break;
    case MARVEL_MENU_ADD_STATES_CHARACTER_SELECT:SOURCE(character_select);break;
    case MARVEL_MENU_ADD_STATES_MULTIPLAYER_DASH:SOURCE(multiplayer_dash);break;
    case MARVEL_MENU_ADD_STATES_HERO_LAB:SOURCE(hero_lab);break;
    case MARVEL_MENU_ADD_STATES_PLAYER_HUD:SOURCE(player_hud);break;
    default:return false;
    }
#undef SOURCE
    if (!own(o,a,(unsigned)m) || !marvel_original_menu_context_add_states_base(o,a)) return false;
    MarvelOriginalAnimatedObjectCall delegates[13]={{0}};
    uint64_t visits[13]={0};
    for(unsigned i=0;i<count;++i){
        MarvelOriginalAnimatorRef fsm=0;MarvelOriginalFSMCall visit={0};
        MarvelOriginalAnimatedObjectCall *d=&delegates[i];
        if (!CALL(o,fsm_field,a,&fsm) || !fsm || fsm==a->object ||
            !CALL(o,new_state_delegate,a,methods[i],d) || !d->object || d->object==fsm || d->object==a->object ||
            !d->source_visit || d->source_visit==a->source_visit) return false;
        for(unsigned j=0;j<i;++j) if (d->object==delegates[j].object || d->source_visit==delegates[j].source_visit || d->source_visit==visits[j]) return false;
        if (!CALL(o,fsm_add_visit,a,fsm,d,&visit) || visit.fsm!=fsm || !visit.source_visit ||
            visit.source_visit==a->source_visit || visit.source_visit==d->source_visit) return false;
        for(unsigned j=0;j<i;++j) if (visit.source_visit==delegates[j].source_visit || visit.source_visit==visits[j]) return false;
        visits[i]=visit.source_visit;
        if (!marvel_original_fsm_add_state(o->fsm,&visit,d->object)) return false;
    }
    return true;
}
#undef CALL
