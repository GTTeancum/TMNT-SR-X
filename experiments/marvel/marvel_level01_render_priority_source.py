"""Authored original RenderPriorityList input, preserving exact row order.

Source evidence: ParisSerializers RenderPriorityInfoReadWriter.Read reads
description, Boolean and Name, calls set_IsBackground for the Boolean.
RenderPriorityListReadWriter.Read appends each real typed item in serialized
order. Source list occurrence identity here is a retained original row
ordinal (+1), not an inferred runtime actor or stock default name.
"""
from pathlib import Path
from marvel_level01_static_texture_source_receipts import Reader, _ordinary_raw_deflate, PREFIX
from marvel_level01_render_layers import OriginalLayer, Level01RenderLayers

def load_original_render_priorities(content_root):
    p = Reader(_ordinary_raw_deflate(Path(content_root) / "Global/RenderPriorities.zpbn"))
    p.expect(PREFIX + "RenderPriorityListReadWriter")
    count = p.count()
    rows = []
    for i in range(count):
        p.expect(PREFIX + "RenderPriorityInfoReadWriter")
        p.text() # description, not identity or fallback layer
        bg, name = p.flag(), p.text()
        rows.append(OriginalLayer(i+1,name,bg))
    p.end()
    generation = object()
    layers = Level01RenderLayers(generation,tuple(rows))
    return generation,layers,{r.name:r.identity for r in rows}



def resolve_basic_after_original_reset(receipt, generation, layers, identities):
    """Exact initial Basic render layer; runtime overrides remain live.

    Original GameObject2d.Reset clears OverrideRenderPriority. The two
    concrete Basic classes inherit GameObject2d.get_IsInsidePit (always false).
    Nonempty RenderPriorityID.GetInfo returns null for an absent key; the
    actual renderer then uses its real cached Default row. Empty uses same
    row directly. This is original fallback behavior, not packer inference.
    """
    raw = receipt.occurrence.priority
    selected = identities.get(raw) if raw else None
    if selected is None:
        selected = identities.get("Default")
    if selected is None:
        return None
    return layers.visual_layer(generation,selected)
