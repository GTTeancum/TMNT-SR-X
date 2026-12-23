#ifndef MARVEL_XBOX_OWNED_FILES_H
#define MARVEL_XBOX_OWNED_FILES_H
#include <stdio.h>
#include "cooked_content_source.h"

/* One original loose typed-file visit through the existing Xbox disc owner.
 * A caller supplies the compressed byte budget; decoded storage is separate.
 * The owner is not a cache, converter, alternate asset lookup or save owner. */
typedef struct MarvelXboxOwnedFiles {
    size_t compressed_limit, bytes_read;
    FILE *active;
    bool opened, closed, close_ok, eof, read_error, budget_exceeded;
} MarvelXboxOwnedFiles;

/* Initialize an inactive owner with a nonzero compressed limit before use. */
MarvelCookedFileOps marvel_xbox_owned_file_ops(MarvelXboxOwnedFiles *);
#endif
