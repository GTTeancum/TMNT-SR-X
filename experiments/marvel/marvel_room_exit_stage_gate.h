#ifndef MARVEL_ROOM_EXIT_STAGE_GATE_H
#define MARVEL_ROOM_EXIT_STAGE_GATE_H

typedef enum {
    MARVEL_ROOM_EXIT_GATE_UNOBSERVED,
    MARVEL_ROOM_EXIT_GATE_NO,
    MARVEL_ROOM_EXIT_GATE_YES
} MarvelRoomExitGateFact;

typedef enum {
    MARVEL_ROOM_EXIT_GATE_UNAVAILABLE,
    MARVEL_ROOM_EXIT_GATE_STOPPED_INACTIVE,
    MARVEL_ROOM_EXIT_GATE_NOT_STAGE,
    MARVEL_ROOM_EXIT_GATE_STAGE_NOT_AUTHORITY,
    MARVEL_ROOM_EXIT_GATE_STAGE_CONTINUATION
} MarvelRoomExitStageGateResult;

/* Only the original span after actual Trigger notification and once
 * handling. These opted-in facts must come from the same live door and
 * original invocation. NO Active means the door stopped at this span;
 * NO Stage says nothing about another context's original behavior. The
 * supplied values do not infer Context/authority getter order. This
 * does not issue a message, capture a seed or classify movement delay. */
static inline MarvelRoomExitStageGateResult marvel_room_exit_stage_gate(
    MarvelRoomExitGateFact actual_door_active,
    MarvelRoomExitGateFact actual_context_is_stage,
    MarvelRoomExitGateFact actual_door_authority)
{
    if (actual_door_active == MARVEL_ROOM_EXIT_GATE_NO)
        return MARVEL_ROOM_EXIT_GATE_STOPPED_INACTIVE;
    if (actual_door_active != MARVEL_ROOM_EXIT_GATE_YES)
        return MARVEL_ROOM_EXIT_GATE_UNAVAILABLE;
    if (actual_context_is_stage == MARVEL_ROOM_EXIT_GATE_NO)
        return MARVEL_ROOM_EXIT_GATE_NOT_STAGE;
    if (actual_context_is_stage != MARVEL_ROOM_EXIT_GATE_YES)
        return MARVEL_ROOM_EXIT_GATE_UNAVAILABLE;
    if (actual_door_authority == MARVEL_ROOM_EXIT_GATE_NO)
        return MARVEL_ROOM_EXIT_GATE_STAGE_NOT_AUTHORITY;
    if (actual_door_authority != MARVEL_ROOM_EXIT_GATE_YES)
        return MARVEL_ROOM_EXIT_GATE_UNAVAILABLE;
    return MARVEL_ROOM_EXIT_GATE_STAGE_CONTINUATION;
}

#endif
