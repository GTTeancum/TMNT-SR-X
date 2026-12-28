#include "marvel_original_player_add_states.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
typedef struct StateMethod {unsigned original;bool is_virtual;} StateMethod;
/* Original Game.exe #9582 exact source ldftn/ldvirtftn occurrence order.
 * These are class source method identities, not authored/selected data.
 * Derived AddStates bodies remain independent original source owners. */
static const StateMethod player_source[]={
    {9774,false},{9775,false},{9818,false},{9776,false},{9777,false},
    {9778,true},{9779,false},{9780,false},{9781,true},{9782,true},
    {9784,true},{9794,true},{9795,false},{9796,true},{9797,false},
    {9798,true},{9799,true},{9800,true},{9802,true},{9803,true},
    {9785,true},{9786,true},{9787,true},{9788,true},{9789,true},
    {9790,true},{9791,true},{9792,true},{9804,true},{9805,true},
    {9806,false},{9807,false},{9809,false},{9810,false},{9811,true},
    {9812,true},{9813,false},{9814,true},{9815,false},{9817,false},{9816,false}
};
static bool own(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
bool marvel_original_actor2d_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{return own(o,c,9052);} /* ParisEngine #9052 original literal ret */
bool marvel_original_player_add_states(const MarvelOriginalPlayerAddStatesOps *o,const MarvelOriginalGameObjectCall *c)
{
    if (!own(o,c,9582) || !marvel_original_actor2d_add_states(o,c)) return false;
    for(unsigned i=0;i<sizeof(player_source)/sizeof(*player_source);i++){
        const StateMethod m=player_source[i];
        MarvelOriginalAnimatorRef fsm=0,delegate=0;
        unsigned target=m.original;
        MarvelOriginalFSMCall call={0};
        /* Each original occurrence independently reads actual _fsm,
         * resolves virtual token only for original ldvirtftn, constructs
         * actual State delegate, then original R192 FSM.AddState. */
        if (!CALL(o,fsm_field,c,&fsm) || !fsm || fsm==c->object) return false;
        if (m.is_virtual && (!CALL(o,resolve_virtual_state_method,c,m.original,&target) || !target)) return false;
        if (!CALL(o,new_state_delegate,c,c->object,m.original,target,&delegate) || !delegate ||
            delegate==c->object || delegate==fsm || !CALL(o,fsm_visit,c,fsm,9753,&call) ||
            call.fsm!=fsm || !call.source_visit || !marvel_original_fsm_add_state(o->fsm,&call,delegate)) return false;
    }
    return true;
}
#undef CALL
