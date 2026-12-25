#ifndef MARVEL_ORIGINAL_BOOT_AUDIO_MESSAGES_H
#define MARVEL_ORIGINAL_BOOT_AUDIO_MESSAGES_H
#include "marvel_original_product_audio.h"
/* Real source global prelevel MessageSystem audio lanes. No synthetic
 * Scene actors, exact original source link order and global tail. */
enum {MARVEL_GLOBAL_AUDIO_LINK_CAPACITY=128};
typedef struct {const void*object;uint64_t identity;unsigned id;bool game_object;} MarvelOriginalGlobalAudioLink;
typedef struct {
 void *ctx;
 bool (*owns_actual_message_system)(void*,uint64_t);
 bool (*owns_actual_link_visit)(void*,const MarvelOriginalGlobalAudioLink*,bool);
 bool (*owns_actual_source_message)(void*,const MarvelOriginalAudioSourceMessage*);
 bool (*read_actual_link_state)(void*,const MarvelOriginalGlobalAudioLink*,bool*,bool*);
 bool (*source_should_process)(void*,const MarvelOriginalGlobalAudioLink*,const MarvelOriginalAudioSourceMessage*,bool*);
 bool (*source_process)(void*,const MarvelOriginalGlobalAudioLink*,const MarvelOriginalAudioSourceMessage*);
 bool (*owns_actual_context_tail)(void*,const MarvelStage01NativeBootRuntime*,const MarvelStage01NativeBootContextInfo*);
 bool (*owns_actual_multidash_tail)(void*,uint64_t);
 bool (*owns_actual_gameinfo_tail)(void*,uint64_t);
 bool (*owns_actual_achievement_tail)(void*,uint64_t);
} MarvelOriginalBootAudioMessageOps;
typedef struct {
 MarvelProductGlobalServices *globals;MarvelStage01NativeBootRuntime *boot;
 MarvelOriginalBootAudioMessageOps ops;MarvelOriginalGlobalAudioLink rows[MARVEL_GLOBAL_AUDIO_LINK_CAPACITY];
 size_t count,visits,deliveries,context_tail,multidash_tail,gameinfo_tail,achievement_tail;
 uint64_t source_identity;bool prepared,dispatching,failed;
} MarvelOriginalBootAudioMessages;
bool marvel_original_boot_audio_messages_prepare(MarvelOriginalBootAudioMessages*,MarvelProductGlobalServices*,MarvelStage01NativeBootRuntime*,uint64_t,MarvelOriginalBootAudioMessageOps);
bool marvel_original_boot_audio_message_link(MarvelOriginalBootAudioMessages*,const MarvelOriginalGlobalAudioLink*);
bool marvel_original_boot_audio_message_unlink(MarvelOriginalBootAudioMessages*,const MarvelOriginalGlobalAudioLink*);
bool marvel_original_boot_send_audio_message(void*,const MarvelOriginalAudioSourceMessage*);
#endif
