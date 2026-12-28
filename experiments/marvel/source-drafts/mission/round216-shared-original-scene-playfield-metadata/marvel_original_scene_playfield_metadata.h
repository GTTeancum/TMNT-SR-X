#ifndef MARVEL_ORIGINAL_SCENE_PLAYFIELD_METADATA_H
#define MARVEL_ORIGINAL_SCENE_PLAYFIELD_METADATA_H
#include "marvel_original_playfield_load_layers.h"
#include "marvel_original_layer_metadata.h"
typedef struct MarvelOriginalPlayfieldMetadataOps {
    void *ctx;
    bool (*owns_playfield)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_layer_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*layer_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*cast_tile_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*render_list_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*read_render_list_is_3d)(void *,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalPlayfieldMetadataOps;
static inline bool mopf_owned(MarvelOriginalRepresentativeRef r,const MarvelOriginalPlayfieldMetadataOps*o)
{return o&&o->owns_playfield&&marvel_original_representative_valid(r)&&o->owns_playfield(o->ctx,r);}
#define MOPF(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mopf_owned(pf,o))
static inline bool mospm_same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
/* #16504 direct LayerList[0], original TileLayer cast. No class search,
 * bounds inference or placeholder collision layer. */
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_get_collision_layer(MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldMetadataOps*o,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!mopf_owned(pf,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},item={0},cast={0};
    if(!MOPF(get_layer_list,pf,&list)||!marvel_original_representative_valid(list)||
       !MOPF(layer_item,list,0,&item)||!marvel_original_representative_nullable(item)||
       !MOPF(cast_tile_layer,item,&cast)||!marvel_original_representative_nullable(cast)||!mospm_same(item,cast))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=cast;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #16522 direct retained RenderList #16363 Is3D backing, no rendering. */
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_get_is_3d(MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldMetadataOps*o,bool*out)
{
    if(!out||!mopf_owned(pf,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef render={0};bool value;
    if(!MOPF(render_list_field,pf,&render)||!marvel_original_representative_valid(render)||!MOPF(read_render_list_is_3d,render,&value))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=value;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MOPF
typedef struct MarvelOriginalScenePlayfieldMetadataOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_playfield_metadata)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalPlayfieldMetadataOps **);
    /* Actual #16523 target/provider shared with R207. */
    bool (*bind_playfield_set_is3d)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalPlayfieldLayerInitOps **);
    /* Require actual resolved #16668 virtual target and real retained
     * TileLayer metadata, not a replacement rectangle. */
    bool (*bind_tile_layer_rect)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalTileLayerMetadataOps **);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*default_3d_scenes)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*hud_should_update_game_time)(void *,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalScenePlayfieldMetadataOps;
static inline bool mospm_owned(MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePlayfieldMetadataOps*o)
{return o&&o->owns_scene&&marvel_original_representative_valid(scene)&&o->owns_scene(o->ctx,scene);}
#define MOSPM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mospm_owned(scene,o))
/* #13153: Playfield once, nullable collision layer; zero if absent,
 * else actual #16668 through shared R212 and #12465 Size(Rectangle). */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_playfield_size(MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePlayfieldMetadataOps*o,MarvelOriginalScreenVec2*out)
{
    if(!out||!mospm_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef pf={0},layer={0};MarvelOriginalScreenVec2 size;
    if(!MOSPM(get_playfield,scene,&pf)||!marvel_original_representative_nullable(pf))goto incomplete;
    if(pf.object){
        const MarvelOriginalPlayfieldMetadataOps *p=NULL;
        if(!MOSPM(bind_playfield_metadata,pf,&p)||!p||p->ctx!=o->ctx||
           marvel_original_playfield_get_collision_layer(pf,p,&layer)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mospm_owned(scene,o))goto incomplete;
    }
    if(!layer.object){
        if(!MOSPM(vector2_zero,&size))goto incomplete;
    }else{
        const MarvelOriginalTileLayerMetadataOps*t=NULL;MarvelOriginalScreenRect rect;
        if(!MOSPM(bind_tile_layer_rect,layer,&t)||!t||t->ctx!=o->ctx||
           marvel_original_tile_layer_rect(layer,t,&rect)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mospm_owned(scene,o))goto incomplete;
        size=(MarvelOriginalScreenVec2){(float)rect.width,(float)rect.height};
    }
    *out=size;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #13151: nonnull Playfield test then fresh getter, actual #16522;
 * null first getter uses actual EngineSettings.Default3DScenes. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_is_3d(MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePlayfieldMetadataOps*o,bool*out)
{
    if(!out||!mospm_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef pf={0};bool value;
    if(!MOSPM(get_playfield,scene,&pf)||!marvel_original_representative_nullable(pf))goto incomplete;
    if(pf.object){
        const MarvelOriginalPlayfieldMetadataOps*p=NULL;
        if(!MOSPM(get_playfield,scene,&pf)||!marvel_original_representative_valid(pf)||
           !MOSPM(bind_playfield_metadata,pf,&p)||!p||p->ctx!=o->ctx||
           marvel_original_playfield_get_is_3d(pf,p,&value)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mospm_owned(scene,o))goto incomplete;
    }else{
        MarvelOriginalRepresentativeRef settings={0};
        if(!MOSPM(engine_settings,&settings)||!marvel_original_representative_valid(settings)||
           !MOSPM(default_3d_scenes,settings,&value))goto incomplete;
    }
    *out=value;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #13152: first null returns without setting global default; otherwise
 * fresh Playfield and direct already recovered R207 #16523. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_set_is_3d(MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePlayfieldMetadataOps*o,bool value)
{
    if(!mospm_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef pf={0};const MarvelOriginalPlayfieldLayerInitOps*p=NULL;
    if(!MOSPM(get_playfield,scene,&pf)||!marvel_original_representative_nullable(pf))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!pf.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    return MOSPM(get_playfield,scene,&pf)&&marvel_original_representative_valid(pf)&&
       MOSPM(bind_playfield_set_is3d,pf,&p)&&p&&p->ctx==o->ctx&&
       marvel_original_playfield_set_is_3d(pf,p,value)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&mospm_owned(scene,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #13094: null HUD => false; present first getter means actual second
 * HUD's virtual ShouldUpdateGameTime, not a base constant. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_should_update_game_time(MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePlayfieldMetadataOps*o,bool*out)
{
    if(!out||!mospm_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef hud={0};bool b=false;
    if(!MOSPM(get_hud,scene,&hud)||!marvel_original_representative_nullable(hud))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(hud.object&&(!MOSPM(get_hud,scene,&hud)||!marvel_original_representative_valid(hud)||!MOSPM(hud_should_update_game_time,hud,&b)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=b;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MOSPM
#endif
