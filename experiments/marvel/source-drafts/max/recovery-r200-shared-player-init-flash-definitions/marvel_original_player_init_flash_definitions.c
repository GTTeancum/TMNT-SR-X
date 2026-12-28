#include "marvel_original_player_init_flash_definitions.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool rgba(const MarvelOriginalPlayerFlashDefinitionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef array,int32_t index,int32_t r,int32_t g,int32_t b,int32_t alpha)
{
    MarvelOriginalPlayerFlashColor color;
    return CALL(o,color_ctor_rgba,a,r,g,b,alpha,&color) && CALL(o,color_array_store,a,array,index,color);
}
static bool settings(const MarvelOriginalPlayerFlashDefinitionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef *out)
{return CALL(o,game_settings,a,out)&&*out;}
static bool duration(const MarvelOriginalPlayerFlashDefinitionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerFlashDuration kind,float *out)
{
    MarvelOriginalAnimatorRef s;
    if (!CALL(o,custom_flash_duration,a,kind,out)) return false;
    /* Original bgt is ordered, so NaN/zero/negative use source default.
     * Positive reaches a separate actual getter, never cached first read. */
    if (*out>0.f) return CALL(o,custom_flash_duration,a,kind,out);
    return settings(o,a,&s)&&CALL(o,default_flash_duration,a,s,kind,out);
}
bool marvel_original_player_init_flash_definitions(const MarvelOriginalPlayerFlashDefinitionOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef array=0,spawn=0,flash=0,s;
    MarvelOriginalPlayerFlashColor color,transparent;
    bool custom;
    float in,out;
    int32_t count;
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,9592) || !CALL(o,completed_animators,a) ||
        !CALL(o,new_color_array,a,4,&array) || !array ||
        !CALL(o,color_white,a,&color) || !CALL(o,color_array_store,a,array,0,color) ||
        !rgba(o,a,array,1,255,238,136,192) || !rgba(o,a,array,2,255,204,85,128) ||
        !rgba(o,a,array,3,255,136,102,64) ||
        !CALL(o,new_tinted_flash_animation,a,2,0.03333333507180214f,array,&spawn) || !spawn ||
        !CALL(o,store_flash,a,MARVEL_PLAYER_SPAWN_OUT_FLASH,spawn) ||
        !CALL(o,custom_flash_color,a,&color) || !CALL(o,color_transparent,a,&transparent) ||
        !CALL(o,color_inequality,a,color,transparent,&custom)) return false;
    if (custom) {
        if (!CALL(o,custom_flash_color,a,&color)) return false;
    } else if (!settings(o,a,&s) || !CALL(o,default_flash_color,a,s,&color)) return false;
    if (!duration(o,a,MARVEL_PLAYER_FLASH_FADE_IN,&in) ||
        !duration(o,a,MARVEL_PLAYER_FLASH_FADE_OUT,&out) ||
        !CALL(o,custom_flash_step_count,a,&count)) return false;
    if (count!=0) {
        if (!CALL(o,custom_flash_step_count,a,&count)) return false;
    } else if (!settings(o,a,&s) || !CALL(o,default_flash_step_count,a,s,&count)) return false;
    return CALL(o,create_pulse,a,0,color,in,0.f,out,0.f,count,&flash) && flash && flash!=spawn &&
        CALL(o,store_flash,a,MARVEL_PLAYER_PASSIVE_FLASH,flash) &&
        CALL(o,set_update_network_frequency,a,.1f);
}
#undef CALL
