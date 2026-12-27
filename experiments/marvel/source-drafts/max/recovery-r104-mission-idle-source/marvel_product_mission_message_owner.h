#ifndef MARVEL_PRODUCT_MISSION_MESSAGE_OWNER_H
#define MARVEL_PRODUCT_MISSION_MESSAGE_OWNER_H
#include "marvel_product_mission_map_owner.h"
/* Exact original #19983 CreateContextMessage (new MemoryStream +
 * BinaryWriter.Write(Int32 enum)), then source Write(string) and
 * PacketManager.Write(14,writer,true,null) at #1906/#1891.
 * This local source writer never transmits network data. */
typedef enum MarvelMissionMessageVisit {MARVEL_MISSION_MESSAGE_CREATE=1,MARVEL_MISSION_MESSAGE_STRING,MARVEL_MISSION_MESSAGE_SEND} MarvelMissionMessageVisit;
typedef struct MarvelProductMissionMessageOwner MarvelProductMissionMessageOwner;
typedef struct MarvelProductMissionMessageOps {
 void*ctx;
 bool(*owns_actual_occurrence)(void*,const MarvelProductMissionMessageOwner*,MarvelMissionMessageVisit);
} MarvelProductMissionMessageOps;
struct MarvelProductMissionMessageOwner {
 const MarvelProductMissionMessageOps*ops;
 MarvelProductMissionMapOwner*map;
 MarvelProductLocalNetwork*network;
 const MarvelProductMissionMapNode*node;
 uint64_t context,ticket,visit,stream,writer,last_visit;
 unsigned mode,last_mode,phase;
 uint8_t bytes[32];
 size_t length;
 bool prepared,live,wrote,sent,failed;
};
bool marvel_product_mission_message_prepare(MarvelProductMissionMessageOwner*,MarvelProductMissionMapOwner*,MarvelProductLocalNetwork*,const MarvelProductMissionMessageOps*);
bool marvel_product_mission_message_create(void*,uint64_t,unsigned,uint64_t*);
bool marvel_product_mission_message_write(void*,uint64_t,MarvelCookedBytes);
bool marvel_product_mission_message_send(void*,uint64_t,uint64_t);
/* Root source local PacketManager owns_request OR this narrow owner;
 * same actual writer pointer, index14, reliable, null recipient. */
bool marvel_product_mission_message_owns_request(const MarvelProductMissionMessageOwner*,uint64_t manager,uint64_t visit,unsigned packet,const void*payload,bool reliable,const void*recipient);
#endif
