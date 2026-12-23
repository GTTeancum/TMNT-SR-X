#ifndef MARVEL_STAGE01_PRODUCT_CINEMATIC_OWNER_H
#define MARVEL_STAGE01_PRODUCT_CINEMATIC_OWNER_H
#include "marvel_stage01_product_cast_owner.h"
#include "marvel_stage01_cinematic_message_bus.h"
#include "marvel_stage01_native_cinematic_writer.h"
#include "marvel_stage01_native_cinematic_effects.h"

typedef struct MarvelStage01ProductCinematicActor {
    MarvelStage01NativeRoomCinematic driver;
    MarvelStage01IntroCastOwner casts;
    MarvelStage01NativeCinematicEffects effects;
    MarvelNYCutOps inner;
    MarvelNYCutPlayerOps outer;
    bool has_focus,activation_by_visibility,step_playing,force_sync;
    bool original_base_reset,retired;
    /* Actual non-animated GameObject2d source constructor state retained
     * here; source hit-event dictionary initially empty. Real other source
     * producers must register their effects before Tick, never infer hits. */
    size_t hit_event_count;
    float handoff_timer;
} MarvelStage01ProductCinematicActor;
typedef struct MarvelStage01ProductCinematicSourceOps {
    void *ctx;
    /* Genuine local original context/authority/settings. The returned
     * actor property CanSendCutsceneLock is not used as a fabricated
     * global flag; actual source controller value retained separately. */
    bool (*read_mode)(void *,MarvelStage01Id,MarvelStage01CinematicLiveMode *);
    bool (*read_audio_initialized)(void *,bool *);
    /* Exact real AudioManager source identity and retained native driver.
     * No SoundSettings row index, fake duration, silence or stock bank. */
    bool (*owns_audio_manager)(void *);
    bool (*sound_is_looped)(void *,MarvelCookedBytes,bool *);
    bool (*sound_index)(void *,MarvelCookedBytes,int32_t *);
    bool (*play_sound_id)(void *,MarvelCookedBytes,int32_t);
    bool (*play_loop_index)(void *,int32_t);
    bool (*sound_is_playing)(void *,MarvelCookedBytes,bool *);
    bool (*play_music_id)(void *,MarvelCookedBytes,bool,bool,float);
    bool (*music_is_playing)(void *,bool *);
    bool (*stop_music)(void *,float);
    bool (*play_sound_index)(void *,int32_t,int32_t);
    bool (*sound_index_playing)(void *,int32_t,bool *);
    const MarvelStage01VOOps *vo;
    MarvelStage01VOCharacter *vo_characters;size_t vo_character_capacity;
    int32_t *vo_sounds;size_t vo_sound_capacity;
    /* Reached exact original base Reset/Tick remaining nonrepresented
     * source ParisObject/priority/link/hit/handoff fields. The local
     * first room native object flags and actual Scene invalidate are
     * supplied directly by this owner; this callback owns real external
     * component visits only, no extra full GameObject2d.Reset/Tick. */
    bool (*reset_base_components)(void *,MarvelStage01ProductCinematicActor *);
    bool (*tick_hit_event)(void *,MarvelStage01ProductCinematicActor *,size_t,float);
    bool (*visit_handoff)(void *,MarvelStage01ProductCinematicActor *,float);
    bool (*spawn_players)(void *,MarvelStage01Id,const float[3],bool,bool);
} MarvelStage01ProductCinematicSourceOps;
typedef struct MarvelStage01ProductCinematicOwner {
    MarvelStage01RoomOwner *room;
    const MarvelStage01CinematicWriter *writer;
    MarvelNYCutProgram *programs;size_t program_count;
    MarvelStage01ProductCastOwner *cast_owner;
    MarvelStage01CinematicBus *bus;
    MarvelStage01NativeCameraEffects *camera;
    const MarvelStage01ProductCinematicSourceOps *source;
    MarvelStage01CinematicProductOps product;
    MarvelStage01ProductCinematicActor *actors;size_t actor_capacity,count;
    MarvelStage01IntroNativeCastRecord *cast_records;size_t cast_capacity;
    size_t native_vo_total;
    uint64_t *cast_serial;
    bool bound,failed;
} MarvelStage01ProductCinematicOwner;
/* Called Mission prepare_typed_actors at actual factory join completion.
 * No original Resolve/Reset/Tick; per-source Init visits remain with Mission. */
bool marvel_stage01_product_cinematics_prepare(MarvelStage01ProductCinematicOwner *);
bool marvel_stage01_product_cinematics_verify(const MarvelStage01ProductCinematicOwner *,bool reset_ready);
#endif
