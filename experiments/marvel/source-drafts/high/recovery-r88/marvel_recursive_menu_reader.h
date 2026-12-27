#ifndef MARVEL_RECURSIVE_MENU_READER_H
#define MARVEL_RECURSIVE_MENU_READER_H
#include "marvel_original_main_gamemenu.h"
#include "marvel_product_menu_control_runtime.h"
#include "marvel_source_identity_time.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef struct MarvelRecursiveMenuReader MarvelRecursiveMenuReader;
typedef enum MarvelRecursiveMenuType {MRM_GROUP=1,MRM_BOX,MRM_NINE,MRM_ANIM} MarvelRecursiveMenuType;
typedef struct MarvelRecursiveMenuValue {uint64_t identity;const MarvelOriginalBinaryReader*reader;MarvelCookedBytes tag,id;const void*source;} MarvelRecursiveMenuValue;
typedef struct MarvelRecursiveMenuEmptyList {uint64_t identity;void*rows;size_t count,capacity;} MarvelRecursiveMenuEmptyList;
typedef struct MarvelRecursiveMenuRow {
 MarvelNativeMenuControl *control;
 const MarvelFrontendNode *typed;
 const MarvelOriginalBinaryReader *reader;
 MarvelRecursiveMenuType type;
 MarvelRecursiveMenuEmptyList dependencies,hits,ctor_properties;
 MarvelRecursiveMenuValue ctor_priority,override_priority,ctor_start_anim,ctor_animation_texture;
 uint64_t children_identity,properties_identity,animator_identity;
 MarvelCookedGuid ctor_guid,id;
 int64_t ctor_time,disposed_time;
 MarvelCookedBytes properties[64],name,texture_path,animation_path;
 size_t prop_count,child_count,child_capacity,field_count;
 struct MarvelRecursiveMenuRow **children;
 MarvelRecursiveMenuValue priority,values[9];
 MarvelFrontendField fields[9];
 float position[3],initial[3],anim_position[2],anim_scale,blink_time;
 bool active,start_active,visible,focus,dirty,disposed,constructed,base_read,read_complete,end_read;
 bool anim_messages,anim_screen_visible,anim_audible,align_screen,anim_hflip,anim_vflip,anim_data_initialized;
 unsigned blink_type,blink_texture;
 uint8_t anim_color[4],blink_color[4],box_color[4],outline[4],nine_tint[4];
 int32_t box_dimensions[4];bool stretch_middle;
 const void*scene,*creator,*source_texture,*source_animation;
 uint64_t texture_identity,animation_identity;
 size_t data_size,written;
 unsigned saved_scope;
 uint8_t *serialized;
} MarvelRecursiveMenuRow;
typedef enum MarvelRecursiveMenuVisit {MRMV_CTOR=1,MRMV_UNLINK,MRMV_NINE_TEXTURE,MRMV_ANIMATION_PATH,MRMV_ANIMATOR_INIT,MRMV_END_WRITE} MarvelRecursiveMenuVisit;
typedef struct MarvelRecursiveMenuOps {
 void*ctx;
 bool(*owns_root)(void*,const MarvelRecursiveMenuReader*);
 /* Actual same process shared source GUID authority, authentic constructor
    scope; no fixed GUID or authored GUID reused for original ctor. */
 bool(*new_guid)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedGuid*);
 bool(*unlink)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*);
 /* Exact reached original typed texture and Animator2dData source
    managers plus native resource; raw/native lease alone insufficient. */
 bool(*load_nine)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes,const void**,uint64_t*,const MarvelNativeControllerTexture**,MarvelProductMenuTextureContent**);
 bool(*owns_nine)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelNativeControllerTexture*,const MarvelProductMenuTextureContent*);
 bool(*load_anim)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes,const void**,uint64_t*,MarvelFrontendAnimLease*);
 bool(*owns_anim)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelFrontendAnimLease*);
 /* Original #16898 Animator.Init calls actual same source
    Animator2dData.Init #16988 after SetAnimationData/audio restore. */
 bool(*init_anim_data)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,const void*,uint64_t,const MarvelFrontendAnimLease*);
 /* Actual current source #10504 FindReadWriterForClassType on same
    retained instance, independent of earlier ReadTypeReader. */
 bool(*owns_write_reader)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,const MarvelOriginalBinaryReader*);
} MarvelRecursiveMenuOps;
struct MarvelRecursiveMenuReader {
 const MarvelRecursiveMenuOps*ops;
 MarvelOriginalMainGameMenu*root;
 MarvelProductMenuControlRuntime*controls;
 MarvelProductMenuPresenterOwner*presenter;
 MarvelNativeMenuTree*tree;
 MarvelRecursiveMenuRow rows[MARVEL_NATIVE_MENU_NODES];
 const MarvelMainMenuReadEvent*event;
 const void*subject;
 MarvelRecursiveMenuRow*current;
 MarvelRecursiveMenuVisit visit;
 size_t blocked_ordinal,completed,constructed;
 bool prepared,running,failed;
};
MarvelRecursiveMenuType marvel_recursive_menu_type(MarvelCookedBytes);
bool marvel_recursive_menu_split_properties(MarvelRecursiveMenuRow*,MarvelCookedBytes);
/* Native source Write(false)+EndWrite output, using actual retained
   sidecar fields and actual child list, never a wire body memcpy. */
bool marvel_recursive_menu_serialize(MarvelRecursiveMenuRow*);
bool marvel_recursive_menu_prepare(MarvelRecursiveMenuReader*,const MarvelRecursiveMenuOps*,MarvelOriginalMainGameMenu*,MarvelProductMenuControlRuntime*,MarvelProductMenuPresenterOwner*);
bool marvel_recursive_menu_run(MarvelRecursiveMenuReader*,MarvelOriginalMainGameMenu*,const MarvelNativeMenuArtOps*);
bool marvel_recursive_menu_owns_event(const MarvelRecursiveMenuReader*,const MarvelOriginalMainGameMenu*,const MarvelMainMenuReadEvent*,const void*,const MarvelOriginalBinaryReader*);
/* Actual source setter occurrence, exact source key on real native row.
   Asset root uses this in addition to same process typed cache authority. */
bool marvel_recursive_menu_owns_asset_visit(const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelRecursiveMenuVisit,MarvelCookedBytes);
bool marvel_recursive_menu_owns_completed(const MarvelRecursiveMenuReader*,const MarvelOriginalMainGameMenu*,const MarvelNativeMenuTree*);
#endif
#endif
