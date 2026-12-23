#ifndef MARVEL_XBOX_OWNED_COOKED_FILES_H
#define MARVEL_XBOX_OWNED_COOKED_FILES_H

#include <stdio.h>
#include <string.h>
#include "cooked_content_source.h"

typedef struct {
    FILE *open_file;
    size_t compressed_limit, consumed;
    bool io_failed;
} MarvelXboxOwnedCookedFiles;

extern FILE *tmnx_fopen(const char *,const char *);

/* Accept only the canonical relative form emitted by cooked_content_source.c.
 * Prefix explicitly known product directory; never the stock data directory.
 * Actual isolated disc/root provenance and lifetime are caller obligations. */
static inline bool marvel_xbox_owned_cooked_path(const char *relative,char out[512])
{
    static const char root[]="D:/Marvel/";
    if (!relative || !out) return false;
    size_t len=0, start=0;
    for (;relative[len];++len) {
        if (len>=512-sizeof root) return false;
        const unsigned char ch=(unsigned char)relative[len];
        if (ch=='/') {
            const size_t n=len-start;
            if (!n || (n==1 && relative[start]=='.') ||
                (n==2 && relative[start]=='.' && relative[start+1]=='.'))
                return false;
            start=len+1;
        } else if (ch<32u || ch>=127u || ch=='\\' || ch==':' || ch=='*' ||
                   ch=='?' || ch=='"' || ch=='<' || ch=='>' || ch=='|') return false;
    }
    if (len-start<=5 || memcmp(relative+len-5,".zpbn",5)) return false;
    memcpy(out,root,sizeof root-1u);
    memcpy(out+sizeof root-1u,relative,len+1u);
    return true;
}

static inline bool marvel_xbox_owned_cooked_open(void *ctx,const char *relative,void **handle)
{
    MarvelXboxOwnedCookedFiles *o=ctx;
    char path[512];
    if (!o || !handle || o->open_file || o->io_failed || !o->compressed_limit ||
        !marvel_xbox_owned_cooked_path(relative,path)) return false;
    FILE *f=tmnx_fopen(path,"rb");
    if (!f) return false;
    o->open_file=f;
    o->consumed=0;
    *handle=f;
    return true;
}

static inline bool marvel_xbox_owned_cooked_pull(void *ctx,void *handle,void *bytes,
                                               size_t room,size_t *n)
{
    MarvelXboxOwnedCookedFiles *o=ctx;
    if (!o || !o->open_file || handle!=o->open_file || !bytes || !room || !n ||
        o->io_failed || o->consumed>o->compressed_limit) return false;
    FILE *f=o->open_file;
    const size_t remaining=o->compressed_limit-o->consumed;
    if (!remaining) {
        if (fgetc(f)!=EOF || ferror(f) || !feof(f)) {
            o->io_failed=true;
            return false;
        }
        *n=0;
        return true;
    }
    if (room>remaining) room=remaining;
    const size_t got=fread(bytes,1,room,f);
    if (ferror(f) || (!got&&!feof(f))) {
        o->io_failed=true;
        return false;
    }
    o->consumed+=got;
    *n=got;
    return true;
}

static inline void marvel_xbox_owned_cooked_close(void *ctx,void *handle)
{
    MarvelXboxOwnedCookedFiles *o=ctx;
    if (!o || !o->open_file || handle!=o->open_file) return;
    if (fclose(o->open_file)!=0) o->io_failed=true;
    o->open_file=NULL;
}

/* Pass one retained, initially zero stream owner with a real nonzero
 * compressed byte budget. Existing close callback is void; the caller
 * must also check io_failed before treating completion as publishable.
 * No writes, resource fallback, stub data, decompression, or room adoption. */
static inline MarvelCookedFileOps marvel_xbox_owned_cooked_ops(MarvelXboxOwnedCookedFiles *owner)
{
    return (MarvelCookedFileOps){owner,marvel_xbox_owned_cooked_open,
                                marvel_xbox_owned_cooked_pull,marvel_xbox_owned_cooked_close};
}

#endif
