#ifndef MARVEL_STAGE01_BOSS_AUDIO_PARAMETER_BRIDGE_H
#define MARVEL_STAGE01_BOSS_AUDIO_PARAMETER_BRIDGE_H
#include "marvel_stage01_joint_boss_scope.h"
#include "marvel_original_audio_parameter_owner.h"
/* Actual reached source Boss.Reset audio call witness. Source Audio
 * catalog/registry owner still independently authenticates its own live
 * source MAU/MPR ownership and actual voice count. */
bool marvel_stage01_boss_audio_parameter_reached(const void*,const MarvelOriginalAudioParameter*,float);
bool marvel_stage01_boss_audio_parameter_set(void*,const MarvelStage01BossEagerRuntime*,const char*,float);
#endif
