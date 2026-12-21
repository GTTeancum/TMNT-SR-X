#ifndef MARVEL_NATIVE_LEVEL_KEY_H
#define MARVEL_NATIVE_LEVEL_KEY_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

typedef struct MarvelNativeLevelKey {
    char base[96];      /* exact native ordinary Level key; also names Level copies */
    char selected[104]; /* exact Story or ordinary key for this read */
} MarvelNativeLevelKey;

/* For the existing native Stage choice only. The product supplies both the
 * actual independently selected Stage path and an independently approved
 * Level key from this conversion. This compares before any related file
 * reads; it does not choose a stage, authorize animation copies, or extend
 * what the stock chooser can reach. Unqualified paths have no fallback.
 * Paths are retained NUL-terminated strings from those owners. */
static inline bool marvel_native_level_key(const char *stage, bool story,
    const char *approved, MarvelNativeLevelKey *out)
{
    static const char root[] = "level/";
    static const char stage_root[] = "stage/";
    static const char ext[] = ".lvl";
    static const char story_ext[] = "_story.lvl";
    static const char stage_ext[] = ".stg";

    if (!stage || !approved || !approved[0] || !out ||
        strncmp(stage, stage_root, sizeof stage_root - 1))
        return false;

    const char *start = stage + sizeof stage_root - 1;
    const char *parent = NULL;
    size_t parent_size = 0;
    for (const char *p = start; ; ++p) {
        unsigned char ch = (unsigned char)*p;
        if (!ch || ch == '/') {
            size_t n = (size_t)(p - start);
            if (!n || (n == 1 && start[0] == '.') ||
                (n == 2 && start[0] == '.' && start[1] == '.'))
                return false;
            if (!ch) {
                if (n <= sizeof stage_ext - 1 ||
                    memcmp(p - (sizeof stage_ext - 1), stage_ext, sizeof stage_ext - 1))
                    return false;
                break;
            }
            parent = start;
            parent_size = n;
            start = p + 1;
        } else if (ch < 32 || ch == 127 || ch == '\\' || ch == ':') {
            return false;
        }
    }

    MarvelNativeLevelKey key = {{0}, {0}};
    const size_t prefix = sizeof root - 1;
    if (!parent || parent_size > sizeof key.base - prefix - sizeof ext)
        return false; /* don't create the stock truncated base or "none" fallback */
    memcpy(key.base, root, prefix);
    memcpy(key.base + prefix, parent, parent_size);
    memcpy(key.base + prefix + parent_size, ext, sizeof ext);

    const char *suffix = story ? story_ext : ext;
    const size_t suffix_size = story ? sizeof story_ext : sizeof ext;
    const size_t stem = prefix + parent_size;
    if (stem > sizeof key.selected - suffix_size)
        return false;
    memcpy(key.selected, key.base, stem);
    memcpy(key.selected + stem, suffix, suffix_size);
    if (strcmp(key.selected, approved))
        return false;
    *out = key;
    return true;
}

#endif
