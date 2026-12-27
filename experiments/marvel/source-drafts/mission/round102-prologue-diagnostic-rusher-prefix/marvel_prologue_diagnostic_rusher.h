#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_RUSHER_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_RUSHER_H
#include "marvel_product_prologue_character_factory.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelDiagnosticRusher MarvelDiagnosticRusher;
/* Exact reached #7932/#317 nested base source prefix only. This source
   owner cannot publish a complete GameObjectData or native scene row. */
typedef enum MarvelDiagnosticRusherPhase {
 RDR_ALLOCATE=1,RDR_DERIVED_CTOR,RDR_ENEMY_BASE_CTOR,RDR_INHERITED_CTOR,
 RDR_GAMEOBJECT_READ,RDR_ANIMATION_COLOR,RDR_ANIMATION_SET,
 RDR_ANIMATED_REMAINDER,RDR_ACTOR_READ,RDR_CHARACTER_READ_UNAVAILABLE
} MarvelDiagnosticRusherPhase;
typedef enum MarvelDiagnosticRusherPart {
 RDR_RIDER_GUID_LIST=1,RDR_LANES_LIST,RDR_CLOSE_ID,RDR_RUSH_ID,
 RDR_EXPLODE_ID,RDR_COUNTER_ID,RDR_CREATOR_ID,RDR_LOOP_SOUND,RDR_EXPLODE_SOUND
} MarvelDiagnosticRusherPart;
typedef struct {void*items;size_t count,capacity;} MarvelDiagnosticRusherList;
typedef struct {MarvelCookedGuid id[3];const void*resolved;int index;bool melee;} MarvelDiagnosticRusherAttackId;
typedef struct {MarvelCookedBytes id;const void*resolved;int index;} MarvelDiagnosticRusherSoundId;
typedef struct MarvelDiagnosticRusherOps {
 void*ctx;
 bool(*owns)(void*,const MarvelDiagnosticRusher*,MarvelDiagnosticRusherPhase);
 bool(*retain_native)(void*,MarvelDiagnosticRusher*,uint64_t);
 bool(*owns_native)(void*,const MarvelDiagnosticRusher*,uint64_t);
 bool(*retain_part)(void*,MarvelDiagnosticRusher*,MarvelDiagnosticRusherPart,const void*,uint64_t*);
 bool(*owns_part)(void*,const MarvelDiagnosticRusher*,MarvelDiagnosticRusherPart,const void*,uint64_t);
 /* Genuine full original Enemy #7465->NPC->Character->Actor2d->
    AnimatedGameObject->GameObject2d base, including original Animator
    ctor and callbacks. Not stock EnemyInit, no synthetic base receipt. */
 bool(*construct_enemy_base)(void*,MarvelDiagnosticRusher*);
 bool(*owns_enemy_base)(void*,const MarvelDiagnosticRusher*);
 bool(*inherited_ctor_setter)(void*,MarvelDiagnosticRusher*,unsigned,bool,float);
 bool(*read_gameobject_base)(void*,MarvelDiagnosticRusher*);
 bool(*source_animator)(void*,const MarvelDiagnosticRusher*,const Animator**,uint64_t*);
 bool(*animation_color)(void*,MarvelDiagnosticRusher*,const MarvelCookedRoleField*);
 /* #17740 actual first nonnull Animator getter then distinct second
    Animator getter prior to SetAnimationSetPath. source_animator above
    is ownership verification, not a substitute for these visits. */
 bool(*read_animation_set_animator)(void*,MarvelDiagnosticRusher*,unsigned,const Animator**,uint64_t*);
 bool(*read_audio_message_enabled)(void*,const MarvelDiagnosticRusher*,bool*);
 bool(*set_audio_message_enabled)(void*,MarvelDiagnosticRusher*,bool);
 bool(*store_animation_path)(void*,MarvelDiagnosticRusher*,MarvelCookedBytes);
 /* #16843 LoadAnimationData(false), actual source typed owner and
    physical native AnimSet/texture lease. Not an Init/Attack lookup. */
 bool(*load_animation_data)(void*,MarvelDiagnosticRusher*,MarvelCookedBytes,bool,const void**,const AnimSet**,uint64_t*);
 bool(*owns_animation_data)(void*,const MarvelDiagnosticRusher*,const void*,const AnimSet*,uint64_t);
 bool(*set_animation_data)(void*,MarvelDiagnosticRusher*,const void*,const AnimSet*,bool);
 bool(*read_editor_mode)(void*,const MarvelDiagnosticRusher*,bool*);
 bool(*read_animated_field)(void*,MarvelDiagnosticRusher*,size_t,const MarvelCookedRoleField*);
 bool(*read_actor_field)(void*,MarvelDiagnosticRusher*,size_t,const MarvelCookedRoleField*);
 void(*blocked)(void*,MarvelDiagnosticRusher*,MarvelDiagnosticRusherPhase);
} MarvelDiagnosticRusherOps;
struct MarvelDiagnosticRusher {
 Enemy native; /* same native Enemy/Character first-member carrier, not stock Init */
 MarvelProductPrologueLayer*layer;MarvelProloguePhysicalData*data;
 const MarvelStage01TypedActor*typed;const MarvelDiagnosticRusherOps*ops;
 MarvelDiagnosticRusherPhase phase,blocked_phase;
 uint64_t part_ids[RDR_EXPLODE_SOUND+1];const void*part_ptr[RDR_EXPLODE_SOUND+1];
 unsigned parts,inherited_visits,animated_reads,actor_reads,animation_set_getters;
 bool allocated,derived_ctor_done,base_ctor_done,base_read_done,animation_loaded,animation_set_done,failed;
 bool delay_present,can_rusher_attack,rush_ignore_token,show_warning,can_get_up;
 float delay_override,cooldown_factor,sliding_radius,sliding_deceleration,start_offset,attack_delay,extra_speed_max;
 Vec3 dust_offset,rider_offset;
 int rider_drop_max;
 float rider_hspeed,rider_vspeed,cooldown_range[2],bounds_y[2],close_width,close_depth[2],close_cooldown[3],counter_cooldown[3],hidden_warning_delay;
 MarvelCookedBytes rider_path,animation_path;
 MarvelDiagnosticRusherList rider_guids,rush_lanes;
 MarvelDiagnosticRusherAttackId close_id,rush_id,explode_id,counter_id,creator_id;
 MarvelDiagnosticRusherSoundId loop_sound,explode_sound;
 const Animator*animator;uint64_t animator_identity;
 const void*animation_data;const AnimSet*native_animation;uint64_t animation_lease;
};
/* Actual row10 raw accepted tail SHA + exact original reader replay,
   validates all 244 typed field records, not an asset/class owner. */
bool marvel_prologue_diagnostic_rusher_row(const MarvelStage01TypedCatalog*,const MarvelStage01TypedActor*);
/* Deliberately never returns complete Read/append: even with genuine
   preceding providers, currently stops at original Character reader. */
bool marvel_prologue_diagnostic_rusher_prefix(MarvelDiagnosticRusher**,MarvelProductPrologueLayer*,MarvelProloguePhysicalData*,const MarvelDiagnosticRusherOps*);
#endif
#endif
