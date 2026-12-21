"""Private prep for an optional Level writer receipt. No reader, wire format, or live owner.

Receive already-authenticated cooked occurrences from source_room_exit and
the exact table rows already emitted by the stock writer. The writer
owner supplies explicit storage limits and atomically publishes only
with the successful decoded/compressed Level artifact.
"""
from struct import Struct
from typing import NamedTuple

_OBJECT = Struct("<32s64sii3fi4ii")
_ROOM = Struct("<ii96s96s")
_I32_MAX = 0x7FFFFFFF
_ROOM_EXIT, _POOLED = 22, 0x100


class RoomExitSource(NamedTuple):
    scene_occurrence: str  # opaque, attested source key; not a Scene filename
    source_ordinal: int
    object_id: bytes  # cooked door GUID, not a target or native allocator ID
    target_count: int
    target_pairs: tuple[tuple[bytes, bytes], ...]


class QualifiedRoomExit(NamedTuple):
    origin: RoomExitSource
    room_ordinal: int
    object_ordinal: int
    payload_ordinal: int


def _bounded_integer(value, upper):
    return type(value) is int and 0 <= value <= upper


def _validate_origin(origin, cap):
    if type(origin) is not RoomExitSource or type(origin.scene_occurrence) is not str or not origin.scene_occurrence:
        raise ValueError("missing attested room-exit source occurrence")
    if type(origin.object_id) is not bytes or len(origin.object_id) != 16:
        raise ValueError("missing immutable cooked door GUID")
    if (not _bounded_integer(origin.source_ordinal, _I32_MAX) or
            type(origin.target_pairs) is not tuple or
            not _bounded_integer(origin.target_count, cap) or
            len(origin.target_pairs) != origin.target_count):
        raise ValueError("unbounded or incomplete room-exit target projection")
    for pair in origin.target_pairs:
        if (type(pair) is not tuple or len(pair) != 2 or
                any(type(guid) is not bytes or len(guid) != 16 for guid in pair)):
            raise ValueError("expected ordered immutable cooked GUID pairs")
    # Keep both values, including zeroes and repeats. Index becomes the
    # retained handle ID only when the actual typed owner constructs it.


def prepare_room_exit_commit(objects, rooms, payload_count, exit_rows, *,
                             per_door_target_capacity, total_target_capacity):
    """Validate immutable staged receipts before the writer closes/publishes.

    objects and rooms are the exact native records already staged for the
    Level sections; exit_rows are obtained only at actual kind-22 append.
    """
    if (not _bounded_integer(len(objects), _I32_MAX) or
            not _bounded_integer(len(rooms), _I32_MAX) or
            not _bounded_integer(payload_count, _I32_MAX) or
            not _bounded_integer(per_door_target_capacity, _I32_MAX) or
            not _bounded_integer(total_target_capacity, _I32_MAX)):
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
    remaining = total_target_capacity
    result = []
    for origin, obj, payload, input_room in exit_rows:
        if (not _bounded_integer(obj, _I32_MAX) or not _bounded_integer(payload, _I32_MAX) or
                not _bounded_integer(input_room, _I32_MAX) or
                obj in used_objects or payload >= payload_count or payload in used_payloads or
                emitted.get(obj) != payload):
            raise ValueError("room-exit receipt does not match a unique emitted row")
        _validate_origin(origin, min(per_door_target_capacity, remaining))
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
        remaining -= origin.target_count
        used_objects.add(obj)
        used_payloads.add(payload)
        used_origins.add(key)
        result.append(QualifiedRoomExit(origin, room, obj, payload))
    return tuple(result)
