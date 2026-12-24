#ifndef MARVEL_NATIVE_MEMORY_SNAPSHOT_H
#define MARVEL_NATIVE_MEMORY_SNAPSHOT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Actual kernel/renderer sample. Values are separate gauges, not additive:
 * texture_allocated is included in render_allocated; TD resident is a
 * subset of texture native storage; logical bytes are not physical RAM.
 * Call only at actual completed source lifecycle/render phase boundaries. */
typedef struct MarvelNativeMemorySnapshot {
    uint32_t total_pages,available_pages,virtual_committed,virtual_reserved;
    uint32_t cache_pages,pool_pages,stack_pages,image_pages;
    size_t texture_allocated,texture_peak,render_allocated;
    unsigned td_active,td_loads,td_errors;
    uint32_t texture_oom,texture_invalid;
    size_t td_logical,td_resident,td_peak_saved;
} MarvelNativeMemorySnapshot;
bool marvel_native_memory_snapshot(MarvelNativeMemorySnapshot *);
#endif
