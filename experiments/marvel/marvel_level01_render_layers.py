"""Original Level01 RenderPriorities table and exact visual layer binding."""

from collections import namedtuple

OriginalLayer = namedtuple("OriginalLayer", "identity name background")
ResolvedLayer = namedtuple("ResolvedLayer", "ordinal name background")


def _name(value):
    if type(value) is not str or not value or "\x00" in value:
        return False
    try:
        value.encode("utf-8", "strict")
    except UnicodeEncodeError:
        return False
    return True


class Level01RenderLayers:
    """Capture genuine ordered Items from the admitted content generation.

    Identities are actual nonzero occurrence tokens supplied by the
    real source owner. They never stand in for source strings, object
    addresses, an authored priority getter, or a stock Default lookup.
    """

    def __init__(self, source_generation, rows):
        if (source_generation is None or type(rows) is not tuple or
                not 0 < len(rows) <= 256):
            raise ValueError("unavailable or unsupported original priority table")
        self._generation = source_generation
        self._original = rows
        self._by_identity = {}
        names = set()
        for ordinal, row in enumerate(rows):
            if (type(row) is not OriginalLayer or type(row.identity) is not int or
                    row.identity <= 0 or row.identity in self._by_identity or
                    not _name(row.name) or row.name in names or type(row.background) is not bool):
                raise ValueError("unavailable or ambiguous original priority row")
            self._by_identity[row.identity] = ResolvedLayer(ordinal, row.name, row.background)
            names.add(row.name)
        if "Default" not in names:
            raise ValueError("existing Stage writer requires the genuine Default entry")

    def writer_priorities(self):
        """Fresh actual pack_stage input, in the supplied original order."""
        return [{"name": r.name, "background": r.background} for r in self._original]

    def visual_layer(self, source_generation, actual_winning_identity):
        """Use only the actual final layer selected by the original object."""
        if (source_generation is not self._generation or
                type(actual_winning_identity) is not int):
            return None
        return self._by_identity.get(actual_winning_identity)

    def matches_emitted_priorities(self, actual_rows):
        """Compare independent full order/name/background readback, not identity."""
        return (type(actual_rows) is tuple and len(actual_rows) == len(self._original) and
                all(type(got) is tuple and len(got) == 2 and
                    type(got[0]) is str and got[0] == row.name and
                    type(got[1]) is bool and got[1] == row.background
                    for got, row in zip(actual_rows, self._original)))
