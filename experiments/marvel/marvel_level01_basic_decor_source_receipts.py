"""Exact typed BasicAnimated and BasicShadow occurrence receipts for Stage01.

Mirrors cooked_stage01_roles.c's native typed tails, not stock authoring
export defaults. Source material/flags are not effective runtime decisions:
callers must retain exact actor ownership and prove any stage-only projection.
"""
from collections import namedtuple
from marvel_level01_static_texture_source_receipts import (
    Reader, capture_level01_source_pair, PREFIX,
)

BASIC = PREFIX + "BasicAnimatedGameObjectReadWriter"
SHADOW = PREFIX + "BasicShadowAnimatedGameObjectReadWriter"
BasicFields = namedtuple("BasicFields",
    "animation animation_color animation_set animation_texture orientation flip_h "
    "initial_frame parallax rotation shader_palette start_visible translucent "
    "triggered_color random_frame flip_v")
ShadowFields = namedtuple("ShadowFields",
    "blob_animation detection_zone enabled floor_height_override")
BasicSource = namedtuple("BasicSource", "ordinal occurrence basic shadow groups in_companion")
BasicCapture = namedtuple("BasicCapture", "source basics")
OWNERS = ("stage", "live")

def _anim_id(p):
    p.expect(PREFIX + "AnimationIDReadWriter")
    return p.text()

def _texture_id(p):
    p.expect(PREFIX + "AnimationTextureIDReadWriter")
    return p.text()

def _read(row, ordinal, groups, in_companion):
    p = Reader(row.payload)
    basic = BasicFields(_anim_id(p), tuple(p.take(4)), p.text(), _texture_id(p),
        p.i32(), p.flag(), p.i32(), tuple(p.f32() for _ in range(2)), p.f32(), p.i32(),
        p.flag(), p.flag(), tuple(p.take(4)), p.flag(), p.flag())
    shadow = None if row.kind == BASIC else ShadowFields(_anim_id(p),
        tuple(p.i32() for _ in range(4)), p.flag(), p.f32())
    p.end()
    return BasicSource(ordinal, row, basic, shadow, groups, in_companion)

def capture_level01_basic_decor(content_root):
    source = capture_level01_source_pair(content_root)
    group_indices = {guid: [] for guid in source.main_order}
    for i,group in enumerate(source.groups):
        for guid in group.members:
            if guid in group_indices:
                group_indices[guid].append(i)
    basics = tuple(_read(row, i, tuple(group_indices[row.guid]),
                    row.guid in source.base_guids)
                   for i,row in enumerate(source.rows) if row.kind in (BASIC,SHADOW))
    return BasicCapture(source, basics)

def project_basic_stage_writer_row(receipt, winning_layer, current_set_key,
        current_animation, current_variant, current_shader_row,
        runtime_owner, proven_neutral_tint, actual_orientation_supported,
        actual_visibility_supported):
    """Project only a positively qualified actual original draw placement.

    The current material and owning actor must come from the actual original
    draw provider and complete same-room original clip/material writer receipt.
    Serialized ShaderPaletteIndex/TextureID are not by themselves authority.
    A live row still requires the separate real native BasicAnim owner/handoff;
    it cannot become a Stage draw simply by leaving the live owner uninstalled.
    """
    if (type(receipt) is not BasicSource or runtime_owner not in OWNERS or
            type(winning_layer) is not str or not winning_layer or
            type(current_set_key) is not str or not current_set_key or
            type(current_animation) is not str or type(current_variant) is not int or
            not 0 <= current_variant <= 255 or
            (current_shader_row is not None and
                (type(current_shader_row) is not int or not 0 <= current_shader_row <= 255)) or
            proven_neutral_tint is not True or actual_orientation_supported is not True or
            actual_visibility_supported is not True):
        return None
    f = receipt.basic
    if (f.rotation != 0 or f.animation_color != (255,255,255,255) or
            f.triggered_color != (255,255,255,255) or
            not 0 <= f.initial_frame <= 65535 or
            f.animation_set != current_set_key or f.animation != current_animation or
            (receipt.shadow is not None and receipt.shadow.enabled and runtime_owner != "live") or
            (runtime_owner == "live" and f.parallax != (0.0,0.0))):
        return None
    return dict(common=dict(type=receipt.occurrence.kind.removeprefix(PREFIX).removesuffix("ReadWriter"),
                name=receipt.occurrence.name,pos=receipt.occurrence.position,
                priority=winning_layer,startActive=receipt.occurrence.starts_active),
                set=current_set_key, anim=current_animation, initialFrame=f.initial_frame,
                parallax=f.parallax, flipH=f.flip_h,flipV=f.flip_v,
                translucent=f.translucent,startVisible=f.start_visible,randomFrame=f.random_frame,
                color=f.animation_color)

