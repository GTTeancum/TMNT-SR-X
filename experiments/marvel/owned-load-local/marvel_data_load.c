#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <hal/video.h>
#include <hal/debug.h>
#include "marvel_owned_files.h"
#include "cooked_stage_list.h"

#define MARVEL_LIMIT (2u * 1024u * 1024u)
static uint8_t decoded_bytes[MARVEL_LIMIT];
static uint8_t read_window[4096];
static const uint8_t stage_key[] = "Stages/StageData";
static const char relative_name[] = "Stages/StageData.zpbn";
/* Preserve legacy offsets 0..12. Appended fields describe catalog identity,
 * parser issue offset and compressed stream owner, never level residency. */
volatile uint32_t marvel_smoke_record[17];
enum { SMOKE_TAG=0x4d415256u, SMOKE_BOOT=0x424f4f54u,
       SMOKE_OK=0x4c4f4144u, SMOKE_BAD=0x4641494cu };
typedef struct {
    size_t rows, room_count, stage01_matches, stage01_ordinal;
    int32_t first_index;
} BootLoad;

static bool path_is(MarvelCookedBytes b,const char *name)
{
    if (!b.data || b.size!=strlen(name)) return false;
    for (size_t i=0;i<b.size;++i) {
        const uint8_t a=b.data[i]=='\\' ? '/' : b.data[i];
        if (a!=(uint8_t)name[i]) return false;
    }
    return true;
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
    /* Do not confuse a catalog row with a native Stage instance. Match
     * the retail New York Story room and illustration together. */
    MarvelCookedBytes room={0};
    if (row->game_stage && row->index==1 &&
        marvel_cooked_string_equals(row->name,"Stage01") && row->room_count==1 &&
        marvel_cooked_stage_room_at(row,0,&room) &&
        path_is(room,"Level/Scene2d/Level01/Level01") &&
        path_is(row->intro,"Cutscenes/Level01Illustration/Intro")) {
        load->stage01_ordinal=ordinal;
        ++load->stage01_matches;
    }
    ++load->rows;
    return true;
}

int main(void)
{
    MarvelXboxOwnedFiles owner={.compressed_limit=MARVEL_LIMIT};
    BootLoad load={.stage01_ordinal=SIZE_MAX};
    char path[sizeof relative_name];
    MarvelCookedBytes decoded={0};
    MarvelCookedContentObservation observed={0};
    const MarvelCookedFileOps files=marvel_xbox_owned_file_ops(&owner);
    const MarvelCookedStageListOps stage={.ctx=&load,.stage=record_row};
    MarvelCookedStageListIssue issue={0};
    marvel_smoke_record[0]=SMOKE_TAG; marvel_smoke_record[1]=SMOKE_BOOT;
    marvel_smoke_record[14]=UINT32_MAX;

    XVideoSetMode(640,480,32,REFRESH_DEFAULT);
    debugPrint("Marvel copied TMNT: booted\n");
    const MarvelCookedContentStatus read=marvel_cooked_open_typed_observed(
        (MarvelCookedBytes){stage_key,sizeof stage_key-1},&files,path,sizeof path,
        decoded_bytes,sizeof decoded_bytes,read_window,sizeof read_window,&decoded,&observed);
    marvel_smoke_record[2]=(uint32_t)owner.bytes_read;
    marvel_smoke_record[8]=observed.inflate_attempted ? 1u : 0u;
    marvel_smoke_record[9]=observed.inflate_attempted ? (uint32_t)observed.inflate.reason : UINT32_MAX;
    marvel_smoke_record[10]=observed.inflate.has_zlib_result ? (uint32_t)observed.inflate.zlib_result : UINT32_MAX;
    marvel_smoke_record[11]=(uint32_t)observed.inflate.produced_in_budget;
    marvel_smoke_record[12]=(uint32_t)observed.inflate.buffered_compressed;
    marvel_smoke_record[16]=(owner.opened?1u:0u)|(owner.closed?2u:0u)|
                            (owner.close_ok?4u:0u)|(owner.eof?8u:0u)|
                            (owner.read_error?16u:0u)|(owner.budget_exceeded?32u:0u);
    if (read==MARVEL_COOKED_CONTENT_OK && owner.closed && owner.close_ok) {
        const MarvelCookedStageListResult parsed=marvel_cooked_stage_list_read(decoded,&stage,&issue);
        marvel_smoke_record[3]=(uint32_t)decoded.size;
        marvel_smoke_record[4]=(uint32_t)load.rows;
        marvel_smoke_record[5]=(uint32_t)load.first_index;
        marvel_smoke_record[6]=(uint32_t)load.room_count;
        marvel_smoke_record[7]=(uint32_t)parsed;
        marvel_smoke_record[13]=(uint32_t)load.stage01_matches;
        marvel_smoke_record[14]=(uint32_t)load.stage01_ordinal;
        marvel_smoke_record[15]=(uint32_t)issue.at;
        if (parsed==MARVEL_STAGE_LIST_OK && load.rows==16 && load.stage01_matches==1) {
            marvel_smoke_record[1]=SMOKE_OK;
            debugPrint("MARVEL CATALOG VERIFIED: StageData.zpbn\nFile %u B / decoded %u B / %u stages\nStage01 room and Intro matched\n",
                (unsigned)owner.bytes_read,(unsigned)decoded.size,(unsigned)load.rows);
        } else {
            marvel_smoke_record[1]=SMOKE_BAD;
            debugPrint("MARVEL CATALOG NOT VERIFIED: parser %d at %u\nRows %u / Stage01 matches %u\n",
                (int)parsed,(unsigned)issue.at,(unsigned)load.rows,(unsigned)load.stage01_matches);
        }
    } else {
        marvel_smoke_record[7]=(0x100u+(uint32_t)read)|(owner.close_ok?0:0x200u);
        marvel_smoke_record[1]=SMOKE_BAD;
        debugPrint("MARVEL DATA NOT LOADED: file %d, inflate %u\n",
            (int)read,(unsigned)marvel_smoke_record[9]);
    }
    for (;;) Sleep(250);
}
