#include "marvel_product_mission_gameinfo_bridge.h"
static bool fail(MarvelProductMissionGameInfoBridge*b){if(b)b->failed=true;return false;}
static bool live(const MarvelProductMissionGameInfoBridge*b)
{
 const MarvelProductStageSelectionStore*s=b?b->store:NULL;
 return b&&b->prepared&&!b->failed&&b->launch&&s&&s->prepared&&!s->failed&&
   s->globals&&s->globals->data&&s->singletons&&s->runtime&&s->flow&&
   s->globals->source_singletons==s->singletons&&s->globals->stage_data_runtime==s->runtime&&
   s->singletons->globals==s->globals&&s->runtime->globals==s->globals&&
   s->flow->contexts==s->contexts&&s->flow->players==&s->globals->data->players&&
   marvel_product_source_game_info_owns(s->singletons,s->singletons->game_info);
}
static bool source(const MarvelProductMissionGameInfoBridge*b,MarvelProductMissionOccurrence p)
{
 return live(b)&&b->launch->flow==b->store->flow&&b->launch->stage_data==b->store->runtime&&
   marvel_product_mission_launch_owns_occurrence(b->launch,p);
}
bool marvel_product_mission_gameinfo_bridge_prepare(MarvelProductMissionGameInfoBridge*b,MarvelProductMissionLaunch*l,MarvelProductStageSelectionStore*s)
{
 if(!b||b->prepared||b->failed||!l||!s||!s->prepared||s->failed||
    s->phase||!s->globals||!s->globals->data||s->globals->data->current_stage||
    l->in_accept||l->requested||l->complete||l->failed)return false;
 /* Stable App binding may precede the actual MissionSelect construction.
    A prepared launch must already reference these same owners. */
 if(l->prepared&&(l->flow!=s->flow||l->stage_data!=s->runtime))return false;
 *b=(MarvelProductMissionGameInfoBridge){.launch=l,.store=s,.prepared=true};
 return live(b)||fail(b);
}
static bool begin(MarvelProductMissionGameInfoBridge*b,MarvelProductMissionOccurrence p)
{
 if(!source(b,p)||b->occurrence||!b->launch->context||!b->launch->visit)return false;
 if(b->context!=b->launch->context||b->visit!=b->launch->visit){
    if(b->context==b->launch->context&&b->launch->visit<=b->visit)return false;
    b->context=b->launch->context;b->visit=b->launch->visit;b->seen=0;
 }
 unsigned bit=1u<<(unsigned)p;
 if(b->seen&bit)return false;
 b->occurrence=(unsigned)p;return true;
}
static bool end(MarvelProductMissionGameInfoBridge*b,MarvelProductMissionOccurrence p,bool ok)
{
 ok=ok&&b->occurrence==(unsigned)p&&source(b,p)&&b->context==b->launch->context&&b->visit==b->launch->visit;
 b->occurrence=0;
 if(!ok)return fail(b);
 b->seen|=1u<<(unsigned)p;return true;
}
bool marvel_product_mission_gameinfo_owns_getter(const MarvelProductMissionGameInfoBridge*b)
{
 if(!b||!b->occurrence||b->occurrence==MARVEL_MISSION_LAUNCH_STAGE_STORE)return false;
 const MarvelProductMissionOccurrence p=(MarvelProductMissionOccurrence)b->occurrence;
 return source(b,p)&&b->context==b->launch->context&&b->visit==b->launch->visit&&
   !(b->seen&(1u<<(unsigned)p))&&marvel_product_mission_launch_owns_gameinfo_getter(b->launch,p);
}
bool marvel_product_mission_gameinfo_owns_source_store(const MarvelProductMissionGameInfoBridge*b,MarvelProductStageStoreKind k,const MarvelStageDataObject*s,uint64_t v)
{
 return k==MARVEL_STAGE_STORE_MISSION_LAUNCH&&source(b,MARVEL_MISSION_LAUNCH_STAGE_STORE)&&
   b->occurrence==MARVEL_MISSION_LAUNCH_STAGE_STORE&&b->context==b->launch->context&&b->visit==v&&
   !(b->seen&(1u<<MARVEL_MISSION_LAUNCH_STAGE_STORE))&&
   marvel_product_mission_launch_owns_stage_store(b->launch,s,v);
}
bool marvel_product_mission_gameinfo_read_mode(void*u,MarvelProductMissionOccurrence p,unsigned*out)
{
 MarvelProductMissionGameInfoBridge*b=u;
 if(!out||(p!=MARVEL_MISSION_ACCEPT_MODE&&p!=MARVEL_MISSION_LAUNCH_MODE&&p!=MARVEL_MISSION_START_MODE&&p!=MARVEL_MISSION_PACKET_MODE)||
    !begin(b,p))return false;
 /* Actual source GameInfo.Singleton property at this one occurrence. */
 unsigned value=0;bool ok=marvel_product_source_game_info_mode(b->store->singletons,&value);
 if(!end(b,p,ok))return false;*out=value;return true;
}
bool marvel_product_mission_gameinfo_store(void*u,const MarvelStageDataObject*s,uint64_t v)
{
 MarvelProductMissionGameInfoBridge*b=u;const MarvelProductMissionOccurrence p=MARVEL_MISSION_LAUNCH_STAGE_STORE;
 if(!s||!v||!begin(b,p))return false;
 /* R58 owns the distinct Singleton getter, old virtual Uninit and backing
    CurrentStageData store. This bridge is its independent R63 caller. */
 return end(b,p,marvel_product_mission_gameinfo_owns_source_store(b,MARVEL_STAGE_STORE_MISSION_LAUNCH,s,v)&&
   marvel_product_stage_selection_store_write(b->store,MARVEL_STAGE_STORE_MISSION_LAUNCH,s,v));
}
bool marvel_product_mission_gameinfo_read_current(void*u,MarvelProductMissionOccurrence p,const MarvelStageDataObject**out)
{
 MarvelProductMissionGameInfoBridge*b=u;
 if(!out||p!=MARVEL_MISSION_START_CURRENT_STAGE||!begin(b,p))return false;
 uint64_t id=0;bool ok=marvel_product_source_game_info_get(b->store->singletons,&id)&&
   id==b->store->singletons->game_info;
 const MarvelStageDataObject*s=ok?b->store->globals->data->current_stage:NULL;
 ok=ok&&s&&s==b->launch->stage&&marvel_product_stage_data_runtime_find(b->store->runtime,s);
 if(!end(b,p,ok))return false;*out=s;return true;
}
