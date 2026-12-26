#ifndef MARVEL_ORIGINAL_CAMERA_TARGET_LIST_LIFETIME_H
#define MARVEL_ORIGINAL_CAMERA_TARGET_LIST_LIFETIME_H
#include <stdbool.h>
#include <stdint.h>
/* Source #12857 creates one Targets List before base ctor. Its identity is
 * the real native owner storage, NOT a newly minted actor GUID. Each original
 * Reset calls List.Clear before any generation rebind; deactivate is a
 * distinct Clear before RemoveCamera, not a replacement for Reset's Clear. */
typedef struct MarvelOriginalCameraTargetListLifetime {
 const void *list,*camera;
 uint64_t room_generation,reset_generation;
 unsigned constructor_visits,reset_clears,reset_binds,deactivate_clears;
 bool reset_clear_pending,deactivate_cleared_this_reset;
} MarvelOriginalCameraTargetListLifetime;
static inline bool marvel_original_camera_target_list_same(const MarvelOriginalCameraTargetListLifetime*l,
 const void*list,const void*camera,uint64_t room)
{return l&&list&&camera&&room&&l->constructor_visits==1&&l->list==list&&l->camera==camera&&l->room_generation==room;}
static inline bool marvel_original_camera_target_list_ctor(MarvelOriginalCameraTargetListLifetime*l,
 const void*list,const void*camera,uint64_t room)
{
 if(!l||!list||!camera||!room||l->list||l->camera||l->room_generation||l->reset_generation||
    l->constructor_visits||l->reset_clears||l->reset_binds||l->deactivate_clears||l->reset_clear_pending||l->deactivate_cleared_this_reset)return false;
 *l=(MarvelOriginalCameraTargetListLifetime){.list=list,.camera=camera,.room_generation=room,.constructor_visits=1};
 return true;
}
static inline bool marvel_original_camera_target_list_can_clear(const MarvelOriginalCameraTargetListLifetime*l,
 const void*list,const void*camera,uint64_t room,uint64_t prior,unsigned native_count)
{return marvel_original_camera_target_list_same(l,list,camera,room)&&native_count<2&&
 l->reset_generation==prior&&l->reset_binds==native_count&&l->reset_clears==native_count&&
 !l->reset_clear_pending&&((native_count==0)==(prior==0));}
static inline bool marvel_original_camera_target_list_clear(MarvelOriginalCameraTargetListLifetime*l,
 const void*list,const void*camera,uint64_t room,uint64_t prior,unsigned native_count,bool deactivate)
{
 if(!marvel_original_camera_target_list_can_clear(l,list,camera,room,prior,native_count))return false;
 /* One source virtual Active setter per Reset; false can clear first, then
    actual Reset clears again regardless of list count. */
 if(deactivate){if(l->deactivate_cleared_this_reset)return false;l->deactivate_cleared_this_reset=true;++l->deactivate_clears;return true;}
 ++l->reset_clears;l->reset_clear_pending=true;return true;
}
static inline bool marvel_original_camera_target_list_bind(MarvelOriginalCameraTargetListLifetime*l,
 const void*list,const void*camera,uint64_t room,uint64_t prior,uint64_t next,unsigned native_count)
{
 if(!marvel_original_camera_target_list_same(l,list,camera,room)||native_count<1||native_count>2||
    l->reset_generation!=prior||next<=prior||!l->reset_clear_pending||l->reset_clears!=native_count||
    l->reset_binds+1!=native_count)return false;
 l->reset_generation=next;l->reset_clear_pending=false;l->deactivate_cleared_this_reset=false;++l->reset_binds;return true;
}
#endif
