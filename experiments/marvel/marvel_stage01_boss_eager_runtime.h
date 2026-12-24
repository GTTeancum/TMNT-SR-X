#ifndef MARVEL_STAGE01_BOSS_EAGER_RUNTIME_H
#define MARVEL_STAGE01_BOSS_EAGER_RUNTIME_H
#include "marvel_stage01_eager_session.h"
typedef struct {
    void*ctx;
    bool (*owns_actual_source_rng)(void*,const Scene*);
    bool (*read_original_authority)(void*,const MarvelStage01LiveCharacter*,bool*);
    bool (*read_actual_player_count)(void*,size_t*);
    bool (*set_original_active)(void*,SceneObject*,bool);
    /* Actual source AudioManagerBase.SetGlobalParameter("BossEnraged",0).
     * Must not silently return success without the real audio owner. */
    bool (*set_original_audio_parameter)(void*,const char*,float);
} MarvelStage01BossEagerOps;
typedef struct {
    MarvelStage01EagerSession*session;
    const MarvelStage01BossEagerOps*ops;
    MarvelStage01SubtypeActor*source;
    MarvelSceneIdentity member;
    MarvelStage01EnemyAttackSetting enraged;
    const MarvelRetainedAnimAsset*beam_asset;
    MarvelRetainedAnimView beam_view;
    Animator beam;
    const MarvelStage01TypedGroup*current_summons;
    size_t active_summons,proximity_players,summon_options,temp_objects,summon_index;
    int32_t summons_max_count;
    float proximity_activate,proximity_clear,summon_hp_ratio,summon_cooldown;
    uint64_t reset_visits,audio_write_visits;
    bool audio_write_in_flight,audio_written;
    bool found_proximity_action,proximity_reaction_ready,reposition_hop,summon_once_completed,
       send_update_boss_hp,should_trigger_enraged,replicate_max_hp,replicate_hop,force_update_network,
       should_play_ko_vo,sent_completion_request,enraged_init,outro_init,beam_init,reset,failed;
} MarvelStage01BossEagerRuntime;
/* Called at real native concrete subtype Init/Reset visits. Boss group
 * pool construction remains the independent actual instanced owner:
 * 100 real detached source allocations across six exact templates. */
bool marvel_stage01_boss_eager_prepare(MarvelStage01BossEagerRuntime*,MarvelStage01EagerSession*,const MarvelStage01BossEagerOps*);
bool marvel_stage01_boss_eager_visit(void*,MarvelStage01SubtypeActor*,MarvelStage01SubtypeVisit,float);
#endif
