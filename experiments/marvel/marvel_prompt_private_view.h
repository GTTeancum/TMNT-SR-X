#ifndef MARVEL_PROMPT_PRIVATE_VIEW_H
#define MARVEL_PROMPT_PRIVATE_VIEW_H
/* Xbox-only, render thread. Never register this sheet owner in gSheetSets. */
#include "anim.h"
#include "pal.h"
#include <string.h>
#include "marvel_prompt_sheet_install_receipt.h"
#include "marvel_team_prompt_parse_adopt.h"

typedef struct {
    void *ctx;
    /* Acquire the actual accepted metadata owner's lifetime, not a cache lookup or
       a momentary borrow. This pins all metadata used by animFreeSheets. */
    bool (*retain)(void *, const AnimSet *, uint64_t *);
    void (*release)(void *, uint64_t);
    /* Revoke only receipt identities for this view; do not free any backing. */
    void (*revoke_installs)(void *, const AnimSet *);
    /* For private draw only: revalidate this exact parent's current pin
     * and return its verifier-approved resident extent, without reentry. */
    bool (*read_retained_extent)(void *, const AnimSet *, uint64_t, size_t *);
} MarvelPromptPrivateViewOps;

typedef struct {
    AnimSet view;
    const AnimSet *retained_data;
    MarvelPromptPrivateViewOps ops;
    uint64_t metadata_lease;
    bool opened;
} MarvelPromptPrivateView;

/* Pass caller-owned zero-initialized storage that stays at the same address
 * through close. The supplied data must already be the accepted prompt
 * TANM. Only exclusive verified installs may fill the resulting sheets. */
static inline bool marvel_prompt_private_view_open(MarvelPromptPrivateView *out,
    const AnimSet *data, int palette_row, const MarvelPromptPrivateViewOps *ops)
{
    if (!out || out->opened || out->metadata_lease || !data || !ops ||
        !ops->retain || !ops->release || !ops->revoke_installs)
        return false;

    uint64_t pin = 0;
    if (!ops->retain(ops->ctx,data,&pin) || !pin)
        return false;
    /* The successful retain makes it safe to touch the native metadata. */
    AnimSet candidate = {0};
    if (!data->hdr || data->sheets || data->sheetState ||
        !animLoadSheets(&candidate,data,palette_row)) {
        ops->release(ops->ctx,pin);
        return false;
    }
    *out = (MarvelPromptPrivateView){
        .view=candidate,.retained_data=data,.ops=*ops,.metadata_lease=pin,.opened=true
    };
    return true;
}

static inline void marvel_prompt_private_view_close(MarvelPromptPrivateView *owner)
{
    if (!owner || !owner->opened) return;
    const MarvelPromptPrivateViewOps ops = owner->ops;
    const uint64_t pin = owner->metadata_lease;
    owner->opened = false; /* deny new draws before draining queued ones */
    ops.revoke_installs(ops.ctx,&owner->view);
    C2D_Flush();
    palEnd(); /* also clear Xbox's retained palette key before data release */
    animFreeSheets(&owner->view);
    *owner = (MarvelPromptPrivateView){0};
    ops.release(ops.ctx,pin);
}

typedef enum {
    MARVEL_PROMPT_INSTALL_UNQUALIFIED,
    MARVEL_PROMPT_INSTALL_INCOMPLETE,
    MARVEL_PROMPT_INSTALL_CAPTURED
} MarvelPromptPrivateInstallResult;

typedef FILE *(*MarvelPromptOpenT3x)(void *, const char *);
typedef bool (*MarvelPromptVerifyT3x)(void *, const char *, const void *, size_t);
typedef bool (*MarvelPromptVerifyBacking)(void *, const C3D_Tex *);
typedef struct {
    void *ctx;
    /* The exact synchronous tmnxAnimInstallVerifiedPromptSheet entry. */
    bool (*install)(AnimSet *, unsigned, size_t, MarvelPromptOpenT3x, MarvelPromptVerifyT3x, MarvelPromptVerifyBacking, void *);
    MarvelPromptOpenT3x open_source;
    MarvelPromptVerifyT3x verify_source;
    MarvelPromptVerifyBacking verify_backing;
} MarvelPromptPrivateInstallOps;

/* Call when the actual mount owner has reserved one fresh install
 * generation and storage for the sheet's receipt. Both verifiers refer
 * to the same accepted mount, ANM sheet ordinal and final staged T3X.
 * Verify the precise input bytes and the completed descriptor, without
 * reentry. Hold the metadata pin and view stable through the operation.
 * Incomplete after invoking install can leave a descriptor owned by this
 * view; never publish, retry or free it independently of the view. */
static inline MarvelPromptPrivateInstallResult marvel_prompt_private_view_install(
    MarvelPromptPrivateView *owner, uint16_t sheet, MarvelPromptSheetOrigin origin,
    size_t expected_size, const MarvelPromptPrivateInstallOps *ops, MarvelPromptSheetInstallReceipt *out)
{
    if (!owner || !owner->opened || !owner->metadata_lease || !owner->retained_data ||
        !owner->view.hdr || owner->view.sharesSheets || !owner->view.sheets ||
        !owner->view.sheetState || sheet >= owner->view.hdr->sheetCount ||
        owner->view.sheetState[sheet] != 0 || !marvel_prompt_sheet_origin_available(origin) ||
        !ops || !ops->install || !ops->open_source || !ops->verify_source || !ops->verify_backing || !out || expected_size < 5 ||
        expected_size > (16u << 20))
        return MARVEL_PROMPT_INSTALL_UNQUALIFIED;

    if (!ops->install(&owner->view,sheet,expected_size,ops->open_source,ops->verify_source,ops->verify_backing,ops->ctx))
        return MARVEL_PROMPT_INSTALL_INCOMPLETE;
    if (!marvel_prompt_sheet_capture_install(&owner->view,sheet,origin,out))
        return MARVEL_PROMPT_INSTALL_INCOMPLETE;
    return MARVEL_PROMPT_INSTALL_CAPTURED;
}

typedef struct {
    MarvelPromptSheetOrigin origin;
    uint64_t parent_selected_occurrence;
    const char *relative_path; /* bounded canonical pack-relative bytes */
    size_t path_size, t3x_size;
    uint8_t staged_digest[32];
    /* Geometry from the exact converter buffer accepted by the same writer. */
    uint16_t width, height;
    GPU_TEXCOLOR format;
    uint32_t decoded_size;
} MarvelPromptSelectedSheet;

typedef struct {
    void *ctx;
    /* Actual product mount owner: exact live accepted ANM/pin and sheet
     * ordinal, after any allowed remap. Returns its staged winner and
     * reserved install generation, with geometry from that exact staged
     * converter receipt; no path guessing, derivation or fallback. */
    bool (*read_selected)(void *,const AnimSet *,uint64_t,uint16_t,MarvelPromptSelectedSheet *);
    /* Open once under the actual selected mount lease, at byte zero.
     * A returned stream transfers ownership to the native exact reader. */
    FILE *(*open_selected)(void *,const MarvelPromptSelectedSheet *);
    /* Check the existing loader's same buffer against the selected staged
     * digest under that live mount. Hash equality is not mount authority. */
    bool (*verify_selected_bytes)(void *,const MarvelPromptSelectedSheet *,const void *,size_t);
    /* Check the completed descriptor against the same selected sheet
     * receipt that authorized bytes in this synchronous install. */
    bool (*verify_selected_backing)(void *,const MarvelPromptSelectedSheet *,const C3D_Tex *);
    bool (*install)(AnimSet *,unsigned,size_t,MarvelPromptOpenT3x,MarvelPromptVerifyT3x,MarvelPromptVerifyBacking,void *);
} MarvelPromptSelectedInstallOps;

typedef struct {
    const MarvelPromptSelectedInstallOps *ops;
    const MarvelPromptSelectedSheet *sheet;
} MarvelPromptSelectedInstallCtx;

static inline bool marvel_prompt_selected_relative(const char *path,size_t n)
{
    if (!path || n < 10 || memcmp(path,"anim/",5) || memcmp(path+n-4,".t3x",4))
        return false;
    size_t start = 5;
    for (size_t i = 5; i <= n; ++i) {
        if (i < n && path[i] != '/') {
            const unsigned char c = (unsigned char)path[i];
            if (c < 32 || c == 127 || c == '\\' || c == ':')
                return false;
            continue;
        }
        const size_t span = i - start;
        if (!span || (span == 1 && path[start] == '.') ||
            (span == 2 && path[start] == '.' && path[start+1] == '.'))
            return false;
        start = i + 1;
    }
    return true;
}

/* Same narrow formats as the selected converter writer. This checks
 * the receipt's arithmetic only, not the mounted bytes or heap reserve. */
static inline bool marvel_prompt_selected_geometry_ok(const MarvelPromptSelectedSheet *s)
{
    const uint32_t w = s->width, h = s->height;
    if (w < 8 || h < 8 || w > 1024 || h > 1024 ||
        (w & (w-1)) || (h & (h-1)))
        return false;
    uint32_t bpp;
    switch (s->format) {
    case GPU_RGBA8: bpp = 32; break;
    case GPU_RGBA5551: bpp = 16; break;
    case GPU_L8: bpp = 8; break;
    case GPU_L4: bpp = 4; break;
    default: return false;
    }
    return s->decoded_size == w * h * bpp / 8;
}

static inline FILE *marvel_prompt_open_selected_source(void *opaque,const char *path)
{
    const MarvelPromptSelectedInstallCtx *c = opaque;
    const MarvelPromptSelectedSheet *s = c->sheet;
    if (!path || strlen(path) != s->path_size || memcmp(path,s->relative_path,s->path_size))
        return NULL;
    return c->ops->open_selected(c->ops->ctx,s);
}

static inline bool marvel_prompt_verify_selected_source(void *opaque,const char *path,
    const void *blob,size_t size)
{
    const MarvelPromptSelectedInstallCtx *c = opaque;
    const MarvelPromptSelectedSheet *s = c->sheet;
    return path && strlen(path) == s->path_size &&
        !memcmp(path,s->relative_path,s->path_size) && size == s->t3x_size &&
        c->ops->verify_selected_bytes(c->ops->ctx,s,blob,size);
}

static inline bool marvel_prompt_verify_selected_backing(void *opaque,const C3D_Tex *tex)
{
    const MarvelPromptSelectedInstallCtx *c = opaque;
    const MarvelPromptSelectedSheet *s = c->sheet;
    return tex && tex->data && tex->width == s->width && tex->height == s->height &&
        tex->fmt == s->format && tex->size == s->decoded_size && tex->filter == GPU_NEAREST &&
        c->ops->verify_selected_backing(c->ops->ctx,s,tex);
}

/* Compose the existing synchronous loader and receipt capture; no second
 * disk read. Hold real metadata, mount and ordinal evidence through this
 * call. The caller retains the actual adopted import receipt through return;
 * matched fields are not themselves mount authority. Callbacks are
 * non-reentrant and may not retain the context. */
static inline MarvelPromptPrivateInstallResult marvel_prompt_private_view_install_selected(
    MarvelPromptPrivateView *owner,const MarvelPromptAnimationImport *adopted,
    uint16_t sheet,const MarvelPromptSelectedInstallOps *ops,
    MarvelPromptSheetInstallReceipt *out)
{
    if (!owner || !owner->opened || !owner->metadata_lease || !owner->retained_data ||
        !adopted || adopted->set != owner->retained_data || !adopted->verified_anm_key ||
        !adopted->mount_epoch || !adopted->anm_generation || !adopted->selected_occurrence ||
        !owner->ops.read_retained_extent || !ops || !ops->read_selected ||
        !ops->open_selected || !ops->verify_selected_bytes || !ops->verify_selected_backing || !ops->install || !out)
        return MARVEL_PROMPT_INSTALL_UNQUALIFIED;

    const AnimSet *data = owner->retained_data;
    size_t extent = 0;
    if (!owner->ops.read_retained_extent(owner->ops.ctx,data,owner->metadata_lease,&extent) ||
        extent < sizeof(TanmHeader) || extent != adopted->resident_size || !data->blob || (const void *)data->hdr != data->blob ||
        owner->view.hdr != data->hdr || owner->view.sheetNames != data->sheetNames ||
        owner->view.strings != data->strings || !data->sheetNames || !data->strings ||
        sheet >= data->hdr->sheetCount)
        return MARVEL_PROMPT_INSTALL_UNQUALIFIED;
    const uint32_t offset = data->sheetNames[sheet];
    if (offset >= data->hdr->stringBytes)
        return MARVEL_PROMPT_INSTALL_UNQUALIFIED;
    const char *name = data->strings + offset;
    const char *end = memchr(name,0,data->hdr->stringBytes-offset);
    if (!end)
        return MARVEL_PROMPT_INSTALL_UNQUALIFIED;

    MarvelPromptSelectedSheet selected = {0};
    if (!ops->read_selected(ops->ctx,data,owner->metadata_lease,sheet,&selected) ||
        selected.origin.verified_anm_key != adopted->verified_anm_key ||
        selected.origin.mount_epoch != adopted->mount_epoch ||
        selected.origin.anm_generation != adopted->anm_generation ||
        selected.parent_selected_occurrence != adopted->selected_occurrence ||
        selected.path_size != (size_t)(end-name) ||
        !marvel_prompt_selected_relative(selected.relative_path,selected.path_size) ||
        memcmp(name,selected.relative_path,selected.path_size) || selected.t3x_size < 5 ||
        !marvel_prompt_sheet_origin_available(selected.origin) ||
        !marvel_prompt_selected_geometry_ok(&selected))
        return MARVEL_PROMPT_INSTALL_UNQUALIFIED;

    MarvelPromptSelectedInstallCtx c = { ops, &selected };
    const MarvelPromptPrivateInstallOps install_ops = {
        &c, ops->install, marvel_prompt_open_selected_source, marvel_prompt_verify_selected_source, marvel_prompt_verify_selected_backing
    };
    return marvel_prompt_private_view_install(owner,sheet,selected.origin,selected.t3x_size,&install_ops,out);
}
#endif
