#ifndef MARVEL_PROMPT_COOKED_WRITER_GEOMETRY_H
#define MARVEL_PROMPT_COOKED_WRITER_GEOMETRY_H
#include "stock_animation_catalog.h"
#include <string.h>

/* Source-only: physical writer frame, not native animator state. */
typedef struct {
    size_t clip, local_frame, variant, texture_ordinal;
    MarvelCookedRect crop;
    MarvelCookedBytes position_f32; /* selected writer's two f32 values */
} MarvelPromptWriterGeometry;

static inline bool marvel_prompt_cooked_origin_matches_writer(
    const MarvelCookedFrame *frame, MarvelCookedRect writer_crop,
    MarvelCookedBytes writer_position_f32)
{
    if (!frame || sizeof(float) != sizeof(uint32_t) ||
        !writer_position_f32.data || writer_position_f32.size != 2 * sizeof(uint32_t) ||
        writer_crop.x != frame->atlas_rect.x || writer_crop.y != frame->atlas_rect.y ||
        writer_crop.w != frame->atlas_rect.w || writer_crop.h != frame->atlas_rect.h)
        return false;
    MarvelCookedReader r = { .bytes = writer_position_f32 };
    float writer_x, writer_y;
    if (!marvel_cooked_f32(&r,&writer_x) || !marvel_cooked_f32(&r,&writer_y) ||
        r.at != writer_position_f32.size)
        return false;
    return !memcmp(&writer_x,&frame->x,sizeof(writer_x)) &&
        !memcmp(&writer_y,&frame->y,sizeof(writer_y));
}

/* Check geometry from the selected receipt against this already accepted
 * catalog and the exact retained input backing. The caller must establish
 * the actual selected occurrence and writer transaction; geometry equality
 * and pointer equality by themselves issue neither. No runtime geometry. */
static inline bool marvel_prompt_cooked_writer_geometry_matches(
    const MarvelStockAnimCatalog *catalog, MarvelCookedBytes selected_cooked,
    const MarvelPromptWriterGeometry *writer)
{
    if (!catalog || !writer || !selected_cooked.data || !selected_cooked.size ||
        catalog->backing.data != selected_cooked.data || catalog->backing.size != selected_cooked.size ||
        !catalog->clips || !catalog->frames || !catalog->textures ||
        catalog->nclips != catalog->meta.clips || catalog->nclips > catalog->clip_capacity ||
        catalog->nframes > catalog->frame_capacity ||
        catalog->ntextures != catalog->meta.texture_count || catalog->ntextures > catalog->texture_capacity ||
        writer->clip >= catalog->nclips || catalog->meta.base_texture_count <= 0)
        return false;

    const MarvelStockAnimClipRecord *clip = &catalog->clips[writer->clip];
    if (clip->first_frame > catalog->nframes ||
        clip->value.frame_count > catalog->nframes - clip->first_frame ||
        writer->local_frame >= clip->value.frame_count)
        return false;

    const MarvelCookedFrame *frame = &catalog->frames[clip->first_frame + writer->local_frame].value;
    const size_t base = (size_t)catalog->meta.base_texture_count;
    if (catalog->ntextures % base || writer->variant >= catalog->ntextures / base ||
        frame->texture_id >= base ||
        writer->texture_ordinal != writer->variant * base + frame->texture_id)
        return false;
    return marvel_prompt_cooked_origin_matches_writer(frame,writer->crop,writer->position_f32);
}
/* Exact selected cooked timing and declarations not proven by TANM alone. */
static inline bool marvel_prompt_cooked_exact_schedule(
    const MarvelStockAnimCatalog *catalog, MarvelCookedBytes retained_selected)
{
    if (!catalog || !retained_selected.data || !retained_selected.size ||
        catalog->backing.data != retained_selected.data ||
        catalog->backing.size != retained_selected.size ||
        !catalog->clips || !catalog->frames || !catalog->textures ||
        catalog->nclips != 2 || catalog->meta.clips != 2 || catalog->clip_capacity < 2 ||
        catalog->nframes != 2 || catalog->frame_capacity < 2 ||
        catalog->meta.base_texture_count != 1 ||
        catalog->ntextures != 1 || catalog->meta.texture_count != 1 ||
        catalog->texture_capacity < 1 || catalog->npalettes ||
        catalog->meta.palette_count || catalog->meta.shader_palette.size)
        return false;
    static const char *const names[2] = {"Teamattack1","Teamattack2"};
    for (size_t i=0;i<2;++i) {
        const MarvelStockAnimClipRecord *clip = &catalog->clips[i];
        const MarvelStockAnimFrameRecord *f = &catalog->frames[i];
        if (clip->first_frame != i || clip->value.frame_count != 1 ||
            clip->value.loop_frame != 0 || clip->value.cycle_last ||
            clip->value.freeze_allowed_only ||
            !marvel_cooked_string_equals(clip->value.name,names[i]) ||
            f->value.duration != 0.1f || f->value.freezable ||
            f->value.texture_id != 0 || f->messages.count != 0)
            return false;
    }
    return true;
}

#endif
