#ifndef MARVEL_ORIGINAL_SCENE_INIT_VIEW_RESOURCES_H
#define MARVEL_ORIGINAL_SCENE_INIT_VIEW_RESOURCES_H
#include <limits.h>
#include "marvel_original_scene_init_prefix.h"
#include "marvel_original_scene_screen_visibility.h"
typedef enum MarvelOriginalSceneViewArrayField {
    MARVEL_ORIGINAL_SCENE_HUD_VIEWS_1EFC,
    MARVEL_ORIGINAL_SCENE_WIPE_VIEWS_1EFD
} MarvelOriginalSceneViewArrayField;
/* Exact original RenderTarget2D ctor MemberRef 0x81e signature:
 * (GraphicsDevice,int32,int32,bool,SurfaceFormat,DepthFormat,int32,
 * RenderTargetUsage). Numeric enum arguments from original IL. */
typedef struct MarvelOriginalSceneViewTargetArgs {
    int32_t width,height;
    bool mip_map;
    int32_t surface_format,depth_format,multi_sample_count,usage;
} MarvelOriginalSceneViewTargetArgs;
typedef struct MarvelOriginalSceneInitViewOps {
    void *ctx;
    bool (*owns_view_range)(void *,const MarvelOriginalSceneInitPrefixRef *);
    bool (*get_static_view_array)(void *,MarvelOriginalSceneViewArrayField,MarvelOriginalRepresentativeRef *);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_max_players)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    /* Actual typed array newarr RenderTarget2D and static publication. */
    bool (*new_render_target_array)(void *,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*write_static_view_array)(void *,MarvelOriginalSceneViewArrayField,MarvelOriginalRepresentativeRef);
    bool (*get_array_length)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_array_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    /* Existing source Renderer singleton/device and EngineSettings
     * GameResolution provider, not host renderer or resource stubs. */
    bool (*get_renderer)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_graphics_device)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_game_resolution)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*new_render_target_2d)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneViewTargetArgs,MarvelOriginalRepresentativeRef *);
    bool (*write_array_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneInitViewOps;
typedef enum MarvelOriginalSceneInitViewRangeResult {
    MARVEL_ORIGINAL_SCENE_VIEW_RANGE_UNAVAILABLE,
    MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE,
    MARVEL_ORIGINAL_SCENE_VIEW_RANGE_CALLBACK_SEQUENCE_COMPLETE
} MarvelOriginalSceneInitViewRangeResult;
static inline bool msiv_owned(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitViewOps *o)
{return r&&o&&o->owns_view_range&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->actual_init_occurrence)&&o->owns_view_range(o->ctx,r);}
#define MSIV_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msiv_owned(r,o))
#define MSIV_VALID(x) marvel_original_representative_valid(x)
static inline bool msiv_create_array(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitViewOps *o,MarvelOriginalSceneViewArrayField field)
{
    MarvelOriginalRepresentativeRef settings={0},array={0};int32_t max;
    if(!MSIV_CALL(get_engine_settings,&settings)||!MSIV_VALID(settings)||!MSIV_CALL(get_max_players,settings,&max))
        return false;
    /* Original unchecked add then newarr. Invalid negative/wrapped
     * CLR allocation size fails closed; no C signed overflow. */
    if(max==INT32_MAX||max < -1)return false;
    return MSIV_CALL(new_render_target_array,max+1,&array)&&MSIV_VALID(array)&&MSIV_CALL(write_static_view_array,field,array);
}
static inline bool msiv_existing_or_new_target(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitViewOps *o,MarvelOriginalSceneViewArrayField field,int32_t index)
{
    MarvelOriginalRepresentativeRef array={0},resource={0},renderer={0},device={0},settings={0};
    MarvelOriginalScreenVec2 resolution;MarvelOriginalSceneViewTargetArgs args={.mip_map=false,.surface_format=0,.depth_format=2,.multi_sample_count=0,.usage=1};
    if(!MSIV_CALL(get_static_view_array,field,&array)||!MSIV_VALID(array)||
       !MSIV_CALL(get_array_item,array,index,&resource)||!marvel_original_representative_nullable(resource))
        return false;
    if(resource.object)return true;
    /* Original ldsfld again *before* the constructor operand calls.
     * Retain that exact array for stelem.ref even if field changes. */
    if(!MSIV_CALL(get_static_view_array,field,&array)||!MSIV_VALID(array)||
       !MSIV_CALL(get_renderer,&renderer)||!MSIV_VALID(renderer)||!MSIV_CALL(get_graphics_device,renderer,&device)||!MSIV_VALID(device)||
       !MSIV_CALL(get_engine_settings,&settings)||!MSIV_VALID(settings)||!MSIV_CALL(get_game_resolution,settings,&resolution)||
       !marvel_original_screen_conv_i4(resolution.x,&args.width)||
       !MSIV_CALL(get_engine_settings,&settings)||!MSIV_VALID(settings)||!MSIV_CALL(get_game_resolution,settings,&resolution)||
       !marvel_original_screen_conv_i4(resolution.y,&args.height)||
       !MSIV_CALL(new_render_target_2d,device,args,&resource)||!MSIV_VALID(resource)||
       !MSIV_CALL(write_array_item,array,index,resource))return false;
    return true;
}
/* Original #13169 IL0055–0128. Explicit source-range callback sequence,
 * not an Init return or independently qualified actual resource receipt.
 * Never constructs a receipt or invokes later source logic. */
static inline MarvelOriginalSceneInitViewRangeResult marvel_original_scene_init_view_range(
    const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitViewOps *o)
{
    if(!msiv_owned(r,o))return MARVEL_ORIGINAL_SCENE_VIEW_RANGE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef hud={0},wipe={0};
    if(!MSIV_CALL(get_static_view_array,MARVEL_ORIGINAL_SCENE_HUD_VIEWS_1EFC,&hud)||!marvel_original_representative_nullable(hud))
        return MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE;
    if(!hud.object&&(!msiv_create_array(r,o,MARVEL_ORIGINAL_SCENE_HUD_VIEWS_1EFC)||
       !msiv_create_array(r,o,MARVEL_ORIGINAL_SCENE_WIPE_VIEWS_1EFD)))return MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE;
    for(int32_t index=0;;++index){
        int32_t length;
        if(!MSIV_CALL(get_static_view_array,MARVEL_ORIGINAL_SCENE_WIPE_VIEWS_1EFD,&wipe)||!MSIV_VALID(wipe)||
           !MSIV_CALL(get_array_length,wipe,&length)||length<0)
            return MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE;
        if(index>=length)break;
        if(!msiv_existing_or_new_target(r,o,MARVEL_ORIGINAL_SCENE_WIPE_VIEWS_1EFD,index)||
           !msiv_existing_or_new_target(r,o,MARVEL_ORIGINAL_SCENE_HUD_VIEWS_1EFC,index))
            return MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_SCENE_VIEW_RANGE_CALLBACK_SEQUENCE_COMPLETE;
}
#undef MSIV_CALL
#undef MSIV_VALID
#endif
