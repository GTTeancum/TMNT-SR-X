#include "marvel_product_mission_arcade_ctor.h"
#include <math.h>
#include <stdio.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static const char*const states[]={"StateIdle","StateLost","StateWon","StateReady"};
static bool fail(MarvelProductMissionArcadeCtorO*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductMissionArcadeCtorO*r)
{return r&&r->prepared&&!r->failed&&r->init&&r->init->prepared&&!r->init->failed&&r->ops&&r->ops->owns_actual_owner(r->ops->ctx,r);}
static bool source_ctor(const MarvelProductMissionArcadeCtorO*r)
{
 if(!live(r)||!r->init->ctor_prefix||r->init->init_tail_completed)return false;
 const MarvelProductPostbootFrontend*f=r->init->frontend;
 return f&&f->phase==5&&f->info&&f->info->base_init==1&&!f->info->base_reset&&
    marvel_product_postboot_registry_owns_entering(&f->binding->registry,f->info);
}
static MarvelNativeMenuControl*first(MarvelNativeMenuTree*t,uint64_t parent,const char*name)
{
 for(size_t k=0;k<t->count;k++){
    MarvelNativeMenuControl*n=t->node+k;if(n->parent!=parent)continue;
    if(marvel_cooked_string_equals(n->source->base.name,name))return n;
    MarvelNativeMenuControl*p=first(t,n->id,name);if(p)return p;
 }
 return NULL;
}
static MarvelNativeMenuControl*find(MarvelProductMissionArcadeCtorO*r,const MarvelNativeMenuControl*b,const char*k,const char*type,size_t ordinal)
{
 MarvelProductPostbootFrontend*f=r->init->frontend;MarvelNativeMenuControl*n=first(&f->tree,b->id,k);
 return n&&n->ordinal==ordinal&&n->live&&marvel_cooked_string_equals(n->source->base.reader_name,type)&&
    f->menu.art->owns_control(f->menu.art->ctx,n)?n:NULL;
}
bool marvel_product_mission_arcade_ctor_prepare(MarvelProductMissionArcadeCtorO*r,MarvelProductMissionInitOwner*i,const MarvelProductMissionArcadeCtorOps*h)
{
 if(!r||r->prepared||!i||!h||!h->ctx||!h->owns_actual_owner||!h->construct_actual_fsm||!h->owns_actual_fsm||
    !h->append_actual_state||!h->owns_actual_state||!h->owns_actual_story_tick)return false;
 *r=(MarvelProductMissionArcadeCtorO){.ops=h,.init=i,.prepared=true};return live(r)||fail(r);
}
bool marvel_product_mission_arcade_construct(void*u,const MarvelProductMissionInitOwner*i,unsigned index,const MarvelNativeMenuControl*b,uint64_t*out)
{
 MarvelProductMissionArcadeCtorO*r=u;
 if(!source_ctor(r)||i!=r->init||index>=2||index!=r->count||!b||b!=i->arcade_base[index]||
    b->ordinal!=45+14*index||!out||*out)return fail(r);
 MarvelProductMissionArcadePanel*p=r->panels+index;MarvelProductGlobalServices*g=i->frontend->menu.globals;
 if(!marvel_product_global_services_identity_begin(g))return fail(r);
 bool ok=*g->serial<UINT64_MAX;if(ok)p->identity=++*g->serial;
 if(!marvel_product_global_services_identity_end(g)||!ok)return fail(r);
 /* #1661 initialPosition zero, actual FSM ctor #9747 state/next/previous
    =255, empty delegate list before original base object constructor. */
 p->current_state=p->next_state=p->previous_state=255;
 if(!r->ops->construct_actual_fsm(r->ops->ctx,p,&p->fsm)||!p->fsm||!r->ops->owns_actual_fsm(r->ops->ctx,p))return fail(r);
 p->index=index;p->base=(MarvelNativeMenuControl*)b;size_t k=b->ordinal;
#define FIND(member,name,cls,ord) do{p->member=find(r,b,name,T(cls),ord);if(!p->member)return fail(r);}while(0)
 FIND(stage_name,"StageName",MenuTextControl,k+1);FIND(location,"Location",DialogControl,k+2);
 FIND(location_icon,"LocationIcon",AnimatedObjectControl,k+3);FIND(player_panels,"Selection",AnimatedObjectControl,k+5);
 FIND(flash,"Flash",AnimatedObjectControl,k+4);
 if(g->data->engine.max_players!=4)return fail(r);p->selecting_count=(unsigned)g->data->engine.max_players;
 if(g->data->engine.max_players!=4)return fail(r);p->selection_count=(unsigned)g->data->engine.max_players;
 char key[24];for(unsigned j=0;j<p->selecting_count;j++){
    snprintf(key,sizeof key,"P%uSelecting",j+1);FIND(selecting[j],key,AnimatedObjectControl,k+7+2*j);
    snprintf(key,sizeof key,"P%uSelection",j+1);FIND(selection[j],key,AnimatedObjectControl,k+6+2*j);
 }
#undef FIND
 float pos[3];if(!i->ops->read_actual_position(i->ops->ctx,b,pos)||!isfinite(pos[0])||!isfinite(pos[1]))return fail(r);
 p->initial_position[0]=pos[0];p->initial_position[1]=pos[1];
 /* #1665 actual original FSM.AddState in source method order. No
    SetState during this constructor; Arcade Reset is distinct. */
 for(unsigned j=0;j<4;j++){
    if(!r->ops->append_actual_state(r->ops->ctx,p,j,states[j],1672+j,&p->delegate[j])||!p->delegate[j]||
       !r->ops->owns_actual_state(r->ops->ctx,p,j,states[j],1672+j,p->delegate[j]))return fail(r);
    ++p->state_count;
 }
 p->constructed=true;++r->count;*out=p->identity;return true;
}
bool marvel_product_mission_arcade_owns_panel(void*u,const MarvelProductMissionInitOwner*i,unsigned index,const MarvelNativeMenuControl*b,uint64_t id)
{
 MarvelProductMissionArcadeCtorO*r=u;if(!live(r)||i!=r->init||index>=r->count||index>=2)return false;
 const MarvelProductMissionArcadePanel*p=r->panels+index;
 if(!p->constructed||p->index!=index||p->base!=b||!id||id!=p->identity||!p->fsm||p->state_count!=4||
    !r->ops->owns_actual_fsm(r->ops->ctx,p))return false;
 for(unsigned j=0;j<4;j++)if(!r->ops->owns_actual_state(r->ops->ctx,p,j,states[j],1672+j,p->delegate[j]))return false;
 return true;
}
bool marvel_product_mission_arcade_tick_unentered_story(MarvelProductMissionArcadeCtorO*r,unsigned index,uint64_t visit,float dt)
{
 if(!live(r)||index>=2||!visit||!isfinite(dt)||dt<0||!r->init->init_tail_completed||
    !marvel_product_mission_arcade_owns_panel(r,r->init,index,r->init->arcade_base[index],r->init->arcade_panel[index])||
    !r->ops->owns_actual_story_tick(r->ops->ctx,r,index,visit,dt))return false;
 MarvelProductMissionArcadePanel*p=r->panels+index;
 if(visit<=p->last_tick||p->current_state!=255||p->next_state!=255||p->previous_state!=255)return false;
 /* #1667 ArcadeVotePanel.Tick -> actual FSM.Tick #9750 has no current
    delegate at 255. Not a skipped entered Arcade state. */
 p->last_tick=visit;return true;
}
