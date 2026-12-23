#ifndef MARVEL_NATIVE_ARTIFACT_MANIFEST_H
#define MARVEL_NATIVE_ARTIFACT_MANIFEST_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "animdata.h"

typedef struct {
    const uint8_t *manifest;
    size_t extent;
    uint32_t count;
    uint64_t conversion; /* same retained actual source conversion, supplied by owner */
    bool accepted;
} MarvelNativeArtifactManifest;

/* Caller must prove immutable manifest bytes from actual private original
 * converter/package receipt of this exact conversion. Parsing names or
 * reading a manifest from the same directory cannot establish authority. */
bool marvel_native_artifact_admit(MarvelNativeArtifactManifest *,const void *,size_t,uint64_t,
    bool (*verify_original_manifest)(void*,uint64_t,const void*,size_t),void *);
bool marvel_native_artifact_has(const MarvelNativeArtifactManifest *,const char *,unsigned kind);
bool marvel_native_artifact_verify(const MarvelNativeArtifactManifest *,const char *,unsigned kind,const void *,size_t);
/* Actual native raw file backing and all referenced sheet files. Native
 * resource-view owner separately proves exact current palette/clip/residency. */
bool marvel_native_artifact_verify_anim(const MarvelNativeArtifactManifest *,const char *,const void *,size_t,
    const AnimSet *,bool (*verify_actual_sheet)(void*,const MarvelNativeArtifactManifest*,const char*),void *);
/* Bounded streaming SHA256 on an exact retained file, no whole WAV allocation. */
bool marvel_native_artifact_sha256_file(FILE*,size_t,uint8_t out[32]);
#endif
