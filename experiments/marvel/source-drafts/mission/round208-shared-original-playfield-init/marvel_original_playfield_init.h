#ifndef MARVEL_ORIGINAL_PLAYFIELD_INIT_H
#define MARVEL_ORIGINAL_PLAYFIELD_INIT_H
#include "marvel_original_scene_init_view_resources.h"
typedef struct MarvelOriginalPlayfieldTilesetOps {
    void *ctx;
    bool (*owns_playfield)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_tilesets_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_tilesets)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_layer_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*is_tile_layer)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*cast_tile_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_tileset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*tilesets_contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*tileset_reset)(void *,MarvelOriginalRepresentativeRef);
    bool (*tilesets_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*tileset_tick)(void *,MarvelOriginalRepresentativeRef,float);
} MarvelOriginalPlayfieldTilesetOps;
#define MPT_VALID(x) marvel_original_representative_valid(x)
static inline bool mpt_owned(MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldTilesetOps*t)
{return t&&t->owns_playfield&&MPT_VALID(pf)&&t->owns_playfield(t->ctx,pf);}
#define MPT_CALL(op,...) (t->op&&t->op(t->ctx,__VA_ARGS__)&&mpt_owned(pf,t))
/* #16528 PopulateTilesets: real retained list clear, real source
 * TileLayer/tileset test, actual Contains, reset then fresh list Add. */
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_populate_tilesets(
    MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldTilesetOps*t)
{
    if(!mpt_owned(pf,t))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef tilesets={0},list={0},layer={0},cast={0},tileset={0};
    if(!MPT_CALL(get_tilesets_field,pf,&tilesets)||!MPT_VALID(tilesets)||!MPT_CALL(clear_tilesets,tilesets))goto incomplete;
    for(int32_t i=0;;++i){
        int32_t count;bool match,contains;
        if(!MPT_CALL(get_layer_list,pf,&list)||!MPT_VALID(list)||!MPT_CALL(get_count,list,&count)||count<0)goto incomplete;
        if(i>=count)break;
        if(!MPT_CALL(get_layer_list,pf,&list)||!MPT_VALID(list)||!MPT_CALL(get_item,list,i,&layer)||!marvel_original_representative_nullable(layer)||
           !MPT_CALL(is_tile_layer,layer,&match)||(!layer.object&&match))goto incomplete;
        if(!match)continue;
        /* Original retained local Layer, not a fresh list item here. */
        if(!MPT_CALL(cast_tile_layer,layer,&cast)||cast.object!=layer.object||cast.lifetime!=layer.lifetime||
           !MPT_CALL(get_tileset,cast,&tileset)||!marvel_original_representative_nullable(tileset))goto incomplete;
        if(!tileset.object)continue;
        if(!MPT_CALL(get_tilesets_field,pf,&tilesets)||!MPT_VALID(tilesets)||!MPT_CALL(tilesets_contains,tilesets,tileset,&contains))goto incomplete;
        if(!contains&&(!MPT_CALL(tileset_reset,tileset)||!MPT_CALL(get_tilesets_field,pf,&tilesets)||!MPT_VALID(tilesets)||
          !MPT_CALL(tilesets_add,tilesets,tileset)))goto incomplete;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #16533 UpdateTilesets: original ordered list enumerator, actual
 * Tick(delta) and finally Dispose. No texture/animation implementation. */
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_update_tilesets(
    MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldTilesetOps*t,float delta)
{
    if(!mpt_owned(pf,t))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},en={0},tileset={0};
    if(!MPT_CALL(get_tilesets_field,pf,&list)||!MPT_VALID(list)||!MPT_CALL(get_enumerator,list,&en)||!MPT_VALID(en))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool done=false,more;
    for(;;){
        if(!MPT_CALL(move_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MPT_CALL(get_current,en,&tileset)||!MPT_VALID(tileset)||!MPT_CALL(tileset_tick,tileset,delta))break;
    }
    bool disposed=MPT_CALL(dispose,en);return done&&disposed?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MPT_CALL
typedef struct MarvelOriginalPlayfieldInitOps {
    void *ctx;
    bool (*owns_playfield)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_shadow_render_target_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_game_resolution)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_renderer)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_graphics_device)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Same genuine original RenderTarget2D ctor provider/arg types as
     * R201; this source site reads one resolution snapshot, not two. */
    bool (*new_render_target_2d)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneViewTargetArgs,MarvelOriginalRepresentativeRef *);
    bool (*write_shadow_render_target_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_render_list_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_render_list_shadow_target)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_go_layer_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_background_overlay)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_foreground_overlay)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Actual original #16438 uses real Active Scene insertion and
     * genuine GameObjectData ctor. No scene/actor insertion here. */
    bool (*insert_game_object)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef,bool);
    bool (*get_layer_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_layer_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_layer_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*virtual_layer_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*is_tile_layer)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*cast_tile_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_collision_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_layer_hidden)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_freeze_tile_animations)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_render_list_is_3d)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual original #16550 required, no heightmap or physics generation. */
    bool (*generate_height_map)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_render_list_shadows_enabled)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalPlayfieldInitOps;
static inline bool mpi_owned(MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldInitOps*o)
{return o&&o->owns_playfield&&MPT_VALID(pf)&&o->owns_playfield(o->ctx,pf);}
#define MPI_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mpi_owned(pf,o))
static inline bool mpi_item(MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldInitOps*o,int32_t i,MarvelOriginalRepresentativeRef*out)
{
    MarvelOriginalRepresentativeRef list={0};
    return MPI_CALL(get_layer_list,pf,&list)&&MPT_VALID(list)&&MPI_CALL(get_layer_item,list,i,out)&&marvel_original_representative_nullable(*out);
}
/* Original #16526 Playfield.Init. Exact retained source provider
 * sequence only, no live object/graphics/heightmap creation here. */
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_init(
    MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldInitOps*o,const MarvelOriginalPlayfieldTilesetOps*t)
{
    if(!mpi_owned(pf,o)||!t||t->ctx!=o->ctx||!mpt_owned(pf,t))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef shadow={0},settings={0},renderer={0},device={0},render={0},context={0},go={0},overlay={0},list={0},layer={0},cast={0},collision={0};
    if(!MPI_CALL(get_shadow_render_target_field,pf,&shadow)||!marvel_original_representative_nullable(shadow))goto incomplete;
    if(!shadow.object){
        MarvelOriginalScreenVec2 res;
        MarvelOriginalSceneViewTargetArgs args={.mip_map=false,.surface_format=0,.depth_format=2,.multi_sample_count=0,.usage=1};
        if(!MPI_CALL(get_engine_settings,&settings)||!MPT_VALID(settings)||!MPI_CALL(get_game_resolution,settings,&res)||
           !MPI_CALL(get_renderer,&renderer)||!MPT_VALID(renderer)||!MPI_CALL(get_graphics_device,renderer,&device)||!MPT_VALID(device)||
           !marvel_original_screen_conv_i4(res.x,&args.width)||!marvel_original_screen_conv_i4(res.y,&args.height)||
           !MPI_CALL(new_render_target_2d,device,args,&shadow)||!MPT_VALID(shadow)||!MPI_CALL(write_shadow_render_target_field,pf,shadow)||
           !MPI_CALL(get_render_list_field,pf,&render)||!MPT_VALID(render)||!MPI_CALL(get_shadow_render_target_field,pf,&shadow)||
           !marvel_original_representative_nullable(shadow)||!MPI_CALL(write_render_list_shadow_target,render,shadow))goto incomplete;
    }
    bool editor,is3d;
    if(!MPI_CALL(get_context_manager,&context)||!MPT_VALID(context)||!MPI_CALL(get_editor_mode,context,&editor))goto incomplete;
    if(!editor){
        if(!MPI_CALL(get_go_layer_field,pf,&go)||!MPT_VALID(go)||!MPI_CALL(get_background_overlay,pf,&overlay)||
           !marvel_original_representative_nullable(overlay)||!MPI_CALL(insert_game_object,go,0,overlay,true)||
           !MPI_CALL(get_go_layer_field,pf,&go)||!MPT_VALID(go)||!MPI_CALL(get_foreground_overlay,pf,&overlay)||
           !marvel_original_representative_nullable(overlay)||!MPI_CALL(insert_game_object,go,0,overlay,true))goto incomplete;
    }
    for(int32_t i=0;;++i){
        int32_t count;bool match;
        if(!MPI_CALL(get_layer_list,pf,&list)||!MPT_VALID(list)||!MPI_CALL(get_layer_count,list,&count)||count<0)goto incomplete;
        if(i>=count)break;
        if(!mpi_item(pf,o,i,&layer)||!MPT_VALID(layer)||!MPI_CALL(virtual_layer_init,layer)||
           !mpi_item(pf,o,i,&layer)||!MPI_CALL(is_tile_layer,layer,&match)||(!layer.object&&match))goto incomplete;
        if(match){
            if(!mpi_item(pf,o,i,&layer)||!MPI_CALL(cast_tile_layer,layer,&cast)||!marvel_original_representative_nullable(cast)||
               cast.object!=layer.object||cast.lifetime!=layer.lifetime)goto incomplete;
            if(cast.object){
                if(!MPI_CALL(get_collision_layer,pf,&collision)||!marvel_original_representative_nullable(collision))goto incomplete;
                if(collision.object==cast.object){
                    if(collision.lifetime!=cast.lifetime||!MPI_CALL(write_layer_hidden,cast,true))goto incomplete;
                }
            }
        }
    }
    if(marvel_original_playfield_populate_tilesets(pf,t)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mpi_owned(pf,o)||
       !MPI_CALL(write_freeze_tile_animations,pf,false)||marvel_original_playfield_update_tilesets(pf,t,0.0f)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !mpi_owned(pf,o)||!MPI_CALL(get_render_list_field,pf,&render)||!MPT_VALID(render)||!MPI_CALL(get_render_list_is_3d,render,&is3d))
        goto incomplete;
    if(is3d&&(!MPI_CALL(generate_height_map,pf)||!MPI_CALL(get_render_list_field,pf,&render)||!MPT_VALID(render)||
       !MPI_CALL(write_render_list_shadows_enabled,render,true)))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MPI_CALL
#undef MPT_VALID
#endif
