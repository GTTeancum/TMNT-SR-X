"""Private prep for an optional Level writer receipt. No file I/O, wire format, or live owner.

Receive already-authenticated cooked occurrences from source_room_exit and
the exact table rows already emitted by the stock writer. The writer
owner supplies explicit storage limits and atomically publishes only
with the successful decoded/compressed Level artifact.
"""
from json import loads as _load_stage_art_json
from struct import Struct
from typing import NamedTuple

_OBJECT = Struct("<32s64sii3fi4ii")
_ROOM = Struct("<ii96s96s")
_I32_MAX = 0x7FFFFFFF
_ROOM_EXIT, _POOLED = 22, 0x100


class RoomExitStepSource(NamedTuple):
    action: int  # raw authored code, not the stock enum
    height: int
    keep_previous_y: bool
    width: int
    x: int
    y: int


class RoomExitSource(NamedTuple):
    scene_occurrence: str  # opaque, attested source key; not a Scene filename
    source_ordinal: int
    object_id: bytes  # cooked door GUID, not a target or native allocator ID
    target_count: int
    target_pairs: tuple[tuple[bytes, bytes], ...]
    # Exact cooked slices, not LvlRoomExit's lowered room/entrance fields.
    target_entrance: bytes
    target_scene_path: bytes
    local_zone: tuple[int, int, int, int]  # authored Trigger.Zone, never packed world bounds
    trigger_once: bool
    step_count: int
    steps: tuple[RoomExitStepSource, ...]


class QualifiedRoomExit(NamedTuple):
    origin: RoomExitSource
    room_ordinal: int
    object_ordinal: int
    payload_ordinal: int


def _bounded_integer(value, upper):
    return type(value) is int and 0 <= value <= upper


class CompletedStageArt(NamedTuple):
    level_conversion: str
    source_ordinal: int
    scene_occurrence: str
    emitted_json: bytes


class QualifiedStageArtInput(NamedTuple):
    origin: CompletedStageArt
    document: dict


def prepare_stage_art_input(expected, actual, *, level_conversion,
                            source_ordinal, scene_occurrence):
    """Parse exactly one observed buffer after matching the held source receipt.

    The caller independently attests the chosen actual authored room and
    owns the retained closed selected writer output. Paths and reserialized
    documents are never proof; this helper opens nothing and publishes nothing.
    """
    if (type(expected) is not CompletedStageArt or
            type(level_conversion) is not str or not level_conversion or
            type(expected.level_conversion) is not str or expected.level_conversion != level_conversion or
            not _bounded_integer(source_ordinal, _I32_MAX) or
            not _bounded_integer(expected.source_ordinal, _I32_MAX) or expected.source_ordinal != source_ordinal or
            type(scene_occurrence) is not str or not scene_occurrence or
            type(expected.scene_occurrence) is not str or expected.scene_occurrence != scene_occurrence or
            type(expected.emitted_json) is not bytes or not expected.emitted_json or
            type(actual) is not bytes or actual != expected.emitted_json):
        raise ValueError("Stage-art input is not the admitted closed export for this room")
    # Same UTF-8 decode as the stock text-file read; do not auto-detect UTF-16
    # or reserialize the parsed document to establish its source identity.
    document = _load_stage_art_json(actual.decode("utf-8"))
    if type(document) is not dict:
        raise ValueError("admitted Stage-art input is not a Stage document")
    return QualifiedStageArtInput(expected, document)


def _validate_origin(origin, target_cap, step_cap):
    if type(origin) is not RoomExitSource or type(origin.scene_occurrence) is not str or not origin.scene_occurrence:
        raise ValueError("missing attested room-exit source occurrence")
    if type(origin.object_id) is not bytes or len(origin.object_id) != 16:
        raise ValueError("missing immutable cooked door GUID")
    # The cooked strings have a signed 31-bit length limit. Preserve their
    # exact bytes, including empty: live null/terminal is not inferred here.
    if any(type(value) is not bytes or len(value) > _I32_MAX
           for value in (origin.target_entrance, origin.target_scene_path)):
        raise ValueError("missing or invalid cooked room-exit destination")
    if (type(origin.trigger_once) is not bool or type(origin.local_zone) is not tuple or
            len(origin.local_zone) != 4 or
            any(type(value) is not int or not -0x80000000 <= value <= _I32_MAX
                for value in origin.local_zone)):
        raise ValueError("missing or invalid authored local room-exit trigger")
    if (not _bounded_integer(origin.source_ordinal, _I32_MAX) or
            type(origin.target_pairs) is not tuple or
            not _bounded_integer(origin.target_count, target_cap) or
            len(origin.target_pairs) != origin.target_count):
        raise ValueError("unbounded or incomplete room-exit target projection")
    if (type(origin.steps) is not tuple or not _bounded_integer(origin.step_count, step_cap) or
            len(origin.steps) != origin.step_count):
        raise ValueError("unbounded or incomplete authored room-exit steps")
    for step in origin.steps:
        if (type(step) is not RoomExitStepSource or type(step.keep_previous_y) is not bool or
                any(type(value) is not int or not -0x80000000 <= value <= _I32_MAX
                    for value in (step.action, step.height, step.width, step.x, step.y))):
            raise ValueError("invalid authored room-exit step")
    for pair in origin.target_pairs:
        if (type(pair) is not tuple or len(pair) != 2 or
                any(type(guid) is not bytes or len(guid) != 16 for guid in pair)):
            raise ValueError("expected ordered immutable cooked GUID pairs")
    # Keep both values, including zeroes and repeats. Index becomes the
    # retained handle ID only when the actual typed owner constructs it.


def prepare_room_exit_commit(objects, rooms, payload_count, exit_rows, *,
                             per_door_target_capacity, total_target_capacity,
                             per_door_step_capacity, total_step_capacity):
    """Validate immutable staged receipts before the writer closes/publishes.

    objects and rooms are the exact native records already staged for the
    Level sections; exit_rows are obtained only at actual kind-22 append.
    The optional owner must supply an independent authored step budget;
    the stock packed step bound and earlier target-only inputs are not proof.
    """
    if (not _bounded_integer(len(objects), _I32_MAX) or
            not _bounded_integer(len(rooms), _I32_MAX) or
            not _bounded_integer(payload_count, _I32_MAX) or
            not _bounded_integer(per_door_target_capacity, _I32_MAX) or
            not _bounded_integer(total_target_capacity, _I32_MAX) or
            not _bounded_integer(per_door_step_capacity, _I32_MAX) or
            not _bounded_integer(total_step_capacity, _I32_MAX)):
        raise ValueError("invalid room-exit preparation capacities")

    emitted = {}
    placed = len(objects)
    for index, row in enumerate(objects):
        if type(row) is not bytes or len(row) != _OBJECT.size:
            raise ValueError("invalid emitted object row")
        unpacked = _OBJECT.unpack(row)
        if unpacked[-1] & _POOLED and placed == len(objects):
            placed = index
        if unpacked[2] == _ROOM_EXIT:
            if index >= placed:
                raise ValueError("room exit is outside the placed prefix")
            emitted[index] = unpacked[3]

    spans = []
    for row in rooms:
        if type(row) is not bytes or len(row) != _ROOM.size:
            raise ValueError("invalid emitted room row")
        first, count, _, _ = _ROOM.unpack(row)
        if not _bounded_integer(first, placed) or not _bounded_integer(count, placed - first):
            raise ValueError("room outside emitted placed prefix")
        spans.append((first, count))

    if len(emitted) != payload_count or len(exit_rows) != len(emitted):
        raise ValueError("incomplete emitted RoomExit receipt set")
    used_payloads, used_origins, used_objects = set(), set(), set()
    remaining_targets = total_target_capacity
    remaining_steps = total_step_capacity
    result = []
    for origin, obj, payload, input_room in exit_rows:
        if (not _bounded_integer(obj, _I32_MAX) or not _bounded_integer(payload, _I32_MAX) or
                not _bounded_integer(input_room, _I32_MAX) or
                obj in used_objects or payload >= payload_count or payload in used_payloads or
                emitted.get(obj) != payload):
            raise ValueError("room-exit receipt does not match a unique emitted row")
        _validate_origin(origin, min(per_door_target_capacity, remaining_targets),
                         min(per_door_step_capacity, remaining_steps))
        # Authored GUID bytes travel with the receipt; they do not prove
        # source occurrence or replace the live object's enrollment identity.
        key = (origin.scene_occurrence, origin.source_ordinal)
        if key in used_origins:
            raise ValueError("duplicate room-exit source occurrence")
        if spans:
            matches = [i for i, (first, count) in enumerate(spans) if first <= obj < first + count]
            if len(matches) != 1:
                raise ValueError("room exit does not belong to exactly one emitted room")
            room = matches[0]
        else:
            room = 0  # actual single-room encoding; not a fallback for a malformed table
        # merge_rooms emits the original input rooms in order. The writer
        # supplies the input coordinate independently of the source receipt.
        if room != input_room:
            raise ValueError("source input room differs from emitted room")
        remaining_targets -= origin.target_count
        remaining_steps -= origin.step_count
        used_objects.add(obj)
        used_payloads.add(payload)
        used_origins.add(key)
        result.append(QualifiedRoomExit(origin, room, obj, payload))
    return tuple(result)


class QualifiedLevelDestination(NamedTuple):
    # A provisional product-owned ticket, not evidence of a successful write.
    level_conversion: str
    approved_level_key: bytes
    writer_destination: str
    output_storage_key: bytes


def prepare_level_destination(dst, *, level_conversion, approved_level_key, bind_output):
    """Join the independently selected loader key with the exact writer path.

    The owner supplies bind_output for the actual conversion and controlled
    destination root. The callback authenticates this exact pair against its
    own selection and returns the real output storage identity; no basename
    or lexical spelling can prove that relationship. This helper does not
    open anything or derive a native selection from a host path.
    """
    if (type(dst) is not str or not dst or "\0" in dst or
            type(level_conversion) is not str or not level_conversion or
            type(approved_level_key) is not bytes or
            not approved_level_key.startswith(b"level/") or
            not approved_level_key.endswith(b".lvl") or
            not callable(bind_output)):
        raise ValueError("missing approved Level output selection")

    parts = approved_level_key.split(b"/")
    if (len(parts[-1]) == len(b".lvl") or
            any(part in (b"", b".", b"..") for part in parts) or
            any(c < 32 or c == 127 or c in b"\\:" for c in approved_level_key)):
        raise ValueError("invalid approved Level loader key")

    # Do not normalize either argument or change the path the writer opens.
    output_storage_key = bind_output(level_conversion, approved_level_key, dst)
    if type(output_storage_key) is not bytes or not output_storage_key:
        raise ValueError("writer destination does not own the approved Level key")
    return QualifiedLevelDestination(level_conversion, approved_level_key,
                                     dst, output_storage_key)


class CompletedStageRoom(NamedTuple):
    # Issued only by the real product coordinator after required stage
    # dependency receipts have succeeded, never from a file listing.
    level_conversion: str
    source_ordinal: int
    stage_key: bytes
    scene_key: bytes
    stage_artifact: str
    stage_size: int
    stage_digest: bytes


class QualifiedLevelRoom(NamedTuple):
    origin: CompletedStageRoom
    room_ordinal: int
    first_object: int
    object_count: int


def _room_key(field):
    key, nul, suffix = field.partition(b"\0")
    if not key or not nul or any(suffix):
        raise ValueError("invalid emitted Level room key")
    return key


def _valid_stage_key(key):
    if not key.startswith(b"stage/") or not key.endswith(b".stg"):
        return False
    parts = key.split(b"/")
    return (len(parts[-1]) > len(b".stg") and
            all(part not in (b"", b".", b"..") for part in parts) and
            not any(c < 32 or c == 127 or c in b"\\:" for c in key))


def prepare_level_room_commit(objects, rooms, prior_stages, *, level_conversion, native_stage_key):
    """Join explicit emitted Level room rows to completed Stage receipts.

    Prior stages are independently authenticated and ordered by the actual
    StageData occurrence, after skipping genuinely absent source paths.
    native_stage_key proves actual storage-key equivalence for each unchanged
    emitted path in this conversion; it does not authorize rewriting the key.
    This is preparation only; the product still commits after the successful
    Level write and required dependencies, and mounts under a real owner.
    """
    if (type(level_conversion) is not str or not level_conversion or
            not callable(native_stage_key) or not rooms or not _bounded_integer(len(rooms), _I32_MAX) or
            not _bounded_integer(len(objects), _I32_MAX) or
            len(prior_stages) != len(rooms)):
        raise ValueError("missing complete Level and Stage room sequences")

    placed = len(objects)
    for index, row in enumerate(objects):
        if type(row) is not bytes or len(row) != _OBJECT.size:
            raise ValueError("invalid emitted object row")
        if _OBJECT.unpack(row)[-1] & _POOLED:
            placed = min(placed, index)
        elif index >= placed:
            raise ValueError("placed object after emitted pool begins")

    previous_end, previous_source = 0, -1
    stage_by_key, result = {}, []
    for room_index, (row, prior) in enumerate(zip(rooms, prior_stages)):
        if type(row) is not bytes or len(row) != _ROOM.size:
            raise ValueError("invalid emitted room row")
        first, count, raw_stage, raw_scene = _ROOM.unpack(row)
        if (not _bounded_integer(first, placed) or first != previous_end or
                not _bounded_integer(count, placed - first)):
            raise ValueError("room spans do not cover the emitted placed prefix")
        stage, scene = _room_key(raw_stage), _room_key(raw_scene)
        if (not _valid_stage_key(stage) or type(prior) is not CompletedStageRoom or
                prior.level_conversion != level_conversion or
                not _bounded_integer(prior.source_ordinal, _I32_MAX) or
                prior.source_ordinal <= previous_source or
                type(prior.stage_key) is not bytes or prior.stage_key != stage or
                type(prior.scene_key) is not bytes or prior.scene_key != scene or
                type(prior.stage_artifact) is not str or not prior.stage_artifact or
                type(prior.stage_size) is not int or prior.stage_size <= 0 or
                type(prior.stage_digest) is not bytes or len(prior.stage_digest) != 32):
            raise ValueError("Level room lacks its exact completed Stage source occurrence")
        storage_key = native_stage_key(stage)
        if type(storage_key) is not bytes or not storage_key:
            raise ValueError("Stage path has no verified native storage identity")
        artifact = prior.stage_artifact, prior.stage_size, prior.stage_digest
        if stage_by_key.setdefault(storage_key, artifact) != artifact:
            raise ValueError("one native Stage path identifies two different artifacts")
        previous_end, previous_source = first + count, prior.source_ordinal
        result.append(QualifiedLevelRoom(prior, room_index, first, count))
    if previous_end != placed:
        raise ValueError("room spans omit placed objects")
    return tuple(result)
