#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_ENEMY_CTOR_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_ENEMY_CTOR_H
#include "marvel_product_settings_ctor.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "tintedflash.h"
typedef struct MarvelDiagnosticRusher MarvelDiagnosticRusher;
typedef struct MarvelDiagnosticEnemyCtor MarvelDiagnosticEnemyCtor;
typedef enum MarvelDiagnosticEnemyCtorPhase {
 MDEC_PREFIX=1,MDEC_FIRST_SETTINGS,MDEC_ARMOR_ARRAY,MDEC_ARMOR_OBJECT,
 MDEC_REINFORCED_SETTINGS,MDEC_REINFORCED_ARRAY,MDEC_REINFORCED_OBJECT,
 MDEC_BREAK_SETTINGS,MDEC_BREAK_ARRAY,MDEC_BREAK_OBJECT,
 MDEC_BURN_SETTINGS,MDEC_BURN_ARRAY,MDEC_BURN_OBJECT,MDEC_REMAINDER_UNAVAILABLE
} MarvelDiagnosticEnemyCtorPhase;
typedef enum MarvelDiagnosticEnemyCtorPart {
 MDEC_SPAWN_SEQUENCE_ID=1,MDEC_SPAWN_SEQUENCE_FSM,MDEC_FSM_STATES,
 MDEC_STRAFE_HISTORY,MDEC_ATTACK_CHOICES,
 MDEC_ARMOR_COLORS,MDEC_ARMOR_FLASH,MDEC_REINFORCED_COLORS,MDEC_REINFORCED_FLASH,
 MDEC_BREAK_COLORS,MDEC_BREAK_FLASH,MDEC_BURN_COLORS,MDEC_BURN_FLASH
} MarvelDiagnosticEnemyCtorPart;
/* CLR-reference-shaped embedded port backing. Each reference is retained
 * separately by real source allocation owner, not inferred by its address. */
typedef struct {void*rows;size_t count,capacity;} MarvelDiagnosticEnemyCollection;
typedef struct {MarvelCookedGuid id;const void*resolved;int index;} MarvelDiagnosticEnemySequenceId;
typedef struct {int current,next,previous;MarvelDiagnosticEnemyCollection states;const MarvelDiagnosticEnemyCollection*state_dictionary;} MarvelDiagnosticEnemySequenceFsm;
typedef struct {uint8_t(*colors)[4];unsigned count;FlashAnim*animation;} MarvelDiagnosticEnemyFlash;
typedef struct MarvelDiagnosticEnemyCtorOps {
 void*ctx;
 bool(*owns)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticEnemyCtor*,MarvelDiagnosticEnemyCtorPhase);
 bool(*retain_part)(void*,const MarvelDiagnosticRusher*,MarvelDiagnosticEnemyCtor*,MarvelDiagnosticEnemyCtorPart,const void*,size_t,uint64_t*);
 bool(*owns_part)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticEnemyCtor*,MarvelDiagnosticEnemyCtorPart,const void*,size_t,uint64_t);
 /* Actual separate original GameSettings.get_Singleton #3647 occurrence.
    Property read then uses same published typed GameSettings/cache backing.
    Not a supplied value, fake singleton or a late raw source reparse. */
 bool(*read_settings_singleton)(void*,const MarvelDiagnosticRusher*,const MarvelDiagnosticEnemyCtor*,MarvelEnemyCtorSettingVisit,const MarvelProductSettingsCtor**,const void**,uint64_t*);
} MarvelDiagnosticEnemyCtorOps;
struct MarvelDiagnosticEnemyCtor {
 const MarvelDiagnosticEnemyCtorOps*ops;
 MarvelDiagnosticEnemyCtorPhase phase,blocked_phase;
 MarvelEnemyCtorSettingVisit blocked_getter;
 uint64_t ids[MDEC_BURN_FLASH+1];const void*parts[MDEC_BURN_FLASH+1];size_t sizes[MDEC_BURN_FLASH+1];
 unsigned part_count,settings_reads,flash_count;
 float seek_failure_timeout,range_dir[3],dive_start[3];
 int hurt_return,move_next;
 MarvelDiagnosticEnemySequenceId spawn_id;
 MarvelDiagnosticEnemySequenceFsm spawn_fsm;
 MarvelDiagnosticEnemyCollection strafe_history,attack_choices;
 const MarvelDiagnosticEnemySequenceId*stored_spawn_id;
 const MarvelDiagnosticEnemySequenceFsm*stored_spawn_fsm;
 const MarvelDiagnosticEnemyCollection*stored_strafe_history,*stored_attack_choices;
 const MarvelProductSettingsCtor*settings_owner;const void*settings_object;uint64_t settings_identity;
 MarvelEnemyCtorSettings flash_inputs;
 MarvelDiagnosticEnemyFlash flash[4];
 const FlashAnim*stored_flash[4];
 bool prefix_complete,failed;
};
/* Exact reached original Enemy #7465 prefix through four original flash
 * field stores if all true source owners supplied. Never completes Enemy
 * constructor or publishes GameObjectData/Animator/Init or native append.
 * New explicit source remainder provider needed before NPC base call. */
bool marvel_prologue_diagnostic_enemy_ctor_prefix(MarvelDiagnosticRusher*,MarvelDiagnosticEnemyCtor*,const MarvelDiagnosticEnemyCtorOps*);
#endif
#endif
