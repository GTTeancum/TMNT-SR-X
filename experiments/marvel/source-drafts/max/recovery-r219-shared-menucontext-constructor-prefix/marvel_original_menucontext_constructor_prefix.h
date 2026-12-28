#ifndef MARVEL_ORIGINAL_MENUCONTEXT_CONSTRUCTOR_PREFIX_H
#define MARVEL_ORIGINAL_MENUCONTEXT_CONSTRUCTOR_PREFIX_H
#include "marvel_original_actor_fsm_constructor.h"
#include "marvel_original_context_network_id_composition.h" /* canonical Mission 213 + Wave indexed patch */
#include "marvel_original_indexed_id_ctor_entry.h"

/* Original general MenuContext ctor [0000,0027), actual logical
 * children before base Context constructor. No menu/texture load,
 * network/channel activity, audio, input, renderer or native. */
typedef enum MarvelOriginalMenuContextCtorField {
    MARVEL_MENU_CONTEXT_CONFIRM_SOUND,MARVEL_MENU_CONTEXT_CANCEL_SOUND
} MarvelOriginalMenuContextCtorField;
typedef struct MarvelOriginalMenuSoundChild {
    MarvelOriginalAnimatorRef ref;MarvelOriginalRepresentativeRef id;uint64_t source_visit;
} MarvelOriginalMenuSoundChild;
typedef struct MarvelOriginalMenuContextCtorPrefixOps {
    void *ctx;
    const MarvelOriginalFSMConstructorOps *fsm; /* R191 */
    const MarvelOriginalContextNetworkIdOps *context; /* Mission R213 */
    const MarvelOriginalIndexedCtorEntryOps *sound; /* Wave canonical typed entry #20431 */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*reserve_fsm)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalFSMCall *);
    bool (*store_fsm)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    /* Actual new typed SoundID #20431 child reservation and source
     * identity bridge to canonical indexed owner. No sound resource/audio. */
    bool (*reserve_sound_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextCtorField,MarvelOriginalMenuSoundChild *);
    bool (*owns_sound_id_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextCtorField,const MarvelOriginalMenuSoundChild *,const MarvelOriginalIndexedCtorEntryOps *);
    bool (*store_sound_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextCtorField,MarvelOriginalAnimatorRef);
    /* Actual original nonvirtual Context ctor on same allocation.
     * Distinct child constructor occurrence represented by canonical
     * Mission typed refs; external identity bridge, no casts or guesses. */
    bool (*context_ctor_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalContextConstructorRef *);
    bool (*owns_same_context_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalContextConstructorRef *,const MarvelOriginalContextNetworkIdOps *);
} MarvelOriginalMenuContextCtorPrefixOps;
bool marvel_original_menu_context_constructor_prefix(const MarvelOriginalMenuContextCtorPrefixOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
