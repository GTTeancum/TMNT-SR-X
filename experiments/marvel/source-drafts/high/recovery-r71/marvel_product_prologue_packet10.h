#ifndef MARVEL_PRODUCT_PROLOGUE_PACKET10_H
#define MARVEL_PRODUCT_PROLOGUE_PACKET10_H
#include "marvel_product_native_core_services.h"
/* Exact local #616 packet10 leaf; no serialization when original actual
 * IsConnected is false. No generic packet authority or remote transport. */
typedef struct MarvelProductProloguePacket10 {
 MarvelProductNativeCoreServices *core;
 void *ctx;
 bool (*owns_actual_start_level_packet)(void*,const MarvelSourcePlayer*,uint64_t*);
 bool (*read_actual_network_singleton)(void*,const MarvelProductLocalNetwork**);
 const MarvelSourcePlayer *inflight;
 uint64_t visit,completed;
} MarvelProductProloguePacket10;
bool marvel_product_prologue_packet10_write(void*,const MarvelSourcePlayer*);
bool marvel_product_prologue_packet10_owns_request(const MarvelProductProloguePacket10*,uint64_t,uint64_t,unsigned,const void*,bool,const void*);
#endif
