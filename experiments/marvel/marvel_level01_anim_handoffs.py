"""Exact Level01 Stage-to-live-animation ownership projection."""

from collections import namedtuple

StageAnim = namedtuple("StageAnim", "occurrence runtime_owner layer palette variant")
LiveAnim = namedtuple("LiveAnim", "occurrence basic_ordinal")
LiveHandoff = namedtuple("LiveHandoff", "stage_ordinal basic_ordinal layer palette variant")


def _source_id(key):
    return type(key) is bytes and len(key) == 16 and any(key)


def level01_anim_handoffs(stage_anims, live_anims, room_basic_ordinals):
    """Return exact recorded handoffs in Stage row order, or None.

    Stage and BasicAnim are independent native writer receipts for the
    same complete accepted Level01 source/mode and room. Stage tuple
    order is actual TSTG Anim append order; room_basic_ordinals contains
    actual LVL BasicAnim slots referenced by that exact room's objects,
    not local object order, a count, or a global search. Both rows keep
    the original same cooked occurrence ID and actual ownership decision.
    runtime_owner is 'stage' or 'live' only after positive qualification;
    no designation from default visibility or names. Actual layer and
    material must already be checked for this live path, including the
    currently supported parallax/material semantics. Never mutate a Stage.
    """
    if (type(stage_anims) is not tuple or type(live_anims) is not tuple or
            type(room_basic_ordinals) is not frozenset or
            any(type(i) is not int or i < 0 for i in room_basic_ordinals)):
        return None

    live = {}
    used = set()
    for row in live_anims:
        if (type(row) is not LiveAnim or not _source_id(row.occurrence) or
                type(row.basic_ordinal) is not int or row.basic_ordinal not in room_basic_ordinals or
                row.basic_ordinal in used or row.occurrence in live):
            return None
        live[row.occurrence] = row.basic_ordinal
        used.add(row.basic_ordinal)
    if used != room_basic_ordinals:
        return None

    seen = set()
    plan = []
    for stage_ordinal, row in enumerate(stage_anims):
        if (type(row) is not StageAnim or not _source_id(row.occurrence) or
                row.occurrence in seen or row.runtime_owner not in ("stage", "live")):
            return None
        seen.add(row.occurrence)
        if row.runtime_owner == "stage":
            continue
        if (row.occurrence not in live or type(row.layer) is not str or not row.layer or
                type(row.palette) is not int or not 0 <= row.palette <= 255 or
                type(row.variant) is not int or not 0 <= row.variant <= 255):
            return None
        plan.append(LiveHandoff(stage_ordinal, live[row.occurrence],
                                row.layer, row.palette, row.variant))
    return tuple(plan)
