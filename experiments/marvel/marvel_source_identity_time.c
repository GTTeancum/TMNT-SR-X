#include "marvel_source_identity_time.h"
#include "marvel_source_sha256.h"
#include <string.h>
#include <time.h>
#include <stdio.h>
#ifdef TMNX_XBOX
#include <windows.h>
#endif
#define TICKS_1601 INT64_C(504911232000000000)
#define TICKS_PER_SEC INT64_C(10000000)
#ifndef TMNX_XBOX
/* Gregorian civil date to .NET local tick day; actual localtime() is
 * the host OS timezone, not an inferred offset from chat/session. */
static bool civil_days(const struct tm*t,int64_t*out)
{
    int y=t->tm_year+1900,m=t->tm_mon+1,d=t->tm_mday;
    if(y<1||y>9999||m<1||m>12||d<1||d>31)return false;
    static const int offs[]={0,31,59,90,120,151,181,212,243,273,304,334};
    int prior=y-1;
    bool leap=y%4==0&&(y%100!=0||y%400==0);
    *out=(int64_t)prior*365+prior/4-prior/100+prior/400+offs[m-1]+(leap&&m>2)+d-1;
    return true;
}
#endif
bool marvel_source_local_datetime_ticks(void*u,int64_t*out)
{
    (void)u;if(!out)return false;
#ifdef TMNX_XBOX
    FILETIME utc,local;GetSystemTimeAsFileTime(&utc);
    if(!FileTimeToLocalFileTime(&utc,&local))return false;
    uint64_t v=((uint64_t)local.dwHighDateTime<<32)|local.dwLowDateTime;
    if(v>(uint64_t)(INT64_MAX-TICKS_1601))return false;
    *out=(int64_t)v+TICKS_1601;return true;
#else
    struct timespec ts;if(timespec_get(&ts,TIME_UTC)!=TIME_UTC)return false;
    struct tm*t=localtime(&ts.tv_sec);int64_t days;
    if(!t||!civil_days(t,&days))return false;
    *out=(days*86400+t->tm_hour*3600+t->tm_min*60+t->tm_sec)*TICKS_PER_SEC+ts.tv_nsec/100;
    return true;
#endif
}
static bool native_entropy(uint8_t b[16])
{
#ifdef TMNX_XBOX
    FILETIME t;LARGE_INTEGER q;
    GetSystemTimeAsFileTime(&t);if(!QueryPerformanceCounter(&q))return false;
    uint64_t ticks=((uint64_t)t.dwHighDateTime<<32)|t.dwLowDateTime;
    uint64_t perf=(uint64_t)q.QuadPart;memcpy(b,&ticks,8);memcpy(b+8,&perf,8);return true;
#else
    FILE*f=fopen("/dev/urandom","rb");if(!f)return false;
    bool ok=fread(b,1,16,f)==16;fclose(f);return ok;
#endif
}
bool marvel_source_new_guid(void*u,MarvelCookedGuid*out)
{
    MarvelSourceNewGuidOwner*o=u;
    if(!o||!out||!o->source_session||!o->durable_serial||!o->guid_exists)return false;
    for(unsigned trial=0;trial<16;++trial){
        uint64_t serial=0;
        if(o->next_source_serial){if(!o->next_source_serial(o->ctx,&serial)||!serial)return false;}
        else{if(*o->durable_serial==UINT64_MAX)return false;serial=++*o->durable_serial;}
        uint8_t b[40]={0},sha[32];
        memcpy(b,"MCI-GUID",8);
        memcpy(b+8,&o->source_session,8);memcpy(b+16,&serial,8);
        if(!native_entropy(b+24))return false;
        marvel_source_sha256(b,sizeof b,sha);
        MarvelCookedGuid g;memcpy(g.identity,sha,16);
        /* MarvelCookedGuid uses textual byte order, not .NET memory
         * endian layout. Version nibble position6, variant position8. */
        g.identity[6]=(uint8_t)((g.identity[6]&15)|64);
        g.identity[8]=(uint8_t)((g.identity[8]&63)|128);
        bool exists;if(!o->guid_exists(o->ctx,g,&exists))return false;
        if(!exists){*out=g;return true;}
    }
    return false;
}
