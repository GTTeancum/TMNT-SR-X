#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <hal/video.h>
#include <hal/debug.h>
#include "cooked_content_source.h"
#include "cooked_stage_list.h"

#define MARVEL_LIMIT (2u * 1024u * 1024u)
static uint8_t decoded_bytes[MARVEL_LIMIT];
static uint8_t read_window[4096];
static const uint8_t stage_key[] = "Stages/StageData";
static const char relative_name[] = "Stages/StageData.zpbn";
static const char exact_path[] = "D:/Marvel/Stages/StageData.zpbn";
volatile uint32_t marvel_smoke_record[13];
enum { SMOKE_TAG=0x4d415256u, SMOKE_BOOT=0x424f4f54u,
       SMOKE_OK=0x4c4f4144u, SMOKE_BAD=0x4641494cu };

extern FILE *tmnx_fopen(const char *, const char *);
typedef struct { size_t bytes_read, rows, room_count; int32_t first_index; bool close_ok; } BootLoad;
static bool open_owned_stage(void *ctx, const char *relative, void **stream)
{
    (void)ctx;
    if (strcmp(relative, relative_name) != 0) return false;
    FILE *f=tmnx_fopen(exact_path,"rb");
    if (!f) return false;
    *stream=f;
    return true;
}
static bool pull_owned_stage(void *ctx, void *stream, void *buf, size_t room, size_t *n)
{
    BootLoad *load=ctx;
    FILE *f=stream;
    size_t remaining=MARVEL_LIMIT-load->bytes_read;
    if (!remaining) {
        if (fgetc(f)!=EOF || ferror(f) || !feof(f)) return false;
        *n=0;
        return true;
    }
    if (room>remaining) room=remaining;
    *n=fread(buf,1,room,f);
    load->bytes_read+=*n;
    return !ferror(f) && (*n || feof(f));
}
static void close_owned_stage(void *ctx, void *stream)
{
    BootLoad *load=ctx;
    load->close_ok=fclose(stream)==0;
}
static bool record_row(void *ctx, size_t ordinal, const MarvelCookedStageRow *row)
{
    BootLoad *load=ctx;
    if (ordinal!=load->rows) return false;
    if (!ordinal) {
        if (!row->name.size) return false;
        load->first_index=row->index;
        load->room_count=row->room_count;
    }
    ++load->rows;
    return true;
}
int main(void)
{
    BootLoad load={0};
    char path[sizeof relative_name];
    MarvelCookedBytes decoded={0};
    MarvelCookedContentObservation observed={0};
    const MarvelCookedFileOps files={&load,open_owned_stage,pull_owned_stage,close_owned_stage};
    const MarvelCookedStageListOps stage={.ctx=&load,.stage=record_row};
    MarvelCookedStageListIssue issue={0};
    marvel_smoke_record[0]=SMOKE_TAG; marvel_smoke_record[1]=SMOKE_BOOT;

    XVideoSetMode(640,480,32,REFRESH_DEFAULT);
    debugPrint("Marvel copied TMNT: booted\n");
    const MarvelCookedContentStatus read=marvel_cooked_open_typed_observed(
        (MarvelCookedBytes){stage_key,sizeof stage_key-1},&files,path,sizeof path,
        decoded_bytes,sizeof decoded_bytes,read_window,sizeof read_window,&decoded,&observed);
    marvel_smoke_record[2]=(uint32_t)load.bytes_read;
    marvel_smoke_record[8]=observed.inflate_attempted ? 1u : 0u;
    marvel_smoke_record[9]=observed.inflate_attempted ? (uint32_t)observed.inflate.reason : UINT32_MAX;
    marvel_smoke_record[10]=observed.inflate.has_zlib_result ? (uint32_t)observed.inflate.zlib_result : UINT32_MAX;
    marvel_smoke_record[11]=(uint32_t)observed.inflate.produced_in_budget;
    marvel_smoke_record[12]=(uint32_t)observed.inflate.buffered_compressed;
    if (read==MARVEL_COOKED_CONTENT_OK && load.close_ok) {
        const MarvelCookedStageListResult parsed=marvel_cooked_stage_list_read(decoded,&stage,&issue);
        marvel_smoke_record[3]=(uint32_t)decoded.size;
        marvel_smoke_record[4]=(uint32_t)load.rows;
        marvel_smoke_record[5]=(uint32_t)load.first_index;
        marvel_smoke_record[6]=(uint32_t)load.room_count;
        marvel_smoke_record[7]=(uint32_t)parsed;
        if (parsed==MARVEL_STAGE_LIST_OK && load.rows) {
            marvel_smoke_record[1]=SMOKE_OK;
            debugPrint("MARVEL DATA LOADED: StageData.zpbn\nFile %u B / decoded %u B / %u stages\n",
                (unsigned)load.bytes_read,(unsigned)decoded.size,(unsigned)load.rows);
        } else {
            marvel_smoke_record[1]=SMOKE_BAD;
            debugPrint("MARVEL DATA NOT VERIFIED: parser %d at %u\n",(int)parsed,(unsigned)issue.at);
        }
    } else {
        marvel_smoke_record[7]=(0x100u+(uint32_t)read)|(load.close_ok?0:0x200u);
        marvel_smoke_record[1]=SMOKE_BAD;
        debugPrint("MARVEL DATA NOT LOADED: file %d, inflate %u\n",
            (int)read,(unsigned)marvel_smoke_record[9]);
    }
    for (;;) Sleep(250);
}
