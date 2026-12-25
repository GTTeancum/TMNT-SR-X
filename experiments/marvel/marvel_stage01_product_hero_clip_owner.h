#ifndef MARVEL_STAGE01_PRODUCT_HERO_CLIP_OWNER_H
#define MARVEL_STAGE01_PRODUCT_HERO_CLIP_OWNER_H
#include "marvel_stage01_product_hero_preload_session.h"

/* Actual normal source Player.Render/Character.Render dependencies; this
 * owner qualifies only a reached draw, not the source decision to render.
 * The product GameObjectLayer/Renderer owner must prove the exact pass.
 * No detached body, diagnostic scope or arbitrary future clip accepted. */
typedef enum MarvelStage01ProductHeroClipPass {
    MARVEL_PRODUCT_HERO_CLIP_PRIMARY,
    MARVEL_PRODUCT_HERO_CLIP_PRIMARY_FLASH,
    MARVEL_PRODUCT_HERO_CLIP_OVERLAY_FLASH,
    MARVEL_PRODUCT_HERO_CLIP_SWAP_IN,
    MARVEL_PRODUCT_HERO_CLIP_SHADOW_BLOB,
    MARVEL_PRODUCT_HERO_CLIP_WEB_TIP
} MarvelStage01ProductHeroClipPass;

typedef struct MarvelStage01ProductHeroClipSourceOps {
    void*ctx;
    /* Called only at actual normal source Stage render. Prove the complete
       original source layer/current actor and exact Player.Render,
       Character.Render, FlashFX.Render, ShadowRenderer.Render or
       WebUsingPlayer.Render
       occurrence before native clip/variant acquisition. In particular,
       merely Visible=true does not prove a source overlay or flash pass.
       Read-only occurrence qualification; may be repeated synchronously
       around asset preparation, never execute a second source Render. */
    bool (*owns_actual_source_pass)(void*,const MarvelStage01RoomOwner*,
        uint64_t render_visit,const MarvelStage01DetachedBody*,
        MarvelStage01ProductHeroClipPass,const Animator*);
} MarvelStage01ProductHeroClipSourceOps;

typedef struct MarvelStage01ProductHeroClipReceipt {
    uint64_t render_visit,room_generation,registry_generation,member,
        allocation,incarnation,template_id;
    const AnimSet*actual;
    MarvelStage01ProductHeroClipPass pass;
    MarvelStage01BodyResourceRole role;
    unsigned variant,clip,frame;
    int32_t source_palette_index,native_palette_row;
} MarvelStage01ProductHeroClipReceipt;

typedef struct MarvelStage01ProductHeroClipOwner {
    MarvelProductHeroPreloadSession*preload;
    MarvelStage01RoomOwner*room;
    MarvelStage01SourceRegistry*registry;
    const MarvelStage01ProductHeroClipSourceOps*source;
    MarvelStage01DetachedBody*subject;
    const MarvelStage01BodyOwnerSlot*slot;
    const Animator*animator;
    SDL_threadID thread;
    MarvelStage01ProductHeroClipReceipt scope;
    bool prepared,inflight,failed;
} MarvelStage01ProductHeroClipOwner;

/* Bind the same actual normal preloader/Manager, product Scene and source
 * registry. This does not acquire any texture, create a body or select a
 * player. Caller must retain source callback storage through Stage. */
bool marvel_stage01_product_hero_clip_owner_prepare(MarvelStage01ProductHeroClipOwner*,
    MarvelProductHeroPreloadSession*,MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,
    const MarvelStage01ProductHeroClipSourceOps*);

/* Reached source Animator.Render clip acquisition, before its native
 * sheet is sampled. The clip and variant are derived from the actual
 * currently attached source Animator and selected material, never input
 * guesses. Returns an actual bounded native readiness receipt. */
bool marvel_stage01_product_hero_clip_prepare(MarvelStage01ProductHeroClipOwner*,
    uint64_t render_visit,MarvelStage01DetachedBody*,MarvelStage01ProductHeroClipPass,
    MarvelStage01ProductHeroClipReceipt*);

/* Exact root future.owns_reached_draw forwarding callback (ctx here is
 * the retained HeroClipOwner). True only inside the same synchronous
 * actual prepare call above on the same thread, actor, source role and
 * native current clip. Never a persistent draw authorization. */
bool marvel_stage01_product_hero_clip_owns_reached_draw(void*,
    const MarvelStage01BodyInput*,const AnimSet*,unsigned variant,unsigned clip);
#endif
