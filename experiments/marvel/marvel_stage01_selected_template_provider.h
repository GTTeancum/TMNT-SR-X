#ifndef MARVEL_STAGE01_SELECTED_TEMPLATE_PROVIDER_H
#define MARVEL_STAGE01_SELECTED_TEMPLATE_PROVIDER_H

#include "marvel_spawn_owner.h"
#include "cooked_scene_read.h"

/* Actual retained GamePlayerInfo record and fixed HeroInfo list. These
 * are source identities, not controller ports, catalog enumerations,
 * StageData recommendations or default character names. */
typedef struct MarvelStage01RosterShape {
    MarvelSceneIdentity participant;
    size_t hero_count;
    unsigned hero_limit;
} MarvelStage01RosterShape;

typedef struct MarvelStage01RosterSlot {
    MarvelSceneIdentity participant, hero_info;
    int32_t character_index, palette_index;
    bool slot_used;
} MarvelStage01RosterSlot;

typedef struct MarvelStage01SelectedCharacter {
    MarvelSceneIdentity hero_info, character_info;
    int32_t character_index;
    MarvelCookedBytes actor_template; // exactly CharacterInfo.ActorTemplate
} MarvelStage01SelectedCharacter;

typedef struct MarvelStage01EarlierSpawnView {
    MarvelSceneIdentity scene, participant;
    bool scene_initialized, joining_network, spawner_enabled, local;
    unsigned hero_limit;
} MarvelStage01EarlierSpawnView;

typedef struct MarvelStage01SelectedTemplateOwner {
    void *ctx;
    /* Original current receiving Scene and PlayerInfo gates, independent
     * of body's presence or stock Scene.players. */
    bool (*read_earlier_spawn_view)(void *, MarvelSceneIdentity scene,
                                     MarvelSceneIdentity participant,
                                     MarvelStage01EarlierSpawnView *);
    bool (*read_roster_shape)(void *, MarvelSceneIdentity, MarvelStage01RosterShape *);
    bool (*read_fixed_hero)(void *, MarvelSceneIdentity, size_t, MarvelStage01RosterSlot *);
    /* Actual HeroInfo.CharacterInfo getter on this retained fixed record.
     * True with zero character_info is genuine null, never unsupported. */
    bool (*read_fixed_character_info)(void *, const MarvelStage01RosterSlot *,
                                       MarvelStage01SelectedCharacter *);
    /* Actual authored GameSettings.PlayerDefaultActorTemplate. Only
     * reachable beyond the real Heroes list, not on invalid in-range row. */
    bool (*read_default_template)(void *, MarvelCookedBytes *);
    /* Resolve exact typed template path to retained product template
     * identity without adding any new catalog or fallback. A failed
     * dependency lease is unavailable, not an empty template string. */
    bool (*resolve_template_identity)(void *, MarvelSceneIdentity character_info,
        MarvelCookedBytes original_key, bool beyond_list_default, MarvelSceneIdentity *);
    /* Product owner verifies the same genuine PlayerInfo and real Heroes
     * list retained across the synchronous typed getter visits.
     * Never use a persistent cached four-seat/controller index. */
    bool (*retains_roster)(void *, const MarvelStage01RosterShape *);
} MarvelStage01SelectedTemplateOwner;

/* Fits MarvelStage01PlacementOps.earlier_outer_gates after providing
 * a genuine live native source view. This is scoped to local Stage01
 * two-hero admission; unsupported modes don't become a normal refusal.
 * Force bypasses the spawner-enabled check alone, not initialized,
 * joining, template, participant membership or CanCurrentlySpawn. */
static inline MarvelSpawnOuterResult marvel_stage01_selected_earlier_gates(
    void *ctx, MarvelSceneIdentity scene, MarvelSceneIdentity participant,
    bool at_spawn_point, bool force)
{
    (void)at_spawn_point;
    const MarvelStage01SelectedTemplateOwner *o=ctx;
    MarvelStage01EarlierSpawnView v={0};
    if (!o || !scene || !participant || !o->read_earlier_spawn_view ||
        !o->read_earlier_spawn_view(o->ctx,scene,participant,&v) ||
        v.scene!=scene || v.participant!=participant)
        return MARVEL_SPAWN_OUTER_UNAVAILABLE;
    if (!v.scene_initialized || v.joining_network || (!v.spawner_enabled && !force))
        return MARVEL_SPAWN_OUTER_REJECTED;
    if (!v.local || v.hero_limit!=MARVEL_SCENE_HEROES_PER_SEAT)
        return MARVEL_SPAWN_OUTER_UNAVAILABLE;
    return MARVEL_SPAWN_OUTER_READY;
}

static inline bool marvel_stage01_read_retained_hero_slot(
    const MarvelStage01SelectedTemplateOwner *o,
    const MarvelStage01RosterShape *roster, size_t fixed, MarvelStage01RosterSlot *out)
{
    MarvelStage01RosterSlot slot={0};
    if (!o || !roster || !out || fixed>=roster->hero_count ||
        !o->read_fixed_hero || !o->retains_roster ||
        !o->read_fixed_hero(o->ctx,roster->participant,fixed,&slot) ||
        !slot.hero_info || slot.participant!=roster->participant ||
        !o->retains_roster(o->ctx,roster))
        return false;
    *out=slot;
    return true;
}

/* Original GamePlayerInfo.GetActorTemplate on real selected roster list:
 * readiness first (slot_used and nonnegative indices), then fixed record
 * CharacterInfo for in-range, or actual default only beyond list.
 * True+zero denotes original empty result. False is unavailable input,
 * not an authorization to use the recommended hero or retry spawn.
 * Retain actual typed source records through these synchronous visits.
 * No source data/asset load or participant selection occurs here. */
static inline bool marvel_stage01_selected_template_identity(void *ctx,
    MarvelSceneIdentity participant, unsigned fixed, MarvelSceneIdentity *out)
{
    const MarvelStage01SelectedTemplateOwner *o=ctx;
    MarvelStage01RosterShape roster={0};
    if (!o || !participant || !out || !o->read_roster_shape ||
        !o->retains_roster || !o->read_roster_shape(o->ctx,participant,&roster) ||
        roster.participant!=participant || !o->retains_roster(o->ctx,&roster))
        return false;

    size_t ready=0;
    for (size_t i=0;i<roster.hero_count;++i) {
        MarvelStage01RosterSlot slot;
        if (!marvel_stage01_read_retained_hero_slot(o,&roster,i,&slot))
            return false;
        if (slot.slot_used && slot.character_index>=0 && slot.palette_index>=0)
            ++ready;
    }
    if (ready<roster.hero_limit) {
        *out=0;
        return true;
    }

    MarvelCookedBytes path={0};
    MarvelSceneIdentity character=0;
    const bool beyond=fixed>=roster.hero_count;
    if (beyond) {
        if (!o->read_default_template || !o->read_default_template(o->ctx,&path) ||
            !o->retains_roster(o->ctx,&roster))
            return false;
    } else {
        MarvelStage01RosterSlot slot;
        MarvelStage01SelectedCharacter selected={0};
        if (!marvel_stage01_read_retained_hero_slot(o,&roster,fixed,&slot) ||
            !o->read_fixed_character_info ||
            !o->read_fixed_character_info(o->ctx,&slot,&selected) ||
            selected.hero_info!=slot.hero_info ||
            selected.character_index!=slot.character_index ||
            !o->retains_roster(o->ctx,&roster))
            return false;
        character=selected.character_info;
        if (!character) {
            *out=0;
            return true;
        }
        path=selected.actor_template;
    }
    if (!path.size) {
        *out=0;
        return true;
    }
    MarvelSceneIdentity template_id=0;
    if (!path.data || !o->resolve_template_identity ||
        !o->resolve_template_identity(o->ctx,character,path,beyond,&template_id) ||
        !template_id || !o->retains_roster(o->ctx,&roster))
        return false;
    *out=template_id;
    return true;
}
#endif
