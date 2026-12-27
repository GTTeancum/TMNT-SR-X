#include "marvel_product_prologue_packet10.h"
#include <math.h>
#include <string.h>
static bool current(const MarvelProductProloguePacket10*o,const MarvelSourcePlayer*p,uint64_t*out)
{
 const MarvelProductNativeCoreServices*c=o?o->core:NULL;
 MarvelProductGlobalServices*g=c?c->globals:NULL;
 MarvelProductLocalNetwork*n=c?c->network:NULL;
 return g&&g->data&&c->prepared&&c->early&&n&&n->ops==&c->network_ops&&
    n->manager==c->early->network_manager&&n->singleton_receipt==n->manager&&p&&p->live&&p->local&&
    !g->data->players.class_empty_only&&marvel_source_player(&g->data->players,p->id)==p&&
    o->owns_actual_start_level_packet&&o->read_actual_network_singleton&&out&&
    o->owns_actual_start_level_packet(o->ctx,p,out)&&*out;
}
bool marvel_product_prologue_packet10_owns_request(const MarvelProductProloguePacket10*o,uint64_t manager,uint64_t visit,unsigned type,const void*payload,bool reliable,const void*recipient)
{
 uint64_t actual=0;
 return o&&o->inflight==payload&&current(o,o->inflight,&actual)&&actual==visit&&visit==o->visit&&
   manager==o->core->network->manager&&type==10&&reliable&&!recipient;
}
bool marvel_product_prologue_packet10_write(void*u,const MarvelSourcePlayer*p)
{
 MarvelProductProloguePacket10*o=u;uint64_t visit=0;
 if(!current(o,p,&visit)||o->inflight||o->completed==UINT64_MAX)return false;
 MarvelProductLocalNetwork*n=o->core->network;const MarvelProductLocalNetwork*actual=NULL;
 /* Original #616 getter and get_PacketMan; #11192 exact source index
    and #11158 CanSend then second getter/#11323 IsConnected. The current
    supported local source PacketPlayerInfo has no delay and no peer. */
 if(!o->read_actual_network_singleton(o->ctx,&actual)||actual!=n||
    !marvel_product_local_network_boot_ready(n)||n->packet_count<=10||n->read_writers[10].source_index!=10||
    !n->read_writers[10].identity||strcmp(n->read_writers[10].original_type,"Paris.Engine.Networking.PacketPlayerInfo")||
    !isfinite(n->read_writers[10].delay_next_request)||n->read_writers[10].delay_next_request>0||
    !o->read_actual_network_singleton(o->ctx,&actual)||actual!=n)return false;
 bool connected=true;
 if(!marvel_product_local_network_connected(n,&connected)||connected||n->packet_requests==SIZE_MAX)return false;
 size_t before=n->packet_requests,writes=n->packet_writes;
 o->inflight=p;o->visit=visit;
 bool ok=marvel_product_prologue_packet10_owns_request(o,n->manager,visit,10,p,true,NULL)&&
    marvel_product_local_network_write(n,visit,10,p,true,NULL);
 o->inflight=NULL;o->visit=0;
 if(!ok||n->packet_requests!=before+1||n->packet_writes!=writes)return false;
 ++o->completed;return true;
}
