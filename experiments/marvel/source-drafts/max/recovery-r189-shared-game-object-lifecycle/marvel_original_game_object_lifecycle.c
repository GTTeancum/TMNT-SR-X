#include "marvel_original_game_object_lifecycle.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
bool marvel_original_paris_object_init(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    bool pool;
    return own(o,c,9699) && CALL(o,store_has_focus,c,true) && CALL(o,set_initialized,c,true) &&
        CALL(o,pool_object,c,&pool) && (pool || CALL0(o,add_message_links,c));
}
bool marvel_original_paris_object_reset(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    bool pool;
    return own(o,c,9700) && CALL(o,store_has_focus,c,true) && CALL(o,pool_object,c,&pool) &&
        (!pool || CALL0(o,add_message_links,c));
}
bool marvel_original_paris_object_uninit(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    return own(o,c,9702) && CALL0(o,unlink_all_messages,c) &&
        CALL(o,store_serialized_data,c,0) && CALL(o,set_initialized,c,false);
}
bool marvel_original_paris_object_init_default_property_values(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c,bool arg)
{
    (void)arg; /* #9727 original literal ret; no reflected defaults. */
    return own(o,c,9727);
}
bool marvel_original_game_object_set_link(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c,MarvelOriginalAnimatorRef new_link)
{
    if (!own(o,c,9411)) return false;
    MarvelOriginalAnimatorRef current=0,children=0;
    bool removed;
    if (!CALL(o,link_field,c,&current)) return false;
    if (current!=new_link) {
        if (!CALL(o,link_field,c,&current)) return false;
        if (current) {
            if (!CALL(o,link_field,c,&current) || !current || !CALL(o,linked_children,c,current,&children) || !children ||
                !CALL(o,remove_child,c,children,c->object,&removed)) return false;
        }
        if (!CALL(o,store_link,c,new_link)) return false;
        if (new_link &&
            (!CALL(o,link_field,c,&current) || !current || !CALL(o,linked_children,c,current,&children) || !children ||
             !CALL(o,add_child,c,children,c->object))) return false;
    }
    if (!CALL(o,link_field,c,&current)) return false;
    if (!current) return true;
    MarvelOriginalAnimatorRef left=0,right=0,linked=0;
    /* Original assertion compares actual _link with actual _link.Link
     * (not this with linked.Link). Preserve independent reads and odd
     * source condition; even same-link assignment resets link position. */
    return CALL(o,link_field,c,&left) && CALL(o,link_field,c,&right) && right &&
        CALL(o,linked_link,c,right,&linked) && CALL(o,assert_not_circular_link,c,left!=linked) &&
        CALL0(o,reset_link_position,c);
}
bool marvel_original_game_object_init(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    return own(o,c,9448) && marvel_original_paris_object_init(o,c) &&
        marvel_original_paris_object_init_default_property_values(o,c,false) && CALL(o,set_disposed,c,false);
}
bool marvel_original_game_object_reset(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    if (!own(o,c,9457) || !marvel_original_paris_object_reset(o,c) ||
        !CALL(o,set_activate_by_screen_visibility,c,false)) return false;
    MarvelOriginalAnimatorRef manager=0,priority=0,hits=0,scene=0,collision=0;
    bool editor,member,active=false;
    if (!CALL(o,context_manager,c,&manager) || !manager || !CALL(o,editor_mode,c,manager,&editor)) return false;
    if (editor) {
        if (!CALL(o,set_active,c,true)) return false;
    } else {
        if (!CALL(o,is_member_of_visibility_activation_group,c,&member)) return false;
        if (!member && !CALL(o,start_active,c,&active)) return false;
        if (!CALL(o,set_active,c,active) || !CALL(o,set_activate_by_screen_visibility,c,member)) return false;
    }
    MarvelOriginalAnimatedResetVec3 pos;
    if (!CALL(o,set_horizontal_flipped,c,false) || !CALL(o,set_force_network_sync,c,false) ||
        !marvel_original_game_object_set_link(o,c,0) || !CALL(o,set_link_type,c,0) ||
        !CALL(o,override_render_priority,c,&priority) || !priority || !CALL(o,clear_render_priority,c,priority) ||
        !CALL(o,hits_processed,c,&hits) || !hits || !CALL(o,clear_hits_processed,c,hits) ||
        !CALL(o,store_handoff_timer,c,0.f) || !CALL(o,store_handoff_reason,c,0) ||
        !CALL(o,initial_position,c,&pos) || !CALL(o,set_position,c,pos) || !CALL(o,active_scene,c,&scene)) return false;
    return !scene || (CALL(o,active_scene,c,&scene) && scene && CALL(o,collision_manager,c,scene,&collision) && collision &&
        CALL(o,invalidate_game_object,c,collision,c->object));
}
bool marvel_original_game_object_uninit(const MarvelOriginalGameObjectLifecycleOps *o,const MarvelOriginalGameObjectCall *c)
{
    return own(o,c,9480) && marvel_original_paris_object_uninit(o,c) &&
        CALL(o,set_creator,c,0) && CALL(o,set_disposed,c,true) && marvel_original_game_object_set_link(o,c,0);
}
#undef CALL
#undef CALL0
