#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_ENEMY_ROOT_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_ENEMY_ROOT_H
#include "marvel_prologue_process_scene_root.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Concrete original row10 diagnostic process owner. No Scene, cache,
 * settings singleton, Stage, physical source input or prior row fabricated.
 * Bind only actual existing process scene reader after row9 enable,
 * before actual reader.emit; no read issued by this registration. */
typedef struct MarvelPrologueDiagnosticEnemyRoot {
 MarvelPrologueProcessSceneRoot*scene_root;
 const MarvelProductSettingsCtor*settings;
 MarvelDiagnosticRusherOps rusher_ops;
 MarvelDiagnosticEnemyCtorOps enemy_ops;
 MarvelDiagnosticRusher*native;
 uint64_t native_incarnation;
 const void*derived[RDR_EXPLODE_SOUND+1],*enemy[MDEC_GRUDGE_FLOAT_VALUES+1];
 uint64_t derived_id[RDR_EXPLODE_SOUND+1],enemy_id[MDEC_GRUDGE_FLOAT_VALUES+1];
 size_t enemy_size[MDEC_GRUDGE_FLOAT_VALUES+1];
 unsigned derived_count,enemy_count,singleton_visits,engine_visits;
 MarvelDiagnosticRusherPhase blocked;
 bool prepared,failed;
} MarvelPrologueDiagnosticEnemyRoot;
bool marvel_prologue_diagnostic_enemy_root_bind(MarvelPrologueDiagnosticEnemyRoot*,MarvelPrologueProcessSceneRoot*,const MarvelProductSettingsCtor*);
#endif
#endif
