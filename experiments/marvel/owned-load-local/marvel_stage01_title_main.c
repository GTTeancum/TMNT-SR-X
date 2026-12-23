#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "marvel_stage01_title_native_draw.h"
#include "tmnx-original-pad.h"
#include "pal.h"
#ifdef MARVEL_POPUP_VISUAL_GATE_BUILD
#include "marvel_stage01_popup_native_draw.h"
#include "marvel_source_sha256.h"
#include "data.h"
static MarvelPopupNativeDraw *popup;
static bool popup_manifest(MarvelCookedBytes *out){
    static const uint8_t expected[]={0xd4,0x52,0xa6,0x57,0x82,0xe0,0xcc,0xa7,0x11,0xe4,0xe7,0x4c,0xef,0x62,0x8d,0x89,0x2e,0xa8,0xf5,0xbe,0xc9,0x9b,0xb4,0x9e,0x67,0x0b,0x81,0x20,0x27,0x2d,0xf7,0x9b};
    size_t n=0;void *p=dataReadFile("manifest/PopupTextures.mmtx",&n);uint8_t sha[32];
    if(!p||!n){free(p);return false;}marvel_source_sha256(p,n,sha);
    if(memcmp(sha,expected,sizeof sha)){free(p);return false;}*out=(MarvelCookedBytes){p,n};return true;
}
#endif
#ifndef MARVEL_TITLE_ART_MANIFEST_SHA
#error Supply independently verified native frontend art manifest digest.
#endif
#ifndef MARVEL_TITLE_DEFAULT_FONT_SHA
#error Supply independently verified native default font manifest digest.
#endif
#ifndef MARVEL_TITLE_AVERAGEJOE_SHA
#error Supply independently verified native AverageJoe font manifest digest.
#endif
#ifndef MARVEL_TITLE_GROUNDHOG_SHA
#error Supply independently verified native Groundhog font manifest digest.
#endif
/* Separate native guest scoped title visual proof, not an invented
 * full MenuContext/Game.Init or accepted legal/user input state. */
#ifdef MARVEL_POPUP_VISUAL_GATE_BUILD
volatile uint32_t marvel_smoke_record[50];
#else
volatile uint32_t marvel_smoke_record[40];
#endif
static MarvelTitleContentOwner *content;
static MarvelTitleNativeDraw *draw;
static uint64_t serial;
static void report_content(void)
{
    if(!content)return;
    marvel_smoke_record[3]=content->step;marvel_smoke_record[4]=(uint32_t)content->count;
    marvel_smoke_record[5]=content->assets_loaded;marvel_smoke_record[6]=content->fonts_initialized;
    marvel_smoke_record[7]=content->localized_tables;marvel_smoke_record[8]=(uint32_t)content->main_menu.count;
    marvel_smoke_record[9]=(uint32_t)content->main_menu.field_count;
    marvel_smoke_record[10]=content->native_language;marvel_smoke_record[11]=(uint32_t)content->language;
    marvel_smoke_record[12]=(uint32_t)content->engine.logical_resolution[0];
    marvel_smoke_record[13]=(uint32_t)content->engine.logical_resolution[1];
    marvel_smoke_record[14]=content->prepared?1u:0u;
}
int main(void)
{
    marvel_smoke_record[0]=0x4d415256u;marvel_smoke_record[1]=0x424f4f54u;
    marvel_smoke_record[2]=1;
    gfxInitDefault();
    if(!aptMainLoop()||!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)||!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))goto failed;
    C2D_Prepare();if(!palInit())goto failed;marvel_smoke_record[2]=2;
    content=calloc(1,sizeof *content);draw=calloc(1,sizeof *draw);
    if(!content||!draw)goto failed;
    const char*font_sha[]={MARVEL_TITLE_DEFAULT_FONT_SHA,MARVEL_TITLE_AVERAGEJOE_SHA,MARVEL_TITLE_GROUNDHOG_SHA};
    bool ready=marvel_stage01_title_content_prepare(content,&serial,MARVEL_TITLE_ART_MANIFEST_SHA,font_sha);
    report_content();if(!ready)goto failed;
    marvel_smoke_record[2]=3;
    /* Exact original Assembly.GetName().Version retained from the source
     * assembly metadata (MainMenu #1878), not a guessed current build version. */
    static const char original_version[]="1.0.0.12208";
    bool drawn=marvel_stage01_title_native_draw(draw,content,(MarvelCookedBytes){(const uint8_t*)original_version,sizeof original_version-1u});
    marvel_smoke_record[15]=draw->step;marvel_smoke_record[16]=draw->visible_controls;
    marvel_smoke_record[17]=draw->accepted?1u:0u;marvel_smoke_record[18]=draw->drawn_animation_controls;
    marvel_smoke_record[19]=draw->drawn_text_controls;marvel_smoke_record[20]=draw->drawn_lines;
    marvel_smoke_record[21]=draw->nonclear_pixels;marvel_smoke_record[22]=draw->rgba_checksum;
    marvel_smoke_record[23]=draw->logical_width;marvel_smoke_record[24]=draw->logical_height;
    if(!drawn)goto failed;
    /* Observe one real native actual HID scan, not a test key injection.
     * No source player/controller selection or EULA acceptance follows. */
    hidScanInput();TmnxOriginalPadSample p={0};const bool native_scan=tmnxOriginalPadRead(0,&p);
    marvel_smoke_record[25]=native_scan?1u:0u;marvel_smoke_record[26]=(uint32_t)p.scan_epoch;
    marvel_smoke_record[27]=p.attached;marvel_smoke_record[28]=(uint32_t)p.attachment_generation;
    marvel_smoke_record[29]=p.current.buttons;marvel_smoke_record[30]=p.previous.buttons;
    marvel_smoke_record[31]=0; /* no participant */
    marvel_smoke_record[32]=0; /* no consent */
    marvel_smoke_record[33]=0; /* no complete source context entered */
    marvel_smoke_record[34]=0; /* no mounted room */
#ifdef MARVEL_POPUP_VISUAL_GATE_BUILD
    /* Separate actual source legal VISUAL projection only; do not call
     * source user-flow acceptance, mutate SaveGame, or dispatch inputs. */
    marvel_smoke_record[40]=0x50555031u; /* PUP1 live pending */
    MarvelCookedBytes manifest={0};popup=calloc(1,sizeof *popup);
    if(popup)popup->guest_progress=&marvel_smoke_record[42];
    bool projected=popup&&popup_manifest(&manifest)&&marvel_stage01_popup_native_draw(popup,draw,manifest);
    marvel_smoke_record[40]=0x50555031u; /* PUP1 */
    marvel_smoke_record[41]=projected?1u:2u;
    if(popup){marvel_smoke_record[42]=popup->step;marvel_smoke_record[43]=popup->drawn_dialogs;
      marvel_smoke_record[44]=popup->drawn_boxes;marvel_smoke_record[45]=popup->drawn_labels;
      marvel_smoke_record[46]=popup->drawn_cursor;marvel_smoke_record[47]=popup->nonclear_pixels;
      marvel_smoke_record[48]=popup->rgba_checksum;marvel_smoke_record[49]=0; /* no consent */}
    free((void*)manifest.data);if(!projected)goto failed;
#endif
    marvel_smoke_record[2]=4;marvel_smoke_record[1]=0x4c4f4144u;
    for(;;){svcSleepThread(100000000LL);}
failed:
    report_content();marvel_smoke_record[1]=0x4641494cu;
    for(;;){svcSleepThread(100000000LL);}
}
