"""Draft source receipts for actual native Level01 writer append sites."""

from collections import namedtuple

AppendReceipt = namedtuple("AppendReceipt", "sprites anims live_basics")


def _key(guid):
    return type(guid) is bytes and len(guid) == 16 and any(guid)


class Level01WriterReceipt:
    """One retained cooked main room and output transaction, no file I/O.

    The producer must supply the genuine ordered cooked main-room capture
    and call record only after an actual native append on the same retained
    typed occurrence. Object identity tokens here are guards, not proof.
    No backfill by name, coordinates, final bytes or positional guess.
    """

    def __init__(self, transaction, main_guids):
        if (transaction is None or type(main_guids) is not tuple or
                not main_guids or not all(_key(guid) for guid in main_guids) or
                len(frozenset(main_guids)) != len(main_guids)):
            raise ValueError("unavailable complete cooked-room occurrence capture")
        self._transaction = transaction
        self._sources = frozenset(main_guids)
        self._stage_seen = set()
        self._basic_seen = set()
        self._rows = {"sprite": [], "anim": [], "basic": []}
        self._closed = False

    def record(self, transaction, kind, ordinal, guid):
        """Stay provisional or terminally refuse this writer receipt."""
        if self._closed:
            return False
        if (transaction is not self._transaction or type(kind) is not str or
                kind not in self._rows or type(ordinal) is not int or ordinal < 0 or
                not _key(guid) or guid not in self._sources):
            self._closed = True
            return False
        rows = self._rows[kind]
        seen = self._basic_seen if kind == "basic" else self._stage_seen
        if (guid in seen or
                (kind != "basic" and ordinal != len(rows)) or
                (kind == "basic" and rows and ordinal <= rows[-1][0])):
            self._closed = True
            return False
        rows.append((ordinal, guid))
        seen.add(guid)
        return True

    def finish(self, transaction, sprite_count, anim_count, room_basic_ordinals):
        """Publish only against exact closed paired outputs; never retry.

        Preserve the actual native ordinal, including global BasicAnim
        gaps. A sealed receipt does not by itself prove art/source
        completeness, actual data mounting or native ownership.
        """
        if self._closed:
            return None
        self._closed = True
        if (transaction is not self._transaction or type(sprite_count) is not int or
                type(anim_count) is not int or sprite_count != len(self._rows["sprite"]) or
                anim_count != len(self._rows["anim"]) or type(room_basic_ordinals) is not frozenset or
                any(type(i) is not int or i < 0 for i in room_basic_ordinals) or
                room_basic_ordinals != {ordinal for ordinal, _ in self._rows["basic"]}):
            return None
        return AppendReceipt(tuple(self._rows["sprite"]),
                             tuple(self._rows["anim"]),
                             tuple(self._rows["basic"]))
