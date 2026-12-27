#ifndef MARVEL_PRODUCT_PROLOGUE_DIALOG_NOTICE_H
#define MARVEL_PRODUCT_PROLOGUE_DIALOG_NOTICE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Opt-in source leaf. All object pointers/identities are actual retained
 * source objects supplied by the real registered Prologue provider;
 * no duplicate DialogBubble UI state or actor/model is created here. */
typedef struct {const uint8_t *data; size_t size;} MarvelPrologueDialogString;
typedef struct {
 const void *registry,*source_info,*context,*menu,*dialog,*hud,*text,*portrait;
 uint64_t context_id,ticket,generation;
} MarvelPrologueDialogBinding;
typedef struct {
 unsigned id;
 const void *actual_message,*actual_payload;
 MarvelPrologueDialogString speaker,sound,loc;
 float duration;
} MarvelPrologueDialogNotice;
typedef struct {
 void *ctx;
 /* Actual same loaded/current source ContextInfo, actual original
  * #19835 Init and #19836 Reset, typed control leases and source visit.
  * owns_dispatch must authenticate actual synchronous original bus
  * payload type, current delivery, and actual exact registered context.
  * Missing provider is rejected before base invocation. */
 bool(*owns_binding)(void*,const MarvelPrologueDialogBinding*);
 bool(*owns_dispatch)(void*,const MarvelPrologueDialogBinding*,const MarvelPrologueDialogNotice*);
 bool(*base_menu_process)(void*,const MarvelPrologueDialogBinding*,const MarvelPrologueDialogNotice*);
 bool(*set_speaker)(void*,MarvelPrologueDialogString);
 bool(*set_sound)(void*,MarvelPrologueDialogString);
 bool(*set_marker)(void*,MarvelPrologueDialogString);
 bool(*read_sound)(void*,MarvelPrologueDialogString*);
 bool(*read_old_text_nonnull)(void*,bool*);
 bool(*read_should_show)(void*,bool*);
 bool(*set_should_show)(void*,bool);
 bool(*set_fade_timer)(void*,float);
 bool(*read_text)(void*,const void**); /* actual managed/native source LocID reference */
 bool(*set_old_text)(void*,const void*);
 bool(*read_subtitles_enabled)(void*,bool*);
 bool(*set_hud_visible)(void*,bool);
 bool(*set_text)(void*,MarvelPrologueDialogString);
 bool(*set_clear_on_done)(void*,bool);
 bool(*read_lines_count)(void*,size_t*);
 bool(*set_auto_advance_per_block)(void*,float);
 bool(*portrait_has_animation)(void*,MarvelPrologueDialogString,bool*);
 bool(*portrait_select_animation)(void*,MarvelPrologueDialogString);
 bool(*portrait_set_visible)(void*,bool);
 bool(*find_actual_sfx_index)(void*,MarvelPrologueDialogString,int32_t*);
 bool(*reset_actual_sfx_parameters)(void*,int32_t);
 /* Must perform actual source guest set and ordered Players checks. */
 bool(*read_actual_speaker_active)(void*,MarvelPrologueDialogString,bool*);
 /* Actual source SetSFXParameter; absent actual dictionary entry is
  * genuine no-write only if actual event ParameterList proves absence. */
 bool(*set_actual_sfx_parameter)(void*,int32_t,const char*,float);
} MarvelPrologueDialogNoticeOps;
typedef struct {
 MarvelPrologueDialogBinding binding;
 const MarvelPrologueDialogNoticeOps *ops;
 bool prepared,in_dispatch,failed;
} MarvelPrologueDialogNoticeOwner;
bool marvel_prologue_dialog_notice_prepare(MarvelPrologueDialogNoticeOwner*,const MarvelPrologueDialogBinding*,const MarvelPrologueDialogNoticeOps*);
bool marvel_prologue_dialog_notice_dispatch(MarvelPrologueDialogNoticeOwner*,const MarvelPrologueDialogNotice*);
#endif
