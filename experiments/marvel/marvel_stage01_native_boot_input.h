#ifndef MARVEL_STAGE01_NATIVE_BOOT_INPUT_H
#define MARVEL_STAGE01_NATIVE_BOOT_INPUT_H
#include "marvel_stage01_source_boot_frontend.h"
#include "tmnx-original-pad.h"
/* Actual pre-Title native source input reader; consumes no action, joins no
 * participant and cannot accept legal terms. Native Xbox four physical
 * XID ports are read from the actual already-completed HID scan. */
typedef struct MarvelStage01NativeBootInputOps {
    void *ctx;
    /* Actual original context tick and platform input topology (4 physical
     * XID ports, no additional source controller slots/keyboard/mouse on
     * this Xbox input backend). Do not infer missing devices from silence. */
    bool (*owns_actual_visit)(void*,MarvelSourceBootKind,uint64_t context,uint64_t visit,uint64_t scan_epoch);
    bool (*owns_native_topology)(void*);
    /* Actual original InputManagerBase.GetButtonType(playerIndex) and
     * get_IsJapanese live source state. Original ShouldSwapAcceptCancel
     * is implemented directly below, not delegated/guessed. */
    bool (*read_original_button_type)(void*,unsigned source_slot,const TmnxOriginalPadSample*,unsigned *button_type,bool *is_japanese);
} MarvelStage01NativeBootInputOps;
typedef struct MarvelStage01NativeBootInput {
    const MarvelStage01NativeBootInputOps *ops;
    TmnxOriginalPadSample pads[4];
    MarvelSourceBootKind kind;
    uint64_t context,visit,scan_epoch;
    bool prepared,failed,queried;
} MarvelStage01NativeBootInput;
/* Concrete native platform topology adapter from opt-in raw pad patch. */
bool marvel_stage01_native_boot_input_actual_xid_topology(void*);
bool marvel_source_boot_should_swap_accept(unsigned original_button_type,bool original_is_japanese,bool *swap);
bool marvel_stage01_native_boot_input_prepare(MarvelStage01NativeBootInput*,const MarvelStage01NativeBootInputOps*);
/* Invoke after real hidScanInput and immediately before actual registered
 * source Logo/Video Tick; no fabricated native scan or button press. */
bool marvel_stage01_native_boot_input_begin(MarvelStage01NativeBootInput*,MarvelSourceBootKind,uint64_t context,uint64_t visit);
bool marvel_stage01_native_boot_input_someone_pressed(void*,uint64_t context,bool original_arg1,bool original_arg2,bool*);
bool marvel_stage01_native_boot_input_a_or_start(void*,uint64_t context,bool*);
#endif
