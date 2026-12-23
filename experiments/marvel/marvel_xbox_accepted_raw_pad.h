#ifndef MARVEL_XBOX_ACCEPTED_RAW_PAD_H
#define MARVEL_XBOX_ACCEPTED_RAW_PAD_H

#include <stdbool.h>
#include <stdint.h>

typedef struct MarvelXboxAcceptedRawPad {
    uint64_t scan_epoch, attachment_generation;
    int32_t instance;
    unsigned native_seat, root_port; /* root_port zero really means unknown */
    int16_t left_x, left_y, left_trigger; /* original signed SDL axis values */
    uint32_t physical_held; /* native KEY_* carrier, no logical action roles */
} MarvelXboxAcceptedRawPad;

#if defined(TMNX_XBOX) && defined(TMNX_LOCAL_COOP) && defined(TMNX_MARVEL_RAW_PAD)
#include <3ds.h>
#include "tmnx-pad-state.h"

/* Read once at the actual product input boundary, on the main thread
 * just after an already completed native scan with the existing raw tap
 * installed. No event pump, competing scan, attach or bank mutation
 * between these two copy operations. A slot is not a logical identity.
 * Failure means no accepted current copy here, not released/neutral.
 *
 * The raw tap carries A/B, actual D-pad and shoulder bits. The same
 * accepted bank also carries the other already read physical buttons.
 * Do not export bank.down: its predecessor is an accepted HID scan,
 * not necessarily the authentic prior original gameplay value. */
static inline bool marvel_xbox_copy_accepted_raw_pad(unsigned native_seat,
                                                     MarvelXboxAcceptedRawPad *out)
{
    TmnxRawPadObservation raw;
    if (!out || native_seat >= TMNX_LOCAL_SEATS ||
        !tmnxPadObserveAccepted(native_seat,&raw) ||
        !raw.scan_epoch || !raw.attachment_generation || raw.instance < 0 ||
        raw.root_port > TMNX_LOCAL_SEATS || raw.tmnt_wait_neutral_before)
        return false;

    const TmnxPadSample bank=tmnxPadRead(native_seat);
    const uint32_t common=KEY_A|KEY_B|KEY_ZL|KEY_ZR|KEY_DUP|KEY_DDOWN|KEY_DLEFT|KEY_DRIGHT;
    /* Check the exact reused bank transform without using it as output:
     * negate full-width so signed SDL Y=-32768 is representable. */
    const int x=(int)raw.left_x*156/32768;
    const int y=(-(int)raw.left_y)*156/32768;
    if (!bank.attached || (bank.held&common)!=raw.held_buttons ||
        bank.dx!=x || bank.dy!=y)
        return false;

    const uint32_t physical=common|KEY_X|KEY_Y|KEY_START|KEY_SELECT;
    *out=(MarvelXboxAcceptedRawPad){
        .scan_epoch=raw.scan_epoch,.attachment_generation=raw.attachment_generation,
        .instance=raw.instance,.native_seat=native_seat,.root_port=raw.root_port,
        .left_x=raw.left_x,.left_y=raw.left_y,.left_trigger=raw.left_trigger,
        .physical_held=bank.held&physical
    };
    return true;
}
#endif

#endif
