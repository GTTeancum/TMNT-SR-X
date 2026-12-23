"""Same-set material compatibility for independently qualified stage draw rows."""

from collections import namedtuple

Decor = namedtuple("Decor", "set_index required_row required_variant packed_row packed_variant")
SetView = namedtuple("SetView", "palette_rows variant_count original_load_row")


def level01_stage_decor_materials(rows, views):
    """Return 'match', 'incompatible', or 'unavailable' for this milestone.

    rows is the *complete required stage-owned* qualified draw subset.
    For each row the actual authored effective shader row (None means
    positively no row) and image variant are mapped to native indices
    by the exact same-writer receipt, not by numeric/name coincidence.
    The visit must use this same stage/set table through first-room draw.
    views carry actual emitted TANM counts and the input row of the
    existing view-establishing operation for each reached shared set, not
    the row of the current placement. None load row means unobserved.
    This does not qualify stage-vs-actor relocation or lend another set.
    """
    if type(rows) is not tuple or type(views) is not tuple:
        return "unavailable"

    wanted = {}
    unobserved = False
    for r in rows:
        if (type(r) is not Decor or type(r.set_index) is not int or
                not 0 <= r.set_index < len(views)):
            return "unavailable"
        v = views[r.set_index]
        if (type(v) is not SetView or type(v.palette_rows) is not int or
                type(v.variant_count) is not int or v.palette_rows < 0 or
                v.variant_count <= 0 or type(r.required_variant) is not int or
                type(r.packed_variant) is not int or type(r.packed_row) is not int or
                (r.required_row is not None and type(r.required_row) is not int) or
                (v.original_load_row is not None and type(v.original_load_row) is not int)):
            return "unavailable"

        if (not 0 <= r.required_variant < min(v.variant_count, 256) or
                r.packed_variant != r.required_variant):
            return "incompatible"
        if r.required_row is None:
            if v.palette_rows:
                # No unproven mixed/direct carveout within this subset.
                return "unavailable"
            continue
        if (not 0 <= r.required_row < min(v.palette_rows, 256) or
                r.packed_row != r.required_row):
            return "incompatible"
        previous = wanted.setdefault(r.set_index, r.required_row)
        if previous != r.required_row:
            return "incompatible"
        if v.original_load_row is None:
            unobserved = True
        elif v.original_load_row != r.required_row:
            return "incompatible"
    return "unavailable" if unobserved else "match"
