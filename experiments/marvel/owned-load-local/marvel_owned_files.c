#include "marvel_owned_files.h"
#include <string.h>

extern FILE *tmnx_fopen(const char *, const char *);

static bool relative_path(const char *relative, char path[512])
{
    static const char root[]="D:/Marvel/";
    if (!relative || !relative[0]) return false;
    size_t n=strlen(relative);
    if (n<=5 || n>512-sizeof root || strcmp(relative+n-5,".zpbn"))
        return false;
    /* The upstream cooked source already validates logical keys. Retain
     * the independent disc-root boundary even if a different caller uses
     * these callbacks; accept only its slash-normalized relative names. */
    size_t start=0;
    for (size_t i=0;i<=n;++i) {
        const unsigned char a=(unsigned char)relative[i];
        if (a=='/' || !a) {
            const size_t count=i-start;
            if (!count || (!a && count<=5) || (count==1 && relative[start]=='.') ||
                (count==2 && relative[start]=='.' && relative[start+1]=='.'))
                return false;
            start=i+1;
        } else if (a<32u || a>=127u || a=='\\' || a==':' || a=='*' ||
                   a=='?' || a=='"' || a=='<' || a=='>' || a=='|')
            return false;
    }
    memcpy(path,root,sizeof root-1);
    memcpy(path+sizeof root-1,relative,n+1);
    return true;
}

static bool open_owned(void *ctx, const char *relative, void **stream)
{
    MarvelXboxOwnedFiles *o=ctx;
    char path[512];
    if (!o || !stream || o->active) return false;
    *stream=NULL;
    o->opened=o->closed=o->close_ok=o->eof=o->read_error=o->budget_exceeded=false;
    o->bytes_read=0;
    if (!o->compressed_limit || !relative_path(relative,path)) return false;
    FILE *f=tmnx_fopen(path,"rb");
    if (!f) return false;
    o->opened=true;
    o->active=f;
    *stream=f;
    return true;
}

static bool pull_owned(void *ctx, void *stream, void *buf, size_t room, size_t *n)
{
    MarvelXboxOwnedFiles *o=ctx;
    if (!o || !o->active || stream!=o->active || !buf || !room || !n ||
        o->bytes_read>o->compressed_limit)
        return false;
    *n=0;
    /* nxdk's pinned PDCLib marks a new fread/fgetc on an already-EOF
     * stream as EBADF + ERRORFLAG. A previous clean EOF is authoritative
     * for this read-only disc visit; return it again without a second
     * stdio operation. An actual earlier read error still rejects. */
    if (o->eof) return !o->read_error;
    FILE *f=o->active;
    const size_t remaining=o->compressed_limit-o->bytes_read;
    if (!remaining) {
        /* EOF at an exact budget is valid, but no additional compressed
         * byte may be silently admitted. A probe byte is never decoded. */
        if (fgetc(f)!=EOF) {
            o->budget_exceeded=true;
            return false;
        }
        o->eof=feof(f)!=0;
        o->read_error=ferror(f)!=0 || !o->eof;
        return !o->read_error;
    }
    if (room>remaining) room=remaining;
    *n=fread(buf,1,room,f);
    o->bytes_read+=*n;
    o->eof=feof(f)!=0;
    o->read_error=ferror(f)!=0 || (!*n && !o->eof);
    return !o->read_error;
}

static void close_owned(void *ctx, void *stream)
{
    MarvelXboxOwnedFiles *o=ctx;
    if (!o || !o->active || stream!=o->active) return;
    o->close_ok=fclose(o->active)==0;
    o->closed=true;
    o->active=NULL;
}

static bool visit_ok(void *ctx)
{
    const MarvelXboxOwnedFiles *o=ctx;
    return o && o->opened && o->closed && o->close_ok && o->eof && !o->active &&
           !o->read_error && !o->budget_exceeded;
}

MarvelCookedFileOps marvel_xbox_owned_file_ops(MarvelXboxOwnedFiles *o)
{
    return (MarvelCookedFileOps){.ctx=o,.open_relative=open_owned,.pull=pull_owned,
                                .close=close_owned,.visit_ok=visit_ok};
}
