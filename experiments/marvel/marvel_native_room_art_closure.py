"""Read-only dependency closure for one actual packed room's art receipts."""

from dataclasses import dataclass


@dataclass(frozen=True)
class NativeRoomArt:
    stage_path: str
    sheet_paths: tuple[str, ...]
    set_paths: tuple[str, ...]


@dataclass(frozen=True)
class NativeDecorArt:
    set_path: str
    sheet_paths: tuple[str, ...]


def missing_room_art(
    level_stage_path: str,
    room: NativeRoomArt,
    decor: tuple[NativeDecorArt, ...],
    accepted_closed_files: frozenset[str],
) -> tuple[str, ...]:
    """Return missing exact references, not a loading/render result.

    Receive the exact reference stored in the accepted gameplay room,
    actual complete emitted stage tables, actual accepted ANM table
    receipts, and verified closed file keys from the same private tree.
    No path derivation, basename fallback, case folding or opaque pass.
    A decor ANM present without its table receipt is still missing proof.
    Malformed pairs raise rather than count as an empty dependency set.
    """
    if not level_stage_path or room.stage_path != level_stage_path:
        raise ValueError("gameplay reference does not name this art stage")
    if any(not key for key in (*room.sheet_paths, *room.set_paths)):
        raise ValueError("missing name in genuine stage dependency table")

    expected_sets = set(room.set_paths)
    parsed_sets: dict[str, NativeDecorArt] = {}
    for item in decor:
        if (
            not item.set_path
            or item.set_path not in expected_sets
            or item.set_path in parsed_sets
            or any(not key for key in item.sheet_paths)
        ):
            raise ValueError("invalid or duplicate decor table receipt")
        parsed_sets[item.set_path] = item

    missing = set()
    for path in (room.stage_path, *room.sheet_paths):
        if path not in accepted_closed_files:
            missing.add(path)

    for key in expected_sets:
        source = parsed_sets.get(key)
        if key not in accepted_closed_files or source is None:
            missing.add(key)
        if source is not None:
            missing.update(path for path in source.sheet_paths if path not in accepted_closed_files)

    return tuple(sorted(missing))

def room_art_gaps(
    level_stage_path: str,
    room: NativeRoomArt,
    decor: tuple[NativeDecorArt, ...],
    accepted_closed_files: frozenset[str],
    proved_optional_sets: frozenset[str],
) -> tuple[tuple[str, ...], tuple[str, ...]]:
    """Partition missing conservative closure into blockers and caveats.

    Optional requires a separate retained original-data decision for all
    occurrences of this exact set in this room, held through the supported
    canonical milestone. Unavailable, offscreen, START_OFF, and animLive
    are not proof. An exact shared key is mandatory if any required
    family references it. Nothing here prunes or rewrites output.
    """
    missing = set(missing_room_art(level_stage_path, room, decor, accepted_closed_files))
    expected = set(room.set_paths)
    if not proved_optional_sets <= expected:
        raise ValueError("optional receipt is not for this room's actual set table")

    mandatory = {room.stage_path, *room.sheet_paths}
    mandatory.update(expected - proved_optional_sets)
    for item in decor:
        if item.set_path not in proved_optional_sets:
            mandatory.update(item.sheet_paths)

    # For an unavailable mandatory ANM receipt, its own missing key already
    # blocks. Do not claim any unknown keys from that ANM were audited.
    return tuple(sorted(missing & mandatory)), tuple(sorted(missing - mandatory))
