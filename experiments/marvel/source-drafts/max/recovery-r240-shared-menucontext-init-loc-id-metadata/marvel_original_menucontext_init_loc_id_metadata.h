#ifndef MARVEL_ORIGINAL_MENUCONTEXT_INIT_LOC_ID_METADATA_H
#define MARVEL_ORIGINAL_MENUCONTEXT_INIT_LOC_ID_METADATA_H
#include "marvel_original_button_display_id_metadata.h"
#include "marvel_original_button_display_constructor_id_loop.h"

/* Original #13924 [003a,0085) logical named LocID requests. The
 * earlier ResetController/FSM/GameMenu.Init source chain must be
 * genuinely complete; no attempt to execute or simulate it here. */
typedef enum MarvelOriginalMenuInitLocLiteral {
    MARVEL_MENU_INIT_LOC_CONFIRM,MARVEL_MENU_INIT_LOC_BACK,MARVEL_MENU_INIT_LOC_HELP
} MarvelOriginalMenuInitLocLiteral;
typedef enum MarvelOriginalMenuInitLocBranch {
    MARVEL_MENU_INIT_LOC_UNAVAILABLE,
    MARVEL_MENU_INIT_LOC_NEEDS_REFRESH_AT_0085,
    MARVEL_MENU_INIT_LOC_NO_DISPLAY_AT_0090
} MarvelOriginalMenuInitLocBranch;
typedef struct MarvelOriginalMenuInitLocMetadataOps {
    void *ctx;
    const MarvelOriginalIndexedCtorEntryOps *loc;
    const MarvelOriginalButtonDisplayIdMetadataOps *display;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Actual already completed earlier #13924 through 003a, including
     * real ResetController/FSM.Init and actual previous _menu null
     * branch or successful GameMenu.Init if genuinely reached. */
    bool (*completed_earlier_init_source)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*button_display_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*source_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuInitLocLiteral,MarvelOriginalCollectionValue *);
    bool (*reserve_named_loc_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuInitLocLiteral,MarvelOriginalButtonDisplayLocChild *);
    bool (*owns_named_loc_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuInitLocLiteral,const MarvelOriginalButtonDisplayLocChild *,const MarvelOriginalIndexedCtorEntryOps *);
    bool (*set_loc_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,const MarvelOriginalButtonDisplayLocChild *,MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalMenuInitLocMetadataOps;
MarvelOriginalMenuInitLocBranch marvel_original_menu_context_init_loc_id_metadata(const MarvelOriginalMenuInitLocMetadataOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
