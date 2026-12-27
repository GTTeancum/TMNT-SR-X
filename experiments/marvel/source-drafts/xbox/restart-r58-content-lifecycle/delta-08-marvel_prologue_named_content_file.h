#ifndef MARVEL_PROLOGUE_NAMED_CONTENT_FILE_H
#define MARVEL_PROLOGUE_NAMED_CONTENT_FILE_H
#include "cooked_scene_read.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef enum MarvelPrologueNamedContentKind {
 MARVEL_PROLOGUE_NAMED_SCENE=1,MARVEL_PROLOGUE_NAMED_PLAYFIELD
} MarvelPrologueNamedContentKind;
/* This owned physical source buffer is not a ContentManager cache item or
 * a native Scene. Caller must retain it until actual source lifetime ends. */
typedef struct MarvelPrologueNamedContentFile {
 MarvelPrologueNamedContentKind kind;
 MarvelCookedBytes decoded;
 size_t raw_size;
 uint8_t raw_sha[32],decoded_sha[32];
 bool accepted;
} MarvelPrologueNamedContentFile;
bool marvel_prologue_named_content_open(MarvelPrologueNamedContentFile*,MarvelPrologueNamedContentKind);
const char *marvel_prologue_named_content_key(MarvelPrologueNamedContentKind);
bool marvel_prologue_named_content_owns(const MarvelPrologueNamedContentFile*,MarvelPrologueNamedContentKind,MarvelCookedBytes);
/* Actual caller owns source object retirement/unwind before releasing; this
 * primitive only frees its buffer and makes no claim about source Unload. */
void marvel_prologue_named_content_release(MarvelPrologueNamedContentFile*);
#endif
#endif
