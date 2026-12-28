#ifndef MARVEL_ORIGINAL_SCENE_STATIC_CONSTRUCTION_H
#define MARVEL_ORIGINAL_SCENE_STATIC_CONSTRUCTION_H
#include "marvel_original_camera_reset_lifecycle.h"
typedef struct MarvelOriginalSceneStaticCtorRef {
    MarvelOriginalRepresentativeRef backing,occurrence;
} MarvelOriginalSceneStaticCtorRef;
typedef struct MarvelOriginalSceneStaticCtorOps {
    void *ctx;
    bool (*owns_static_constructor)(void *,const MarvelOriginalSceneStaticCtorRef*);
    bool (*actual_class_logger)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_logger)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*color_ctor_float)(void *,float,float,float,float,MarvelOriginalCameraColor*);
    bool (*write_flash_off)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraColor);
    bool (*source_literal)(void *,const char*,MarvelOriginalRepresentativeRef*);
    bool (*write_level_music_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_hud_views)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_wipe_views)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_open_scenes_list)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_open_scenes)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_scene_being_loaded)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*actual_type_from_handle)(void *,uint32_t,MarvelOriginalRepresentativeRef*);
    bool (*write_scene_info_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_minimap_override_list)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_minimap_override)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*vector3_zero)(void *,MarvelOriginalScreenVec3*);
    bool (*write_forced_spawn_pos)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
} MarvelOriginalSceneStaticCtorOps;
static inline bool mossc_owned(const MarvelOriginalSceneStaticCtorRef*r,const MarvelOriginalSceneStaticCtorOps*o)
{return r&&o&&o->owns_static_constructor&&marvel_original_representative_valid(r->backing)&&marvel_original_representative_valid(r->occurrence)&&o->owns_static_constructor(o->ctx,r);}
#define MOSSC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mossc_owned(r,o))
/* #13252 original Scene2d .cctor, retained logical class fields only.
 * No actual scene, resource, music, view, logger action or spawn. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_static_construct(const MarvelOriginalSceneStaticCtorRef*r,const MarvelOriginalSceneStaticCtorOps*o)
{
    if(!mossc_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0},null={0};MarvelOriginalCameraColor color;MarvelOriginalScreenVec3 zero;
    return MOSSC(actual_class_logger,&v)&&marvel_original_representative_nullable(v)&&MOSSC(write_logger,r->backing,v)&&
       MOSSC(color_ctor_float,0.0f,0.0f,0.0f,0.0f,&color)&&MOSSC(write_flash_off,r->backing,color)&&
       MOSSC(source_literal,"MUS/Levels/",&v)&&marvel_original_representative_valid(v)&&MOSSC(write_level_music_path,r->backing,v)&&
       MOSSC(write_hud_views,r->backing,null)&&MOSSC(write_wipe_views,r->backing,null)&&
       MOSSC(new_open_scenes_list,&v)&&marvel_original_representative_valid(v)&&MOSSC(write_open_scenes,r->backing,v)&&
       MOSSC(source_literal,"",&v)&&marvel_original_representative_valid(v)&&MOSSC(write_scene_being_loaded,r->backing,v)&&
       MOSSC(actual_type_from_handle,UINT32_C(0x02000a1c),&v)&&marvel_original_representative_nullable(v)&&MOSSC(write_scene_info_type,r->backing,v)&&
       MOSSC(new_minimap_override_list,&v)&&marvel_original_representative_valid(v)&&MOSSC(write_minimap_override,r->backing,v)&&
       MOSSC(vector3_zero,&zero)&&MOSSC(write_forced_spawn_pos,r->backing,zero)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOSSC
typedef struct MarvelOriginalSceneInfoCtorRef {
    MarvelOriginalRepresentativeRef info,occurrence;
} MarvelOriginalSceneInfoCtorRef;
typedef struct MarvelOriginalSceneInfoCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalSceneInfoCtorRef*);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_entrances_dictionary)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_entrances)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneInfoCtorOps;
static inline bool mosi_owned(const MarvelOriginalSceneInfoCtorRef*r,const MarvelOriginalSceneInfoCtorOps*o)
{return r&&o&&o->owns_constructor&&marvel_original_representative_valid(r->info)&&marvel_original_representative_valid(r->occurrence)&&o->owns_constructor(o->ctx,r);}
#define MOSI(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mosi_owned(r,o))
/* #12856 direct Object ctor on actual SceneInfo or derived receiver. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_info_construct(const MarvelOriginalSceneInfoCtorRef*r,const MarvelOriginalSceneInfoCtorOps*o)
{
    if(!mosi_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return MOSI(object_ctor,r->info)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #10796 StageRoom constructor: original empty typed Entrance dictionary
 * before direct #12856 same actual derived receiver. No room entry. */
static inline MarvelOriginalRepresentativeResult marvel_original_stage_room_construct(const MarvelOriginalSceneInfoCtorRef*r,const MarvelOriginalSceneInfoCtorOps*o)
{
    if(!mosi_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef entrances={0};
    return MOSI(new_entrances_dictionary,&entrances)&&marvel_original_representative_valid(entrances)&&MOSI(write_entrances,r->info,entrances)&&
       marvel_original_scene_info_construct(r,o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOSI
#endif
