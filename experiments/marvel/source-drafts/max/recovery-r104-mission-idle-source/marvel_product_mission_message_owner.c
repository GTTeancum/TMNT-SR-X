#include "marvel_product_mission_message_owner.h"
#include <string.h>
static bool fail(MarvelProductMissionMessageOwner*r){if(r)r->failed=true;return false;}
static MarvelProductPostbootFrontend*f(const MarvelProductMissionMessageOwner*r){return r->map->init->frontend;}
static MarvelProductGlobalServices*g(const MarvelProductMissionMessageOwner*r){return f(r)->binding->app->globals;}
static bool root(const MarvelProductMissionMessageOwner*r)
{
 return r&&r->prepared&&!r->failed&&r->ops&&r->map&&marvel_product_mission_map_owns_completed(r->map)&&
    r->network&&g(r)&&g(r)->local&&g(r)->local->network==r->network;
}
static bool source(const MarvelProductMissionMessageOwner*r)
{
 if(!root(r)||!r->context||!r->ticket||!r->visit||r->mode>1||r->node!=r->map->current||
    !marvel_product_mission_map_owns_node(r->map,r->map,r->node)||r->node->locked)return false;
 const MarvelProductPostbootFrontend*z=f(r);const MarvelProductPostbootRootBinding*b=z->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;const MarvelNYNativeContextOwner*c=a->contexts;
 MarvelProductPostbootRegistrySnapshot s={0};
 if(!z->entered||!z->focused||z->phase||!z->info||!a->handed_off||!a->in_context_visit||
    a->last_context!=r->visit||a->last_dispatch!=r->visit||!b->loader.source_inflight||
    b->loader.last_visit!=r->visit||b->loader.main_thread!=SDL_ThreadID()||b->loader.worker||b->loader.thread||
    !c||c->loader_worker||!marvel_product_postboot_registry_read(&b->registry,&s)||!s.loaded||
    s.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||s.source.context!=r->context||s.source.ticket!=r->ticket||
    s.source.actual_source_object!=z||s.source.worker||s.source.exiting||z->info->context!=r->context||z->info->ticket!=r->ticket)return false;
 if(!r->mode)return !c->pending&&(s.source.loading_state==4||s.source.loading_state==5);
 /* #1891 message1 follows successful actual StartStage request, same
    original old Mission sender until opaque loader starts. */
 return c->pending&&c->pending_is_frontend&&c->pending_target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&
    c->pending_ticket&&c->pending_frontend.source_context==r->context&&c->pending_frontend.source_visit==r->visit&&
    s.source.loading_state==0&&g(r)->data->current_stage==r->node->stage;
}
static bool owns(const MarvelProductMissionMessageOwner*r,MarvelMissionMessageVisit phase)
{return source(r)&&r->phase==phase&&r->ops->owns_actual_occurrence(r->ops->ctx,r,phase);}
static bool identity(MarvelProductMissionMessageOwner*r,uint64_t*out)
{
 MarvelProductGlobalServices*x=g(r);
 if(!out||*out||!marvel_product_global_services_identity_begin(x))return false;
 bool ok=*x->serial<UINT64_MAX;if(ok)*out=++*x->serial;
 return marvel_product_global_services_identity_end(x)&&ok;
}
bool marvel_product_mission_message_prepare(MarvelProductMissionMessageOwner*r,MarvelProductMissionMapOwner*m,MarvelProductLocalNetwork*n,const MarvelProductMissionMessageOps*h)
{
 if(!r||r->prepared||!m||!n||!h||!h->ctx||!h->owns_actual_occurrence)return false;
 *r=(MarvelProductMissionMessageOwner){.ops=h,.map=m,.network=n,.prepared=true};return true;
}
bool marvel_product_mission_message_create(void*u,uint64_t context,unsigned mode,uint64_t*out)
{
 MarvelProductMissionMessageOwner*r=u;
 if(!root(r)||!out||*out||r->live||r->phase||mode>1||!context||!f(r)->info||context!=f(r)->info->context)return fail(r);
 const uint64_t v=f(r)->binding->app->last_dispatch;
 /* Both real source actions can occur in SAME fixed frame: direction
    message0 first, then actual late Accept message1. No repeats. */
 if(!v||v<r->last_visit||(v==r->last_visit&&mode<=r->last_mode))return fail(r);
 r->context=context;r->ticket=f(r)->info->ticket;r->visit=v;r->node=r->map->current;r->mode=mode;
 r->phase=MARVEL_MISSION_MESSAGE_CREATE;r->stream=r->writer=0;r->sent=r->wrote=false;r->length=0;
 if(!owns(r,MARVEL_MISSION_MESSAGE_CREATE)||!identity(r,&r->stream)||!identity(r,&r->writer))goto bad;
 /* #19983 IL 0xd BinaryWriter.Write(System.Int32), not byte.
    Exact enum 0 or1, little-endian original source write. */
 r->bytes[0]=(uint8_t)mode;r->bytes[1]=r->bytes[2]=r->bytes[3]=0;r->length=4;r->live=true;
 r->phase=0;*out=r->writer;return true;
bad:r->phase=0;return fail(r);
}
bool marvel_product_mission_message_write(void*u,uint64_t writer,MarvelCookedBytes id)
{
 MarvelProductMissionMessageOwner*r=u;
 if(!root(r)||!r->live||r->phase||r->wrote||r->sent||!writer||writer!=r->writer||r->length!=4||
    !r->node||!r->node->stage||!id.data||!id.size||id.size>sizeof r->bytes-5||
    id.size!=r->node->stage->occurrence.row.name.size||memcmp(id.data,r->node->stage->occurrence.row.name.data,id.size))return fail(r);
 r->phase=MARVEL_MISSION_MESSAGE_STRING;
 if(!owns(r,MARVEL_MISSION_MESSAGE_STRING))goto bad;
 /* Original BinaryWriter.Write(string): UTF8 byte count encoded as
    7-bit integer, then bytes. All16 exact original IDs ASCII<128. */
 for(size_t j=0;j<id.size;j++)if(!id.data[j]||id.data[j]>=128)goto bad;
 r->bytes[4]=(uint8_t)id.size;memcpy(r->bytes+5,id.data,id.size);r->length=5+id.size;r->wrote=true;
 r->phase=0;return true;
bad:r->phase=0;return fail(r);
}
bool marvel_product_mission_message_owns_request(const MarvelProductMissionMessageOwner*r,uint64_t manager,uint64_t visit_id,unsigned packet,const void*payload,bool reliable,const void*recipient)
{
 return r&&r->live&&r->wrote&&!r->sent&&r->stream&&r->writer&&r->length>5&&r->length<=sizeof r->bytes&&
    r->network&&manager==r->network->manager&&visit_id==r->visit&&packet==14&&payload==r&&reliable&&!recipient&&
    owns(r,MARVEL_MISSION_MESSAGE_SEND);
}
bool marvel_product_mission_message_send(void*u,uint64_t writer,uint64_t v)
{
 MarvelProductMissionMessageOwner*r=u;
 if(!root(r)||!r->live||r->phase||!r->wrote||r->sent||writer!=r->writer||v!=r->visit)return fail(r);
 r->phase=MARVEL_MISSION_MESSAGE_SEND;
 /* Actual original local PacketManager owns same synchronous writer,
    evaluates real CanSend/IsConnected; no pretend transport. */
 bool ok=owns(r,MARVEL_MISSION_MESSAGE_SEND)&&marvel_product_local_network_write(r->network,v,14,r,true,NULL);
 r->phase=0;if(!ok)return fail(r);
 r->sent=true;r->live=false;r->last_visit=v;r->last_mode=r->mode;return true;
}
