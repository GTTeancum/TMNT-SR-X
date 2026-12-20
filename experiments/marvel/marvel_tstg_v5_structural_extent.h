#ifndef MARVEL_TSTG_V5_STRUCTURAL_EXTENT_H
#define MARVEL_TSTG_V5_STRUCTURAL_EXTENT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Non-owning native C view, not an on-disk or stable cross-process ABI.
 * rows is a complete, readable, aligned, immutable uint32_t array of
 * count cells in unshifted row-major order. scale is collision tile scale.
 * The caller supplies and authenticates the expected values independently. */
typedef struct MarvelTstgExpectedFlags {
    const uint32_t *rows;
    size_t count;
    uint16_t width, height, scale;
} MarvelTstgExpectedFlags;

/* Map flags required in both calls. required can require additional
 * planes by MAP_* bit. present_out is optional, only written on success
 * and must not alias the input blob, descriptor, or row storage. */
bool marvel_tstg_v5_structural_extent(const uint8_t *file, size_t size,
    unsigned required, unsigned *present_out);

/* Same bounded structural check and exact flag-value comparison over
 * the acquired file. expected and expected->rows must be non-null.
 * Both inputs remain alive and immutable through the synchronous call.
 * This checks equality only, not room identity, authority or authenticity. */
bool marvel_tstg_v5_verify_flag_values(const uint8_t *file, size_t size,
    unsigned required, const MarvelTstgExpectedFlags *expected,
    unsigned *present_out);

#endif
