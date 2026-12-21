#ifndef MARVEL_STOCK_BODY_LINKS_H
#define MARVEL_STOCK_BODY_LINKS_H
#include "stock_body_pairs.h"
#include "stage01_boot.h"

typedef struct MarvelStockBodyLink {
    MarvelStage01Id identity;
    const MarvelSoloBody *body;
    MarvelStockDisplacement *motion;
    bool owner_is_network_object,has_link_parent,permanent,fallthrough_link;
} MarvelStockBodyLink;
typedef struct MarvelStockBodyLinkOps {
    void *ctx;
    size_t (*count)(void *,const MarvelSoloBody *);
    bool (*at)(void *,const MarvelSoloBody *,size_t,MarvelStockBodyLink *);
    bool (*parent_playfield_type)(void *,const MarvelSoloBody *,unsigned *);
    bool (*mark_child_fallthrough)(void *,MarvelStage01Id);
    bool (*move_child_then_store_delta)(void *,MarvelStage01Id,MarvelRingPoint new_pos,MarvelRingPoint delta);
    bool (*remove_child_and_reset_link)(void *,const MarvelSoloBody *,MarvelStage01Id);
    bool (*publish_linked_position_if_same_body)(void *,const MarvelSoloBody *);
} MarvelStockBodyLinkOps;

bool marvel_stock_body_link_tick(const MarvelStockBodyLinkOps *,const MarvelSoloBody *);
bool marvel_stock_body_link_sync(const MarvelStockBodyLinkOps *,const MarvelSoloBody *,bool has_link_parent);

/* CleanupLinkedChildren (#13677). Use the actual parent's ordered
 * LinkedChildren list with retained canonical child pairs, never a copy of
 * the Scene registry or a list of actor IDs. */
typedef struct MarvelStockBodyLinkCleanupOps {
    void *ctx;
    /* Borrow must distinguish known empty from unavailable. Success supplies
     * a nonnull list; end_children must still tolerate the exact returned
     * pointer on any successful borrow, even if the view fails validation.
     * Keep list shape and children fixed through end_children, and retain
     * the parent pair/body through the later clear_current_children. */
    bool (*begin_children)(void *,MarvelBodyPairItem *,const MarvelBodyPairList **);
    void (*end_children)(void *,const MarvelBodyPairList *);
    /* Re-read the actual parent's link list and Clear once after iteration.
     * This is not the per-row remove/reset used during TickLinks. */
    bool (*clear_current_children)(void *,MarvelBodyPairItem *);
} MarvelStockBodyLinkCleanupOps;

/* Intended under the existing cleanup_children facade. False after a
 * successful borrow can follow child writes; do not retry or fall back. */
bool marvel_stock_body_link_cleanup(const MarvelStockBodyLinkCleanupOps *,MarvelBodyPairItem *);

typedef struct MarvelStockVisualLinkOps {
    void *ctx;
    bool (*active_dirty_parent)(void *);
    bool (*parent_child_position)(void *,MarvelRingPoint *);
    bool (*read_position)(void *,MarvelRingPoint *);
    bool (*write_position)(void *,MarvelRingPoint);
    bool (*child_dirty)(void *);
} MarvelStockVisualLinkOps;
bool marvel_stock_visual_link_update(const MarvelStockVisualLinkOps *,MarvelRingPoint *prior_attachment,bool *dirty);
#endif
