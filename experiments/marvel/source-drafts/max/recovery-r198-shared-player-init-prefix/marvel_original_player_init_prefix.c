#include "marvel_original_player_init_prefix.h"
#include <limits.h>
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool data(const MarvelOriginalAnimatorPaletteOps *o,const MarvelOriginalAnimatorCall *q,MarvelOriginalAnimatorRef *out)
{return o->query && CALL(o->query,animation_data,q,out);}
bool marvel_original_animator_shader_palette_index_max(const MarvelOriginalAnimatorPaletteOps *o,const MarvelOriginalAnimatorCall *q,int32_t *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalAnimatorRef d,t;
    int32_t h;
    if (!o || !q || !q->animator || !q->source_visit || !CALL(o,owns_method,q,16868) || !data(o,q,&d)) return false;
    if (!d) return true;
    if (!data(o,q,&d) || !d || !CALL(o,shader_palette_texture,q,d,&t)) return false;
    if (!t) return true;
    /* Deliberate original third data read and second texture read;
     * unchecked CLR Int32 subtraction, not clamp. */
    if (!data(o,q,&d) || !d || !CALL(o,shader_palette_texture,q,d,&t) || !t || !CALL(o,texture_height,q,t,&h)) return false;
    *out=h==INT32_MIN?INT32_MAX:h-1;
    return true;
}
static bool actor_animator(const MarvelOriginalPlayerInitPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef *retained,unsigned offset,MarvelOriginalAnimatorCall *q)
{
    MarvelOriginalAnimatorRef r;
    if (!CALL(o,actor_animator,a,&r) || !r || (*retained && *retained!=r) ||
        !CALL(o,animator_visit,a,r,offset,q) || q->animator!=r || !q->source_visit) return false;
    *retained=r;
    return true;
}
bool marvel_original_player_init_prefix(const MarvelOriginalPlayerInitPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef retained=0,d,names,literal,path,message,settings,damage;
    MarvelOriginalAnimatorCall q;
    MOJumpActor *actor;
    MOActionBuffer *array;
    int32_t value,count;
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,9592) ||
        !CALL(o,character_init_complete,a) ||
        !actor_animator(o,a,&retained,0x0008,&q) || !o->palette || !data(o->palette,&q,&d) || !d ||
        !CALL(o,palette_names,a,d,&names) || !names || !CALL(o,silhouette_literal,a,&literal) || !literal ||
        !CALL(o,palette_names_index_of,a,names,literal,&value) ||
        !CALL(o,store_silhouette_palette_id,a,value) || !CALL(o,silhouette_palette_id,a,&value)) return false;
    if (value<0) {
        if (!actor_animator(o,a,&retained,0x0031,&q) ||
            !marvel_original_animator_shader_palette_index_max(o->palette,&q,&value) ||
            !CALL(o,store_silhouette_palette_id,a,value) ||
            !actor_animator(o,a,&retained,0x0047,&q) || !CALL(o,animator_path,&q,&path) ||
            !CALL(o,missing_silhouette_message,a,path,&message) || !message ||
            !CALL(o,assert_throw,a,false,message)) return false;
    }
    return CALL(o,game_settings,a,&settings) && settings && CALL(o,quick_hit_count,a,settings,&value) &&
        CALL(o,set_knockdown_threshold,a,value) && CALL(o,same_player_buffer_actor,a,&actor) && actor &&
        marvel_original_player_resolved_action_back_buffer_count(o->buffer,actor,&count) &&
        CALL(o,new_single_array,a,count,&array) && array &&
        CALL(o,store_action_back_buffers,a,actor,array) &&
        CALL(o,damage_taker,a,&damage) && damage && CALL(o,set_blink_when_invulnerable,a,damage,true);
}
#undef CALL
