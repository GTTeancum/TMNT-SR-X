"""Validate the actual cooked Level01 art writer's tagged append receipt."""

MAIN = r"Level\Scene2d\Level01\Level01"
SERIALIZED_BASE_LABEL = r"Level\Scene2d\Level01\Level01Art"
STOCK_PAIRED_STAGE_PATH = "stage/Level/Scene2d/Level01/Level01.stg"
_TAGS = frozenset(("sprite", "anim"))


def _id(value):
    return type(value) is bytes and len(value) == 16 and any(value)


def complete_level01_art_occurrences(
    source_member, serialized_base_label, level_stage_path, written_stage_path,
    main_order, base_guids, visual_roles, appended
):
    """Compare independently authenticated original and native writer receipts.

    main_order and base_guids are the entire actual cooked source and its
    companion membership, not an editor merge. visual_roles includes every
    authored main occurrence in one class: None (positively no stage art)
    or (tag, optional) with positively proved milestone scope. appended
    is the actual full writer append receipt (tag, table ordinal, GUID).
    Unsupported required projection cannot be relabeled optional or None.
    Operands and backing must stay immutable and transaction-consistent.
    """
    if (source_member != MAIN or serialized_base_label != SERIALIZED_BASE_LABEL or
            level_stage_path != STOCK_PAIRED_STAGE_PATH or
            written_stage_path != level_stage_path or
            type(main_order) is not tuple or not main_order or
            type(base_guids) is not tuple or not base_guids or
            type(visual_roles) is not dict or type(appended) is not tuple or
            not all(_id(i) for i in main_order + base_guids)):
        return False
    order = {key: i for i, key in enumerate(main_order)}
    if (len(order) != len(main_order) or
            len(set(base_guids)) != len(base_guids) or
            not set(base_guids) <= order.keys() or visual_roles.keys() != order.keys()):
        return False
    for role in visual_roles.values():
        if role is None:
            continue
        if (type(role) is not tuple or len(role) != 2 or type(role[0]) is not str or
                role[0] not in _TAGS or type(role[1]) is not bool):
            return False

    seen = set()
    last = {"sprite": -1, "anim": -1}
    count = {"sprite": 0, "anim": 0}
    for item in appended:
        if type(item) is not tuple or len(item) != 3:
            return False
        tag, ordinal, key = item
        if (type(tag) is not str or tag not in _TAGS or type(ordinal) is not int or
                ordinal != count[tag] or not _id(key) or key not in order or key in seen or
                order[key] <= last[tag]):
            return False
        role = visual_roles[key]
        if role is None or role[0] != tag:
            return False
        count[tag] += 1
        last[tag] = order[key]
        seen.add(key)
    return all(role is None or role[1] or key in seen for key, role in visual_roles.items())
