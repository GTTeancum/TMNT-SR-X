/* Host-only private readback of an emitted native Marvel Animator set.
 * Build against source/animdata.c, source/lz11.c and Xbox's actual
 * xbox/render/textures.c with -ffunction-sections/-Wl,--gc-sections.
 * This is file/parse/decode evidence, not hardware mounting or drawing. */
#include "animdata.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

extern bool tmnxTextureDecompress(const uint8_t *, size_t, uint8_t *, size_t);

typedef struct { unsigned w, h; } SheetSize;
static const uint8_t bpp[] = {32,24,16,16,16,16,16,8,8,8,4,4,4,8};

static bool owned_relative_key(const char *p)
{
    if (!p || !*p || *p == '/' || strchr(p, '\\') || strchr(p, ':'))
        return false;
    while (*p) {
        const char *end = strchr(p, '/');
        const size_t len = end ? (size_t)(end - p) : strlen(p);
        if (!len || (len == 1 && p[0] == '.') ||
            (len == 2 && p[0] == '.' && p[1] == '.'))
            return false;
        if (!end) return true;
        p = end + 1;
    }
    return false;
}

static uint8_t *read_owned(const char *root, const char *key, size_t *size)
{
    if (!owned_relative_key(key)) return NULL;
    const size_t cap = strlen(root) + strlen(key) + 2;
    char *path = malloc(cap);
    if (!path) return NULL;
    snprintf(path, cap, "%s/%s", root, key);
    FILE *f = fopen(path, "rb");
    free(path);
    if (!f) return NULL;
    uint8_t *data = NULL;
    if (fseek(f, 0, SEEK_END) != 0) goto end;
    const long n = ftell(f);
    if (n <= 0 || n > 64L * 1024 * 1024 || fseek(f, 0, SEEK_SET) != 0)
        goto end;
    data = malloc((size_t)n);
    if (!data) goto end;
    if (fread(data, 1, (size_t)n, f) != (size_t)n || fgetc(f) != EOF) {
        free(data); data = NULL; goto end;
    }
    *size = (size_t)n;
end:
    if (fclose(f) != 0) { free(data); data = NULL; }
    return data;
}

static bool valid_string(const AnimSet *set, uint32_t off)
{
    return off < set->hdr->stringBytes &&
        memchr(set->strings + off, 0, set->hdr->stringBytes - off) != NULL;
}

static bool check_sheet(const char *root, const char *key, bool indexed, SheetSize *dim)
{
    size_t n;
    uint8_t *b = read_owned(root, key, &n);
    if (!b) return false;
    bool ok = false;
    if (n < 5 || (b[2] & 0xc0) || b[4] || b[3] >= sizeof(bpp)) goto end;
    const size_t count = (size_t)b[0] | ((size_t)b[1] << 8);
    const size_t off = 5 + count * 12;
    if (off >= n || (indexed && b[3] != 7 && b[3] != 10)) goto end;
    const unsigned w = 8u << (b[2] & 7), h = 8u << ((b[2] >> 3) & 7);
    const size_t raw_size = (size_t)w * h * bpp[b[3]] / 8;
    uint8_t *raw = malloc(raw_size);
    if (!raw) goto end;
    ok = tmnxTextureDecompress(b + off, n - off, raw, raw_size);
    free(raw);
    if (ok) {
        *dim = (SheetSize){w, h};
        printf("SHEET %s %ux%u format=%u raw=%zu compressed=%zu\n",
               key, w, h, b[3], raw_size, n);
    }
end:
    free(b);
    return ok;
}

static bool check_set(const char *root, const char *key)
{
    size_t n;
    uint8_t *data = read_owned(root, key, &n);
    if (!data) return false;
    /* animDataParse assumes normal writer-produced internal bounds. An
     * independent complete preflight must precede this native host check. */
    AnimSet s;
    if (!animDataParse(&s, data, n)) return false;
    const TanmHeader *h = s.hdr;
    bool ok = false;
    SheetSize *dim = calloc(h->sheetCount ? h->sheetCount : 1, sizeof(*dim));
    if (!dim || !h->variantCount || !h->animCount) goto end;
    for (unsigned i = 0; i < h->sheetCount; i++) {
        if (!valid_string(&s, s.sheetNames[i])) goto end;
        const unsigned group = s.sheetGroups ? s.sheetGroups[i] : TANM_DIRECT;
        if (group != TANM_DIRECT && group >= h->paletteGroups) goto end;
        if (!check_sheet(root, animString(&s, s.sheetNames[i]), group != TANM_DIRECT, &dim[i])) goto end;
    }
    for (unsigned i = 0; i < h->pieceCount; i++) {
        const TanmPiece *p = &s.pieces[i];
        if (p->sheet >= h->sheetCount || !p->w || !p->h ||
            p->x + (unsigned)p->w > dim[p->sheet].w ||
            p->y + (unsigned)p->h > dim[p->sheet].h)
            goto end;
    }
    for (size_t i = 0; i < (size_t)h->variantCount * h->frameCount; i++) {
        const TanmFrameImage *im = &s.frameImages[i];
        if (im->pieceFirst == TANM_NONE) {
            if (im->pieceCount) goto end;
        } else if (!im->pieceCount || im->pieceFirst >= h->pieceCount ||
                   im->pieceCount > h->pieceCount - im->pieceFirst) goto end;
    }
    for (unsigned i = 0; i < h->animCount; i++) {
        const TanmAnim *a = &s.anims[i];
        if (!valid_string(&s, a->name) || a->firstFrame >= h->frameCount ||
            !a->frameCount || a->frameCount > h->frameCount - a->firstFrame ||
            animFind(&s, animString(&s, a->name)) != (int)i)
            goto end;
    }
#ifdef TANM_MARVEL_VERSION
    if (h->version == TANM_MARVEL_VERSION) {
        if (!s.marvelClipMeta || !s.marvelMsgMeta) goto end;
        unsigned once = 0, loops = 0, typed = 0;
        for (unsigned i=0;i<h->animCount;i++) loops += s.marvelClipMeta[i].loopFrame != 0;
        for (uint32_t i=0;i<h->msgCount;i++) {
            once += (s.marvelMsgMeta[i].flags & TANM_MARVEL_MSG_ONLY_ONCE) != 0;
            typed += s.msgs[i].kind == TANM_MSG_MARVEL_CUSTOM;
        }
        printf("V4 %s clips=%u frames=%u variants=%u paletteRows=%u sheets=%u pieces=%u messages=%u once=%u loops=%u typed=%u\n",
          key,h->animCount,h->frameCount,h->variantCount,h->paletteRows,h->sheetCount,h->pieceCount,
          h->msgCount,once,loops,typed);
    } else
#endif
    printf("SET %s clips=%u frames=%u variants=%u paletteRows=%u sheets=%u pieces=%u\n",
           key, h->animCount, h->frameCount, h->variantCount, h->paletteRows,
           h->sheetCount, h->pieceCount);
    ok = true;
end:
    free(dim);
    animDataFree(&s);
    return ok;
}

int main(int argc, char **argv)
{
    if (argc == 5 && !strcmp(argv[1],"--sheet")) {
        SheetSize dim;
        if (strcmp(argv[4],"0") && strcmp(argv[4],"1")) return 2;
        return check_sheet(argv[2],argv[3],argv[4][0]=='1',&dim) ? 0 : 1;
    }
    if (argc < 3) return 2;
    for (int i = 2; i < argc; i++)
        if (!check_set(argv[1], argv[i])) {
            fprintf(stderr, "REJECT %s\n", argv[i]); return 1;
        }
    return 0;
}

