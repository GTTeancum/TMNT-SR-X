#ifndef MARVEL_LOCAL_PLAYER_INPUT_IDENTITY_H
#define MARVEL_LOCAL_PLAYER_INPUT_IDENTITY_H

#include "marvel_scene_identity.h"
#include "marvel_gameplay_controller_refs.h"

typedef struct {
    MarvelSceneIdentity actor;       /* the exact original observed Player */
    MarvelSceneIdentity participant; /* that Player's backing PlayerInfo */
    uint32_t selected_index;         /* this participant's actual CurrentHeroIndex */
    MarvelGameplayController backing_controller; /* from that PlayerInfo */
    MarvelGameplayController sampled_controller; /* actual effective input issuer */
} MarvelLocalPlayerInputWitness;

/* This is the genuine Scene's bounded participant table, already
 * populated by its owner. No repair, first-body fallback, or seating. */
static inline bool marvel_local_input_member_matches(
    const MarvelSceneParticipants *participants, MarvelSceneIdentity participant,
    unsigned index, MarvelSceneIdentity actor)
{
    if (!participants || participants->count > MARVEL_SCENE_SEATS ||
        index >= MARVEL_SCENE_HEROES_PER_SEAT)
        return false;
    for (unsigned i = 0; i < participants->count; ++i)
        if (participants->seats[i].count > MARVEL_SCENE_HEROES_PER_SEAT)
            return false;

    MarvelSceneBinding reverse;
    return marvel_scene_actor_at(participants, participant, index) == actor &&
           marvel_scene_actor_binding(participants, actor, &reverse) &&
           reverse.participant == participant && reverse.hero_index == index;
}

/* Identity join for one already-admitted local current-body input visit.
 * Use the same actual active room/table/identity namespace and its genuine
 * retained fixed binding. The accepted input and both controller facts
 * are for that actual visit; neither seat index nor pad/raw Active is
 * evidence of these facts. Caller maintains original current-room and
 * selected/controller admission through the lifetime visit and consumer,
 * plus the resolved body's borrow until its original use. Disjoint out is
 * written only on a positive match. No original action admission, HP/HUD
 * or input getter, actor selection/provider, frame write, or level gate. */
static inline bool marvel_local_player_input_identity(
    const Scene *active, const MarvelSceneParticipants *participants,
    const MarvelSceneIdentityOwner *identity_owner,
    const MarvelFixedHeroBinding *fixed, MarvelLocalPlayerInputWitness actual,
    SceneObject **out)
{
    if (!out || !active || !identity_owner || identity_owner->scene != active ||
        !fixed || !actual.actor || actual.actor != fixed->actor ||
        !actual.participant || actual.participant != fixed->own.seat ||
        actual.selected_index != fixed->own.index ||
        actual.selected_index >= MARVEL_SCENE_HEROES_PER_SEAT ||
        !actual.backing_controller.value ||
        actual.sampled_controller.value != actual.backing_controller.value)
        return false;

    SceneObject *body;
    if (!marvel_local_input_member_matches(participants, actual.participant,
                                           actual.selected_index, actual.actor) ||
        !marvel_scene_identity_resolve(identity_owner, actual.actor, &body) ||
        body->kind != OBJ_PLAYER ||
        !marvel_local_input_member_matches(participants, actual.participant,
                                           actual.selected_index, actual.actor))
        return false;

    *out = body;
    return true;
}

#endif
