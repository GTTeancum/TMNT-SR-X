"""One opt-in Xbox Level packaging receipt; consumes only admitted writer data."""
from hashlib import sha256
from typing import NamedTuple

from marvel_room_exit_writer_prep import (
    CompletedStageRoom, QualifiedLevelDestination, QualifiedLevelRoom,
)


class PackagedLevelReceipt(NamedTuple):
    source_occurrence: object  # actual accepted StageList artifact + raw ordinal
    destination: QualifiedLevelDestination
    output_root: object       # actual fresh root supplied by the staging transaction
    decoded_level: bytes
    compressed_level: bytes
    rooms: tuple              # ordered (QualifiedLevelRoom, immutable Stage bytes)


class LevelPackageCopyObserver:
    """One attempt; the controlled packer calls it only at its stated edges.

    The writer owner supplies its prequalified destination, completed Level
    bytes and ordered room receipts. It resolves each completed Stage artifact
    to the same immutable payload retained by the writer, not a fresh path
    read. Source occurrence and publication authority are independently
    retained by the product; this helper neither infers them nor writes files.
    """

    def __init__(self, source_occurrence, destination, decoded_level, compressed_level,
                 rooms, retained_stage_bytes, publish):
        if (source_occurrence is None or
                type(destination) is not QualifiedLevelDestination or
                type(decoded_level) is not bytes or not decoded_level or
                type(compressed_level) is not bytes or not compressed_level or
                type(rooms) is not tuple or not rooms or
                not callable(retained_stage_bytes) or not callable(publish)):
            raise ValueError("missing completed Level writer transaction")

        self._origin = source_occurrence
        self._destination = destination
        self._decoded = decoded_level
        self._compressed = compressed_level
        self._publish = publish
        self._seen = set()
        self._closed = False

        expected = {destination.approved_level_key.decode("utf-8", "strict"): compressed_level}
        pinned = {}
        ordered = []
        for i, room in enumerate(rooms):
            if type(room) is not QualifiedLevelRoom or room.room_ordinal != i:
                raise ValueError("incomplete or reordered Level rooms")
            stage = room.origin
            if (type(stage) is not CompletedStageRoom or
                    stage.level_conversion != destination.level_conversion):
                raise ValueError("Stage does not belong to the completed Level conversion")
            key = stage.stage_key.decode("utf-8", "strict")
            identity = stage.stage_artifact, stage.stage_size, stage.stage_digest
            if key in pinned:
                prior, data = pinned[key]
                if identity != prior:
                    raise ValueError("one staged path has two distinct Stage receipts")
            else:
                data = retained_stage_bytes(stage.stage_artifact)
                if (type(data) is not bytes or len(data) != stage.stage_size or
                        sha256(data).digest() != stage.stage_digest or key in expected):
                    raise ValueError("missing exact writer-owned Stage payload")
                pinned[key] = identity, data
                expected[key] = data
            ordered.append((room, data))
        self._expected = expected
        self._rooms = tuple(ordered)

    def expected_copy_size(self, key):
        if self._closed:
            raise ValueError("Level staging attempt already terminated")
        value = self._expected.get(key)
        return None if value is None else len(value)

    def matches_committed_bytes(self, key, data):
        return (not self._closed and key not in self._seen and type(data) is bytes and
                key in self._expected and data == self._expected[key])

    def observe_closed_copy(self, key, data):
        if not self.matches_committed_bytes(key, data):
            return False
        self._seen.add(key)
        return True

    def complete(self, output_root):
        if self._closed or self._seen != self._expected.keys():
            return False
        self._closed = True
        receipt = PackagedLevelReceipt(self._origin, self._destination, output_root,
                                      self._decoded, self._compressed, self._rooms)
        # Product publisher must accept atomically or publish nothing.
        return self._publish(receipt) is True

    def abort(self):
        self._closed = True
        self._seen.clear()
