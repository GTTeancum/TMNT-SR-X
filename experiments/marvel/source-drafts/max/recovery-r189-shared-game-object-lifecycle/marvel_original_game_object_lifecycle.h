#ifndef MARVEL_ORIGINAL_GAME_OBJECT_LIFECYCLE_H
#define MARVEL_ORIGINAL_GAME_OBJECT_LIFECYCLE_H
#include "marvel_original_animated_object_reset.h"

/* Generic original ParisObject/GameObject2d retained base receiver.
 * Reuse object/visit identity shared by AnimatedGameObject source. */
typedef MarvelOriginalAnimatedObjectCall MarvelOriginalGameObjectCall;
typedef struct MarvelOriginalGameObjectLifecycleOps {
    void *ctx;
    bool (*owns_body)(void *,const MarvelOriginalGameObjectCall *,unsigned);
    bool (*store_has_focus)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*set_initialized)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*pool_object)(void *,const MarvelOriginalGameObjectCall *,bool *);
    /* Actual virtual AddMessageLinks and actual nonvirtual UnlinkAllMessages
     * external source bindings; no actual dispatch here. */
    bool (*add_message_links)(void *,const MarvelOriginalGameObjectCall *);
    bool (*unlink_all_messages)(void *,const MarvelOriginalGameObjectCall *);
    bool (*store_serialized_data)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*set_disposed)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*set_creator)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*set_activate_by_screen_visibility)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*context_manager)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*editor_mode)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*is_member_of_visibility_activation_group)(void *,const MarvelOriginalGameObjectCall *,bool *);
    bool (*start_active)(void *,const MarvelOriginalGameObjectCall *,bool *);
    bool (*set_active)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*set_horizontal_flipped)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*set_force_network_sync)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*set_link_type)(void *,const MarvelOriginalGameObjectCall *,int32_t);
    bool (*override_render_priority)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*clear_render_priority)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*hits_processed)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*clear_hits_processed)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_handoff_timer)(void *,const MarvelOriginalGameObjectCall *,float);
    bool (*store_handoff_reason)(void *,const MarvelOriginalGameObjectCall *,int32_t);
    bool (*initial_position)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatedResetVec3 *);
    bool (*set_position)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatedResetVec3);
    bool (*active_scene)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*collision_manager)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    /* Actual source scene logical invalidation call, no collision solver. */
    bool (*invalidate_game_object)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    /* Exact source GameObject2d.Link property and real collection owners. */
    bool (*link_field)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*store_link)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*linked_children)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*remove_child)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool *);
    bool (*add_child)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*linked_link)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    /* Actual exact Assert.Throw(condition, original Circular link literal)
     * source call, never a guessed graph or fallback. */
    bool (*assert_not_circular_link)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*reset_link_position)(void *,const MarvelOriginalGameObjectCall *);
} MarvelOriginalGameObjectLifecycleOps;
bool marvel_original_paris_object_init(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_paris_object_reset(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_paris_object_uninit(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_paris_object_init_default_property_values(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *,bool);
bool marvel_original_game_object_set_link(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
bool marvel_original_game_object_init(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_game_object_reset(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_game_object_uninit(const MarvelOriginalGameObjectLifecycleOps *,const MarvelOriginalGameObjectCall *);
#endif
