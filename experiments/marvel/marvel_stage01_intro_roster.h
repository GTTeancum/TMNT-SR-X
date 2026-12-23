#ifndef MARVEL_STAGE01_INTRO_ROSTER_H
#define MARVEL_STAGE01_INTRO_ROSTER_H

#include "marvel_stage01_selected_template_provider.h"
#include "marvel_stage01_native_intro_casts.h"
#include "player.h"

/* Real retained PlayerManager.Players list and actual native actor's
 * typed PlayerInfo links. This owner shares High's selected fixed roster,
 * not a catalog/default/recommended character or native controller slot. */
typedef struct MarvelStage01IntroRoster {
    void *ctx;
    Scene *room;
    MarvelStage01Id room_id;
    const MarvelSceneIdentityOwner *ids;
    const MarvelSceneParticipants *participants;
    const MarvelStage01SelectedTemplateOwner *selected;
    size_t (*player_count)(void *);
    bool (*player_at)(void *,size_t,MarvelStage01Id *);
    bool (*player_id)(void *,MarvelStage01Id,int32_t *);
    bool (*active_scene)(void *,MarvelStage01Id *);

    /* Actual reached source virtual/field observations on same body.
     * Native stock state IDs or a guessed HP are not the source values. */
    bool (*read_active)(void *,MarvelStage01Id,const Player *,bool *);
    bool (*read_source_inactive)(void *,MarvelStage01Id,const Player *,bool *);
    bool (*read_player_info)(void *,MarvelStage01Id,const Player *,MarvelStage01Id *);
    bool (*read_current_hero_index)(void *,MarvelStage01Id,unsigned *);
    bool (*read_player_index)(void *,MarvelStage01Id,const Player *,unsigned *);
    bool (*read_hp)(void *,MarvelStage01Id,const Player *,int32_t *);
    bool (*read_dead)(void *,MarvelStage01Id,const Player *,bool *);
    bool (*read_ready_for_lock)(void *,MarvelStage01Id,const Player *,bool *);
} MarvelStage01IntroRoster;

/* Fits the matching MarvelStage01IntroCastOwner providers; actual list
 * lookup and selected body property gates are separate. */
bool marvel_stage01_intro_find_player_info(void *,uint8_t,MarvelStage01Id *);
bool marvel_stage01_intro_read_player_flag(void *,MarvelStage01Id,MarvelScenePlayerProperty,bool *);
bool marvel_stage01_intro_player_can_do(void *,MarvelStage01Id,bool *);

/* Fits the actual CutscenePlayer outer SceneReady service; roster-ready
 * seat without a spawned actor still counts. No player creation/hardcoded
 * ready result, and no CurrentHeroIndex guessing. */
bool marvel_stage01_intro_scene_ready(void *,MarvelStage01Id,bool *);

#endif
