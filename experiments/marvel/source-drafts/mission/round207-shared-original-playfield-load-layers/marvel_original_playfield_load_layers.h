#ifndef MARVEL_ORIGINAL_PLAYFIELD_LOAD_LAYERS_H
#define MARVEL_ORIGINAL_PLAYFIELD_LOAD_LAYERS_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalPlayfieldLayerInitOps {
    void *ctx;
    bool (*owns_playfield)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_layer_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*is_game_object_layer)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*cast_game_object_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_game_object_layer_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_game_object_layer_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_game_object_layer)(void *,MarvelOriginalRepresentativeRef *);
    /* Genuine Layer.Description backing set with actual source literal. */
    bool (*set_description)(void *,MarvelOriginalRepresentativeRef,const char *);
    bool (*add_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    /* Actual Playfield.set_Is3D #16523, retained RenderList and
     * original RenderList.set_Is3D #16364 backing. */
    bool (*get_render_list_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_render_list_is_3d)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalPlayfieldLayerInitOps;
#define MPL_VALID(x) marvel_original_representative_valid(x)
static inline bool mpl_owned(MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldLayerInitOps*p)
{return p&&p->owns_playfield&&MPL_VALID(pf)&&p->owns_playfield(p->ctx,pf);}
#define MPL_CALL(op,...) (p->op&&p->op(p->ctx,__VA_ARGS__)&&mpl_owned(pf,p))
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_set_is_3d(
    MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldLayerInitOps*p,bool value)
{
    if(!mpl_owned(pf,p))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef render={0};
    return MPL_CALL(get_render_list_field,pf,&render)&&MPL_VALID(render)&&MPL_CALL(write_render_list_is_3d,render,value)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
static inline bool mpl_item(MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldLayerInitOps*p,int32_t i,MarvelOriginalRepresentativeRef*out)
{
    MarvelOriginalRepresentativeRef list={0};
    return MPL_CALL(get_layer_list,pf,&list)&&MPL_VALID(list)&&MPL_CALL(get_item,list,i,out)&&marvel_original_representative_nullable(*out);
}
/* Original #16529 InitLayers. No clearing of retained GO layer before
 * scan, last actual matching occurrence wins. */
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_init_layers(
    MarvelOriginalRepresentativeRef pf,const MarvelOriginalPlayfieldLayerInitOps*p)
{
    if(!mpl_owned(pf,p))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},layer={0},cast={0};
    for(int32_t i=0;;++i){
        int32_t count;bool matches;
        if(!MPL_CALL(get_layer_list,pf,&list)||!MPL_VALID(list)||!MPL_CALL(get_count,list,&count)||count<0)goto incomplete;
        if(i>=count)break;
        if(!mpl_item(pf,p,i,&layer)||!MPL_CALL(is_game_object_layer,layer,&matches)||(!layer.object&&matches))goto incomplete;
        if(matches){
            if(!mpl_item(pf,p,i,&layer)||!MPL_CALL(cast_game_object_layer,layer,&cast)||!marvel_original_representative_nullable(cast)||
               cast.object!=layer.object||cast.lifetime!=layer.lifetime||!MPL_CALL(write_game_object_layer_field,pf,cast))goto incomplete;
        }
    }
    if(!MPL_CALL(get_game_object_layer_field,pf,&layer)||!marvel_original_representative_nullable(layer))goto incomplete;
    if(!layer.object){
        if(!MPL_CALL(new_game_object_layer,&layer)||!MPL_VALID(layer)||!MPL_CALL(write_game_object_layer_field,pf,layer)||
           !MPL_CALL(get_game_object_layer_field,pf,&layer)||!MPL_VALID(layer)||!MPL_CALL(set_description,layer,"Game Object Layer")||
           !MPL_CALL(get_layer_list,pf,&list)||!MPL_VALID(list)||!MPL_CALL(get_game_object_layer_field,pf,&layer)||
           !marvel_original_representative_nullable(layer)||!MPL_CALL(add_layer,list,layer))goto incomplete;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MPL_CALL
typedef struct MarvelOriginalSceneLoadPlayfieldOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_loading_base_scenes)(void *,bool *);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_go_layer_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_playfield_path_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*string_equal_empty)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*new_playfield)(void *,bool,MarvelOriginalRepresentativeRef *);
    bool (*write_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_default_3d_scenes)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*bind_layer_init)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalPlayfieldLayerInitOps **);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    /* Actual #20057 one-arg LoadContent<Playfield> uses this actual
     * manager's source setting then #20055 with forceReload=false. */
    bool (*get_use_global_content_manager)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*load_content_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool,bool,MarvelOriginalRepresentativeRef *);
    bool (*get_layer_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_layer_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_layer_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*is_game_object_layer)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*set_layer_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneLoadPlayfieldOps;
static inline bool mslp_owned(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneLoadPlayfieldOps*o)
{return o&&o->owns_scene&&MPL_VALID(scene)&&o->owns_scene(o->ctx,scene);}
#define MSLP_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mslp_owned(scene,o))
static inline bool mslp_list(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneLoadPlayfieldOps*o,MarvelOriginalRepresentativeRef*out)
{
    MarvelOriginalRepresentativeRef pf={0};
    return MSLP_CALL(get_playfield,scene,&pf)&&MPL_VALID(pf)&&MSLP_CALL(get_layer_list,pf,out)&&MPL_VALID(*out);
}
static inline bool mslp_init_layers(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneLoadPlayfieldOps*o,MarvelOriginalRepresentativeRef pf)
{
    const MarvelOriginalPlayfieldLayerInitOps *p=NULL;
    return MSLP_CALL(bind_layer_init,pf,&p)&&p&&marvel_original_playfield_init_layers(pf,p)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&mslp_owned(scene,o);
}
/* Original #13218 LoadPlayfield. Actual resource/Playfield constructor
 * callbacks mandatory when reached; no format or asset processing. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_load_playfield(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneLoadPlayfieldOps*o)
{
    if(!mslp_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool loading,empty,global;MarvelOriginalRepresentativeRef pf={0},old_go={0},path={0},settings={0},manager={0},list={0},layer={0};
    if(!MSLP_CALL(get_loading_base_scenes,&loading))goto incomplete;
    if(loading)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MSLP_CALL(get_playfield,scene,&pf)||!marvel_original_representative_nullable(pf))goto incomplete;
    if(pf.object&&(!MSLP_CALL(get_playfield,scene,&pf)||!MPL_VALID(pf)||
       !MSLP_CALL(get_go_layer_field,pf,&old_go)||!marvel_original_representative_nullable(old_go)))goto incomplete;
    if(!MSLP_CALL(get_playfield_path_field,scene,&path)||!marvel_original_representative_nullable(path)||
       !MSLP_CALL(string_equal_empty,path,&empty))goto incomplete;
    if(empty){
        bool is3d;const MarvelOriginalPlayfieldLayerInitOps *p=NULL;
        if(!MSLP_CALL(new_playfield,true,&pf)||!MPL_VALID(pf)||!MSLP_CALL(write_playfield,scene,pf)||
           !MSLP_CALL(get_playfield,scene,&pf)||!MPL_VALID(pf)||!MSLP_CALL(get_engine_settings,&settings)||!MPL_VALID(settings)||
           !MSLP_CALL(get_default_3d_scenes,settings,&is3d)||!MSLP_CALL(bind_layer_init,pf,&p)||!p||
           marvel_original_playfield_set_is_3d(pf,p,is3d)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mslp_owned(scene,o)||
           !MSLP_CALL(get_playfield,scene,&pf)||!MPL_VALID(pf)||!mslp_init_layers(scene,o,pf))goto incomplete;
    }else{
        if(!MSLP_CALL(get_context_manager,&manager)||!MPL_VALID(manager)||
           !MSLP_CALL(get_playfield_path_field,scene,&path)||!marvel_original_representative_nullable(path)||
           !MSLP_CALL(get_use_global_content_manager,manager,&global)||!MSLP_CALL(load_content_playfield,manager,path,global,false,&pf)||
           !marvel_original_representative_nullable(pf)||!MSLP_CALL(write_playfield,scene,pf))goto incomplete;
    }
    if(old_go.object){
        for(int32_t i=0;;++i){
            int32_t count;bool match;
            /* Original Count check before old local null check,
             * including next condition after replacement. */
            if(!mslp_list(scene,o,&list)||!MSLP_CALL(get_layer_count,list,&count)||count<0)goto incomplete;
            if(i>=count||!old_go.object)break;
            if(!mslp_list(scene,o,&list)||!MSLP_CALL(get_layer_item,list,i,&layer)||!marvel_original_representative_nullable(layer)||
               !MSLP_CALL(is_game_object_layer,layer,&match)||(!layer.object&&match))goto incomplete;
            if(match){
                if(!mslp_list(scene,o,&list)||!MSLP_CALL(set_layer_item,list,i,old_go))goto incomplete;
                old_go=(MarvelOriginalRepresentativeRef){0};
            }
        }
    }
    if(!MSLP_CALL(get_playfield,scene,&pf)||!marvel_original_representative_nullable(pf))goto incomplete;
    if(pf.object&&(!MSLP_CALL(get_playfield,scene,&pf)||!MPL_VALID(pf)||!mslp_init_layers(scene,o,pf)))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSLP_CALL
#undef MPL_VALID
#endif
