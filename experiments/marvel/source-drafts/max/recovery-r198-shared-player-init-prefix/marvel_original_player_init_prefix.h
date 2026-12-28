#ifndef MARVEL_ORIGINAL_PLAYER_INIT_PREFIX_H
#define MARVEL_ORIGINAL_PLAYER_INIT_PREFIX_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_player_backbuffer_access.h"

/* Original Engine palette metadata query #16868, no texture load or render. */
typedef struct MarvelOriginalAnimatorPaletteOps {
    void *ctx;
    const MarvelOriginalAnimatorQueryOps *query; /* R176 retained data getter */
    bool (*owns_method)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*shader_palette_texture)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*texture_height)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t *);
} MarvelOriginalAnimatorPaletteOps;
bool marvel_original_animator_shader_palette_index_max(const MarvelOriginalAnimatorPaletteOps *,const MarvelOriginalAnimatorCall *,int32_t *);

/* Bounded Player.Init #9592 [0000,0088). True does NOT imply Init
 * completed: next source occurrence is special HUD path assignment.
 * No real allocation, loading, activation or root binding in this owner. */
typedef struct MarvelOriginalPlayerInitPrefixOps {
    void *ctx;
    const MarvelOriginalAnimatorPaletteOps *palette;
    const MarvelOriginalPlayerBackBufferOps *buffer; /* R196 */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*character_init_complete)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*actor_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorCall *);
    bool (*palette_names)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*silhouette_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*palette_names_index_of)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,int32_t *);
    bool (*store_silhouette_palette_id)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*silhouette_palette_id)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*animator_path)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    /* Exact source String.Concat("Missing silhouette palette ",path);
     * diagnostic callback is original Assert.Throw(false,message), not a
     * hard fail substituted for original returning implementation. */
    bool (*missing_silhouette_message)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*assert_throw)(void *,const MarvelOriginalAnimatedObjectCall *,bool,MarvelOriginalAnimatorRef);
    bool (*game_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*quick_hit_count)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*set_knockdown_threshold)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*same_player_buffer_actor)(void *,const MarvelOriginalAnimatedObjectCall *,MOJumpActor **);
    /* Actual source newarr Single[count] zero-initialized, distinct new
     * array; provider owns source allocation. No placeholder array. */
    bool (*new_single_array)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MOActionBuffer **);
    bool (*store_action_back_buffers)(void *,const MarvelOriginalAnimatedObjectCall *,MOJumpActor *,MOActionBuffer *);
    bool (*damage_taker)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*set_blink_when_invulnerable)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool);
} MarvelOriginalPlayerInitPrefixOps;
bool marvel_original_player_init_prefix(const MarvelOriginalPlayerInitPrefixOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
