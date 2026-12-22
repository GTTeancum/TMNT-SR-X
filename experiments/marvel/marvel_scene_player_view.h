#ifndef MARVEL_SCENE_PLAYER_VIEW_H
#define MARVEL_SCENE_PLAYER_VIEW_H
#include "marvel_scene_identity.h"

typedef struct MarvelScenePlayerView {
    const MarvelSceneParticipants *seats;
    const MarvelSceneIdentityOwner *identity;
    void *ctx;
    MarvelSceneReadPlayerFlag read_player_flag;
    bool selected_marvel_profile;
} MarvelScenePlayerView;

/* Only for existing seat-count/presentation paths. Do not use this
 * projection for all-body homing, collision or focus/pause iteration.
 * This bounded owner must keep the view, Scene, roster, identity owner
 * and all admitted candidate bodies retained through publication. A
 * structural roster change around either lookup or invalidated native
 * body membership/eligibility fails without replacing the array. No
 * replay, fresh global-focus proof, or epoch/thread guarantee.
 * Flag reads remain live, not a snapshot of activity or health. */
bool marvel_scene_publish_seat_view(Scene *,const MarvelScenePlayerView *);
/* Read the current selected Scene's participant-key count for Player.PostTick.
 * The caller supplies the actual active Scene and its live product owner.
 * No body/activity filters or fallback to native Scene.players. */
bool marvel_scene_read_participant_count(const Scene *active_scene,
                                         const MarvelScenePlayerView *, uint32_t *);
/* The explicit all-body path is never filtered to the representative.
 * Call at the existing native consumer and then apply its own filters. */
bool marvel_scene_borrow_body(const MarvelScenePlayerView *,unsigned,SceneObject **,MarvelSceneBinding *);
#endif
