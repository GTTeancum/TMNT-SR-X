#ifndef MARVEL_ORIGINAL_SCENE_CONSTRUCTOR_TAIL_H
#define MARVEL_ORIGINAL_SCENE_CONSTRUCTOR_TAIL_H
#include "marvel_original_scene_constructor_prefix.h"
typedef struct MarvelOriginalSceneConstructorTailOps {
    void *ctx;
    /* Actual same constructor occurrence, original prefix through
     * IL0192 already returned in source order. */
    bool (*owns_constructor_tail)(void *,const MarvelOriginalSceneConstructorRef *);
    bool (*get_empty_pixel_texture_static)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    /* Actual original #20055 LoadContent<Texture2D> MethodSpec0x3c4
     * provider on this ContextManager, not a reused reloadable texture
     * owner, arbitrary resource or fabricated cached result. */
    bool (*owns_texture2d_load_body)(void *,const MarvelOriginalSceneConstructorRef *,MarvelOriginalRepresentativeRef);
    bool (*load_content_texture2d)(void *,MarvelOriginalRepresentativeRef,const char *,bool,bool,MarvelOriginalRepresentativeRef *);
    bool (*write_empty_pixel_texture_static)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneConstructorTailOps;
typedef enum MarvelOriginalSceneConstructorTailResult {
    MARVEL_ORIGINAL_SCENE_CTOR_TAIL_UNAVAILABLE,
    MARVEL_ORIGINAL_SCENE_CTOR_TAIL_INCOMPLETE,
    MARVEL_ORIGINAL_SCENE_CTOR_TAIL_CALLBACK_SEQUENCE_COMPLETE
} MarvelOriginalSceneConstructorTailResult;
static inline bool msctt_owned(const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneConstructorTailOps*o)
{
    return r&&o&&o->owns_constructor_tail&&marvel_original_representative_valid(r->scene)&&
        marvel_original_representative_valid(r->actual_constructor_occurrence)&&o->owns_constructor_tail(o->ctx,r);
}
#define MSCTT_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msctt_owned(r,o))
/* Original #13022 IL0192–01b0 (ret at 01af). Exact actual nullable
 * static Texture2D backing and genuine generic source loader. Does not
 * create any actual resource receipt, constructor or provider itself. */
static inline MarvelOriginalSceneConstructorTailResult marvel_original_scene_constructor_tail(
    const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneConstructorTailOps*o)
{
    if(!msctt_owned(r,o))return MARVEL_ORIGINAL_SCENE_CTOR_TAIL_UNAVAILABLE;
    MarvelOriginalRepresentativeRef texture={0},manager={0};
    if(!MSCTT_CALL(get_empty_pixel_texture_static,&texture)||!marvel_original_representative_nullable(texture))
        return MARVEL_ORIGINAL_SCENE_CTOR_TAIL_INCOMPLETE;
    if(texture.object)return MARVEL_ORIGINAL_SCENE_CTOR_TAIL_CALLBACK_SEQUENCE_COMPLETE;
    if(!MSCTT_CALL(get_context_manager,&manager)||!marvel_original_representative_valid(manager)||
       !o->owns_texture2d_load_body||!o->owns_texture2d_load_body(o->ctx,r,manager)||
       !MSCTT_CALL(load_content_texture2d,manager,"Global\\transparentpixel",true,false,&texture)||
       !o->owns_texture2d_load_body(o->ctx,r,manager)||!marvel_original_representative_nullable(texture)||
       !MSCTT_CALL(write_empty_pixel_texture_static,texture))
        return MARVEL_ORIGINAL_SCENE_CTOR_TAIL_INCOMPLETE;
    return MARVEL_ORIGINAL_SCENE_CTOR_TAIL_CALLBACK_SEQUENCE_COMPLETE;
}
#undef MSCTT_CALL
#endif
