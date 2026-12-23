#include "cooked_deflate.h"
#include <limits.h>
#include <zlib.h>
#include <stdlib.h>

/* The copied target links NXDK's Z_SOLO library: supply its allocation hooks. */
static voidpf nxdk_inflate_alloc(voidpf opaque, uInt items, uInt size)
{
    (void)opaque;
    if (size && items > SIZE_MAX / size) return Z_NULL;
    return calloc(items, size);
}

static void nxdk_inflate_free(voidpf opaque, voidpf ptr)
{
    (void)opaque;
    free(ptr);
}

MarvelCookedInflateStatus marvel_cooked_inflate_observed(MarvelCookedPull pull,void *src,
                                                uint8_t *out,size_t capacity,
                                                uint8_t *staging,size_t staging_bytes,
                                                MarvelCookedBytes *decoded,
                                                MarvelCookedInflateObservation *obs)
{
    if (obs) *obs=(MarvelCookedInflateObservation){0};
    if (!decoded) return MARVEL_COOKED_INFLATE_INPUT;
    *decoded=(MarvelCookedBytes){0};
    if (!pull||!out||!capacity||!staging||!staging_bytes||staging_bytes>UINT_MAX)
        return MARVEL_COOKED_INFLATE_INPUT;
    z_stream z={.zalloc=nxdk_inflate_alloc,.zfree=nxdk_inflate_free};
    const int init=inflateInit2(&z,-MAX_WBITS);
    if (obs) {
        obs->reason=MARVEL_INFLATE_REASON_INIT;
        obs->has_zlib_result=true;
        obs->zlib_result=init;
    }
    if (init!=Z_OK) return MARVEL_COOKED_INFLATE_BACKEND;

    MarvelCookedInflateStatus status=MARVEL_COOKED_INFLATE_INVALID;
    size_t written=0;
    bool eof=false;
    uint8_t extra;
    for (;;) {
        if (!z.avail_in&&!eof) {
            size_t got=0;
            if (!pull(src,staging,staging_bytes,&got)||got>staging_bytes) {
                if (obs) obs->reason=MARVEL_INFLATE_REASON_READ;
                status=MARVEL_COOKED_INFLATE_INPUT;
                break;
            }
            eof=got==0;
            z.next_in=staging;
            z.avail_in=(uInt)got;
        }
        /* If exactly full, permit a status-only finalization, but forbid
         * even one more decoded byte. no unchecked allocations. */
        const bool full=written==capacity;
        const size_t remain=capacity-written;
        const uInt room=full?1u:remain>UINT_MAX?UINT_MAX:(uInt)remain;
        z.next_out=full?&extra:out+written;
        z.avail_out=room;
        const uInt before=z.avail_in;
        const int r=inflate(&z,Z_NO_FLUSH);
        const size_t produced=room-z.avail_out;
        if (obs) {
            obs->zlib_result=r;
            obs->buffered_compressed=z.avail_in;
        }
        if (full&&produced) {
            if (obs) obs->reason=MARVEL_INFLATE_REASON_LIMIT;
            status=MARVEL_COOKED_INFLATE_LIMIT; break;
        }
        written+=produced;
        if (obs) obs->produced_in_budget=written;
        if (r==Z_STREAM_END) {
            if (z.avail_in) {
                if (obs) obs->reason=MARVEL_INFLATE_REASON_BUFFERED_TRAIL;
                break;
            }
            size_t got=0;
            if (!eof&&(!pull(src,staging,staging_bytes,&got)||got>staging_bytes)) {
                if (obs) obs->reason=MARVEL_INFLATE_REASON_PROBE_READ;
                status=MARVEL_COOKED_INFLATE_INPUT;
                break;
            }
            if (got||!written) {
                if (obs) obs->reason=got?MARVEL_INFLATE_REASON_PROBE_TRAIL:MARVEL_INFLATE_REASON_EMPTY;
                break;
            }
            if (obs) obs->reason=MARVEL_INFLATE_REASON_COMPLETE;
            status=MARVEL_COOKED_INFLATE_OK; break;
        }
        if (r!=Z_OK&&r!=Z_BUF_ERROR) {
            if (obs) obs->reason=MARVEL_INFLATE_REASON_ZLIB;
            break;
        }
        if (!produced&&before==z.avail_in&&(eof||z.avail_in)) {
            if (obs) obs->reason=MARVEL_INFLATE_REASON_STALLED;
            break;
        }
    }
    inflateEnd(&z);
    if (status==MARVEL_COOKED_INFLATE_OK) *decoded=(MarvelCookedBytes){out,written};
    return status;
}

MarvelCookedInflateStatus marvel_cooked_inflate(MarvelCookedPull pull,void *src,
                                                uint8_t *out,size_t capacity,
                                                uint8_t *staging,size_t staging_bytes,
                                                MarvelCookedBytes *decoded)
{
    return marvel_cooked_inflate_observed(pull,src,out,capacity,staging,staging_bytes,decoded,NULL);
}
