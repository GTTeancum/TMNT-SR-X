#ifndef MARVEL_STAGE01_NATIVE_ROOM_CINEMATIC_H
#define MARVEL_STAGE01_NATIVE_ROOM_CINEMATIC_H

#include "cutscene.h"
#include "marvel_scene_identity.h"
#include "cooked_stage01_cinematic_bridge.h"
#include "marvel_stage01_native_cinematic_sections.h"

/* Same source-native actor scheduler route for the authentic room
 * Intro and the other original eager room CutscenePlayers. The product's actual
 * resource selection, native actor factory and source sections must
 * already have completed. No native stock iterator/cast program copy. */
typedef struct MarvelStage01NativeRoomCinematic {
    Scene *scene;
    CutscenePlayer *controller;
    const MarvelSceneIdentityOwner *ids;
    MarvelStage01Id scene_id,controller_id,first_spawn_marker;
    const MarvelStage01NativeCinematicSections *sections;
    size_t native_vo_total; /* exact actual native Level global VO section count */
    MarvelNYCutProgram *program; /* exact selected prepared runtime object */
    const MarvelNYCutOps *inner;
    const MarvelNYCutPlayerOps *outer;
    MarvelNYCutPlayerBridge player;
    void *owner_ctx;
    bool (*explicit_start)(void *,struct MarvelStage01NativeRoomCinematic *);
    void (*retire_storage)(void *,struct MarvelStage01NativeRoomCinematic *);
    bool bound,resolved,retired,failed;
} MarvelStage01NativeRoomCinematic;

/* Arm only before the native original Resolve site, using the actual
 * independently authenticated controller actor and source-selected
 * native sections. Intro gets one true first marker; Crowd no marker
 * and no player spawn substitution. Retain exact source/native arrays. */
bool marvel_stage01_native_room_cinematic_bind(MarvelStage01NativeRoomCinematic *);
bool marvel_stage01_native_room_cinematic_matches(
    const MarvelStage01NativeRoomCinematic *,const CutscenePlayer *,const Scene *);

#endif
