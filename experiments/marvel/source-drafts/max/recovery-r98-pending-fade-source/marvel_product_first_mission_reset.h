#ifndef MARVEL_PRODUCT_FIRST_MISSION_RESET_H
#define MARVEL_PRODUCT_FIRST_MISSION_RESET_H
#include "marvel_product_process_player_root.h"
/* Original #20091 before worker creation, then #10327 ResetReady.
 * This owner can run only after an actual accepted persisted request
 * and the exact native opaque fade arm. */
typedef struct MarvelProductFirstMissionReset {
 MarvelProductProcessPlayerRoot*process;
 uint64_t ticket,visit,last_ticket;
 unsigned phase;
 bool prepared,failed;
} MarvelProductFirstMissionReset;
bool marvel_product_first_mission_reset_prepare(MarvelProductFirstMissionReset*,MarvelProductProcessPlayerRoot*);
bool marvel_product_first_mission_reset_visit(MarvelProductFirstMissionReset*,const MarvelNYNativeCurrentContext*,MarvelNYNativeContextKind,uint64_t ticket);
bool marvel_product_first_mission_reset_owns_player_getter(const MarvelProductFirstMissionReset*);
bool marvel_product_first_mission_reset_owns_packet(const MarvelProductFirstMissionReset*,uint64_t manager,uint64_t visit,unsigned packet,const void*payload,bool reliable,const void*recipient);
#endif
