#ifndef MARVEL_XBOX_OWNED_DISC_ROOT_H
#define MARVEL_XBOX_OWNED_DISC_ROOT_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <xboxkrnl/xboxkrnl.h>

/* Narrow Xbox disc-startup observation only. For an already launched XBE
 * on the real CdRom0 device, require the actual D: link to point to that
 * same native directory (with or without the final separator). Unsupported
 * path spellings, failed queries and other existing mounts refuse. No
 * drive modifications, alternate root, media/content authenticity or lease
 * proof. The caller keeps this same root/media held through the real reads. */
static inline bool marvel_xbox_current_disc_directory_is_d(void)
{
    static const char dvd[]="\\Device\\CdRom0";
    const ANSI_STRING *image=XeImageFileName;
    const size_t n=image->Length;
    if (!image->Buffer || n>image->MaximumLength || n>512u || n<=sizeof dvd ||
        memcmp(image->Buffer,dvd,sizeof dvd-1u) ||
        image->Buffer[sizeof dvd-1u]!='\\' || memchr(image->Buffer,0,n))
        return false;

    size_t dir=n;
    while (dir && image->Buffer[dir-1u]!='\\') --dir;
    if (dir<sizeof dvd || dir==n) return false;
    --dir;

    char queried[512];
    ANSI_STRING path;
    OBJECT_STRING target={.Length=0,.MaximumLength=sizeof queried,.Buffer=queried};
    OBJECT_ATTRIBUTES attributes;
    HANDLE handle;
    RtlInitAnsiString(&path,"\\??\\D:");
    InitializeObjectAttributes(&attributes,&path,OBJ_CASE_INSENSITIVE,NULL,NULL);
    if (!NT_SUCCESS(NtOpenSymbolicLinkObject(&handle,&attributes))) return false;

    const NTSTATUS status=NtQuerySymbolicLinkObject(handle,&target,NULL);
    const NTSTATUS closed=NtClose(handle);
    size_t length=target.Length;
    if (!NT_SUCCESS(status) || !NT_SUCCESS(closed) || target.Buffer!=queried ||
        length>sizeof queried || !length || memchr(queried,0,length))
        return false;
    if (queried[length-1u]=='\\') --length;
    return length==dir && memcmp(queried,image->Buffer,dir)==0;
}

#endif
