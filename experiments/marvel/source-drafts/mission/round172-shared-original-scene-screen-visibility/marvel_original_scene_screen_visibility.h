#ifndef MARVEL_ORIGINAL_SCENE_SCREEN_VISIBILITY_H
#define MARVEL_ORIGINAL_SCENE_SCREEN_VISIBILITY_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalScreenRect {int32_t x,y,width,height;} MarvelOriginalScreenRect;
typedef struct MarvelOriginalScreenVec2 {float x,y;} MarvelOriginalScreenVec2;
typedef struct MarvelOriginalScreenVec3 {float x,y,z;} MarvelOriginalScreenVec3;
typedef struct MarvelOriginalCameraZoneOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*get_size)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_zoom)(void *,MarvelOriginalRepresentativeRef,float *);
} MarvelOriginalCameraZoneOps;
/* Qualified ordinary finite conv.i4 domain. Unordered/out-of-range
 * target CLR conversion is not inferred or coerced to an invented rect. */
static inline bool marvel_original_screen_conv_i4(float value,int32_t *out)
{
    if(!(value>=-2147483648.0f&&value<2147483648.0f))return false;
    *out=(int32_t)value;return true;
}
#define MCZ_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
/* #12961 GetScreenZone. Position twice, Size twice, Zoom twice,
 * original individual conv.i4 and source operand order. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_get_screen_zone(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraZoneOps *o,MarvelOriginalScreenRect *out)
{
    if(!out||!o||!o->owns_camera||!marvel_original_representative_valid(camera)||!o->owns_camera(o->ctx,camera))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenRect rect;MarvelOriginalScreenVec3 pos;MarvelOriginalScreenVec2 size;float zoom;
    if(!MCZ_CALL(get_position,camera,&pos)||!marvel_original_screen_conv_i4(pos.x,&rect.x)||
       !MCZ_CALL(get_position,camera,&pos)||!marvel_original_screen_conv_i4(pos.y,&rect.y)||
       !MCZ_CALL(get_size,camera,&size)||!MCZ_CALL(get_zoom,camera,&zoom)||zoom==0.0f||
       !marvel_original_screen_conv_i4(size.x/zoom,&rect.width)||
       !MCZ_CALL(get_size,camera,&size)||!MCZ_CALL(get_zoom,camera,&zoom)||zoom==0.0f||
       !marvel_original_screen_conv_i4(size.y/zoom,&rect.height))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=rect;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCZ_CALL

typedef struct MarvelOriginalSceneVisibilityOps {
    void *ctx;
    bool (*owns_occurrence)(void *);
    bool (*get_active)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_cameras)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_force_reset)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Ownership mapping only; no parallel screen zone, fake camera,
     * retained offset substitution, or extra original getter. */
    bool (*bind_camera_zone)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalCameraZoneOps **);
    /* Existing original XNA Rectangle.Intersects value method. */
    bool (*rectangle_intersects)(void *,MarvelOriginalScreenRect,MarvelOriginalScreenRect,bool *);
} MarvelOriginalSceneVisibilityOps;
#define MSV_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_occurrence(o->ctx))
/* Original #13227 IsVisibleOnScreen static Active-scene query:
 * separate Active/Cameras reads for loop bound and Item. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_is_visible_on_screen(
    const MarvelOriginalSceneVisibilityOps *o,MarvelOriginalScreenRect target,bool *out)
{
    if(!out||!o||!o->owns_occurrence||!o->owns_occurrence(o->ctx))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(int32_t i=0;;++i){
        int32_t count;
        MarvelOriginalRepresentativeRef scene={0},cameras={0},camera={0};
        if(!MSV_CALL(get_active,&scene)||!marvel_original_representative_valid(scene)||
           !MSV_CALL(get_cameras,scene,&cameras)||!marvel_original_representative_valid(cameras)||
           !MSV_CALL(get_count,cameras,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
        if(!MSV_CALL(get_active,&scene)||!marvel_original_representative_valid(scene)||
           !MSV_CALL(get_cameras,scene,&cameras)||!marvel_original_representative_valid(cameras)||
           !MSV_CALL(get_item,cameras,i,&camera)||!marvel_original_representative_nullable(camera))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!camera.object)continue;
        bool reset,intersects;
        if(!MSV_CALL(get_force_reset,camera,&reset))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(reset)continue;
        const MarvelOriginalCameraZoneOps *provider=NULL;MarvelOriginalScreenRect zone;
        if(!MSV_CALL(bind_camera_zone,camera,&provider)||
           marvel_original_camera_get_screen_zone(camera,provider,&zone)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !o->owns_occurrence(o->ctx)||!MSV_CALL(rectangle_intersects,zone,target,&intersects))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(intersects){*out=true;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    }
}
#undef MSV_CALL
#endif
