/* Standalone actual source visual diagnostic, never user navigation/consent. */
#include <3ds.h>
#include "marvel_stage01_frontend_scope_native_frame.h"
#include "tmnx-original-pad.h"
#include "tmnx-original-save-slot.h"
#include "marvel_source_sha256.h"
#include "pal.h"
#include "data.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#ifndef MARVEL_FRONTEND_SCOPE_ART_SHA
#error Supply actual approved scope art manifest SHA.
#endif
#ifdef MARVEL_FRONTEND_SCOPE_CHARACTER_BUILD
#define IS_CHARACTER true
#else
#define IS_CHARACTER false
#endif
enum {MB=1024*1024};
/* Source original font-list order verified in Global/Fonts. Capacities
 * admit complete original 2.36MB font source; source GPU budget is a
 * limit not eager allocation. Only reached pinned original glyph tiles
 * become resident in the actual standalone guest frame. */
static const MarvelFrontendFontManifestSpec fonts_spec[]={
 {"manifest/ScopeFontNutshellNews.mfnb","364d02242c23cb990a27ec3bf4e075af7894a5db4e009f3e0cc674996c09bc9a",3*MB,5*MB},
 {"manifest/ScopeFontHUDNumbers.mfnb","1a9e5de16d14f879d49e5de3beb422baefc968e106b97d1685402137e21cb7ff",8192,1*MB},
 {"manifest/ScopeFontAverageJoe.mfnb","b09a27ce412dd7f018bd2530f644914a4c02253cd363483cf822e07b4a2b81a2",3*MB,6*MB},
 {"manifest/ScopeFontGroundhog.mfnb","d3728e72fb6ee8537cf59d0736b4874ac7a1d18bf314764c421abf57a6a16941",3*MB,6*MB},
 {"manifest/ScopeFontPommeTilt.mfnb","b09bb4aa3a801928a2f085bdd78ed897ac9509f48ef7a0121c3e6356196a84b7",3*MB,3*MB},
 {"manifest/ScopeFontPommeTiltThin.mfnb","6cfefe076e58c72d3d41498d9ebd2d3d02de0839ede7fa63709580479e981281",3*MB,3*MB},
 {"manifest/ScopeFontRivet.mfnb","f20bc679528e2e4eb28c3d035e603477247cd65a3aee16040ccdacce5b188acb",3*MB,8*MB},
 {"manifest/ScopeFontVirtue.mfnb","bc3e5a4b41f3e0cc087d9a2a15b5e6484b127370108fca2960885bdec621dbdf",3*MB,6*MB}
};
static const char controller_sha[]="98a85173f06e8e6f29d8b2dbf2a5eae2d8a0195338460a455b69de47a0c21873";
static const char menu_sha[]="d452a65782e0cca711e4e74cef628d892ea8f5bec99bb49e670b8120272df79b";
volatile uint32_t marvel_smoke_record[72];
static MarvelFrontendScopeDiscOwner *disc;
static MarvelFrontendScopeDataOwner *source;
static MarvelFrontendFontStreamOwner *fonts;
static MarvelFrontendRawContentOwner *raw;
static MarvelNativeMenuTextureOwner *menu;
static MarvelNativeControllerOwner *controller;
static MarvelFrontendScopeNativeFrame *frame;
static uint64_t serial;
#ifdef MARVEL_FRONTEND_SCOPE_PREPARE_TRACE
extern volatile uint32_t gMarvelFrontendScopePrepareTrace[8];
#endif
static bool manifest(const char*path,const char*sha,MarvelCookedBytes*out){
    if(!path||!sha||strlen(sha)!=64||!out)return false;
    uint8_t expected[32],actual[32];
    for(size_t i=0;i<32;++i){
        unsigned v=0;for(size_t j=0;j<2;++j){char c=sha[2*i+j];unsigned a;
            if(c>='0'&&c<='9')a=c-'0';else if(c>='a'&&c<='f')a=c-'a'+10;else return false;
            v=v*16+a;
        }expected[i]=(uint8_t)v;
    }
    size_t n=0;void*b=dataReadFile(path,&n);
    if(!b||!n){free(b);return false;}marvel_source_sha256(b,n,actual);
    if(memcmp(expected,actual,32)){free(b);return false;}*out=(MarvelCookedBytes){b,n};return true;
}
static bool ui(uint64_t generation){
    if(!IS_CHARACTER)return true;
    MarvelCookedBytes c={0},m={0};
    bool ok=manifest("manifest/ScopeController.mcbt",controller_sha,&c)&&manifest("manifest/ScopeMenu.mmtx",menu_sha,&m)&&
        marvel_native_controller_prepare(controller,c,generation)&&marvel_native_menu_texture_prepare(menu,m,generation)&&
        marvel_frontend_raw_content_prepare(raw,controller,menu,"D:/Marvel",generation)&&marvel_native_controller_init(controller,&raw->content);
    free((void*)c.data);free((void*)m.data);return ok;
}
static void report(void){
#ifdef MARVEL_FRONTEND_SCOPE_PREPARE_TRACE
    for(unsigned i=0;i<8;++i)marvel_smoke_record[64+i]=gMarvelFrontendScopePrepareTrace[i];
#endif
    if(disc){
        marvel_smoke_record[4]=disc->phase;marvel_smoke_record[5]=(uint32_t)disc->count;
        marvel_smoke_record[6]=(uint32_t)disc->loaded_animations;marvel_smoke_record[7]=(uint32_t)disc->loaded_localizations;
        marvel_smoke_record[8]=disc->native_language;marvel_smoke_record[9]=(uint32_t)disc->source_language;
        marvel_smoke_record[10]=disc->ready;
    }
    if(source){
        marvel_smoke_record[11]=source->phase;marvel_smoke_record[12]=(uint32_t)source->character_count;
        marvel_smoke_record[13]=(uint32_t)source->catalog.count;marvel_smoke_record[14]=(uint32_t)source->stage_catalog.count;
        marvel_smoke_record[15]=source->inventory_complete;marvel_smoke_record[16]=source->ready;
        marvel_smoke_record[17]=source->save.save.loaded;marvel_smoke_record[18]=source->save.save.ready;
        marvel_smoke_record[19]=source->save.visual_readonly;marvel_smoke_record[20]=source->save.save.accepted_eula;
        marvel_smoke_record[21]=source->save.save.used;marvel_smoke_record[22]=source->save.save.request_save;
        marvel_smoke_record[23]=source->save.save.save_disabled;marvel_smoke_record[24]=source->stage_catalog.selected!=0;
        marvel_smoke_record[25]=source->input.visual_readonly;marvel_smoke_record[26]=source->input.controller!=NULL;
        marvel_smoke_record[27]=source->input.gameplay!=NULL;marvel_smoke_record[28]=source->display_controller.ready;
        marvel_smoke_record[29]=(uint32_t)source->scope.item_count;
        marvel_smoke_record[30]=source->scope.visual_stage?(uint32_t)source->scope.visual_stage->occurrence.row.index:UINT32_MAX;
        unsigned locked=0,selected=0,completed=0;
        for(size_t i=0;i<source->scope.item_count;++i){locked+=source->scope.items[i].locked;selected+=source->scope.items[i].selected;completed+=source->scope.items[i].completed;}
        marvel_smoke_record[31]=locked;marvel_smoke_record[32]=selected;marvel_smoke_record[33]=completed;
        marvel_smoke_record[34]=(uint32_t)source->scope.source_max_players;marvel_smoke_record[35]=(uint32_t)source->input.record_count;
    }
    if(fonts){marvel_smoke_record[36]=(uint32_t)fonts->verified_fonts;marvel_smoke_record[37]=(uint32_t)fonts->verified_pages;marvel_smoke_record[38]=fonts->ready;}
    if(raw){marvel_smoke_record[39]=(uint32_t)raw->loaded;marvel_smoke_record[40]=(uint32_t)raw->visits;}
    if(controller){marvel_smoke_record[41]=(uint32_t)controller->live_count;marvel_smoke_record[42]=(uint32_t)controller->visit_count;}
    if(frame){
        marvel_smoke_record[43]=frame->phase;marvel_smoke_record[44]=frame->ready;marvel_smoke_record[45]=frame->completed;
        marvel_smoke_record[46]=frame->logical_width;marvel_smoke_record[47]=frame->logical_height;
        marvel_smoke_record[48]=frame->nonclear_pixels;marvel_smoke_record[49]=frame->rgba_checksum;
        marvel_smoke_record[50]=(uint32_t)frame->display.drawn_text;marvel_smoke_record[51]=(uint32_t)frame->display.drawn_animated;
        marvel_smoke_record[52]=(uint32_t)frame->display.drawn_lines;marvel_smoke_record[53]=(uint32_t)frame->display.drawn_panels;
        marvel_smoke_record[54]=(uint32_t)frame->display.grid.count;
    }
}
int main(void){
    marvel_smoke_record[0]=0x4d415256u;marvel_smoke_record[1]=0x424f4f54u;marvel_smoke_record[2]=1;
    marvel_smoke_record[3]=IS_CHARACTER?0x48455231u:0x4d415031u; /* HER1 or MAP1 */
    gfxInitDefault();
    if(!aptMainLoop()||!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)||!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))goto failed;
    C2D_Prepare();if(!palInit())goto failed;
    marvel_smoke_record[2]=2;
    disc=calloc(1,sizeof *disc);source=calloc(1,sizeof *source);fonts=calloc(1,sizeof *fonts);frame=calloc(1,sizeof *frame);
    if(IS_CHARACTER){raw=calloc(1,sizeof *raw);menu=calloc(1,sizeof *menu);controller=calloc(1,sizeof *controller);}
    if(!disc||!source||!fonts||!frame||(IS_CHARACTER&&(!raw||!menu||!controller)))goto failed;
    unsigned long err=0;
    int present=tmnxOriginalSaveSlotProbe("gamesave.sav",0,0,&err);
    marvel_smoke_record[55]=(uint32_t)present;marvel_smoke_record[56]=err;
    if(present!=0||err!=ERROR_FILE_NOT_FOUND)goto failed;
    if(IS_CHARACTER){
        present=tmnxOriginalSettingsProbe("Settings.cfg",&err);
        marvel_smoke_record[57]=(uint32_t)present;marvel_smoke_record[58]=err;
        if(present!=0||err!=ERROR_FILE_NOT_FOUND)goto failed;
    }
    /* Actual native readonly diagnostic storage occurrence. No source save
     * created/written, source user legal acceptance never invoked. */
    uint64_t storage=++serial;
    if(!marvel_frontend_scope_disc_prepare(disc,&serial,"manifest/FrontendAssets.manb",MARVEL_FRONTEND_SCOPE_ART_SHA))goto failed;
    marvel_smoke_record[2]=3;report();
    hidScanInput();TmnxOriginalPadSample p={0};bool scan=tmnxOriginalPadRead(0,&p);
    marvel_smoke_record[59]=scan;marvel_smoke_record[60]=(uint32_t)p.scan_epoch;
    marvel_smoke_record[61]=p.attached;marvel_smoke_record[62]=p.current.buttons;marvel_smoke_record[63]=p.previous.buttons;
    if(!scan||!p.scan_epoch||p.attached)goto failed;
    if(!marvel_frontend_scope_data_prepare(source,&disc->data,&serial,disc->generation,storage,IS_CHARACTER))goto failed;
    marvel_smoke_record[2]=4;report();
    if(!marvel_frontend_font_stream_prepare(fonts,source->engine.font_list,disc->generation,fonts_spec,
        sizeof fonts_spec/sizeof fonts_spec[0],38*MB))goto failed;
    marvel_smoke_record[2]=5;report();
    if(!ui(disc->generation))goto failed;
    marvel_smoke_record[2]=6;report();
    if(!marvel_frontend_scope_native_frame_prepare(frame,disc,source,fonts,raw,menu,controller,&serial))goto failed;
    marvel_smoke_record[2]=7;report();
    if(!marvel_frontend_scope_native_frame_draw(frame,0.f))goto failed;
    /* Actual guest pixel result, scope proof only. No UI dispatch or joined player. */
    if(!marvel_frontend_scope_data_ready(source)||source->save.save.accepted_eula||source->save.save.used||source->save.save.request_save||
        source->save.save.ready||source->stage_catalog.selected||source->input.controller||source->input.gameplay)goto failed;
    report();marvel_smoke_record[2]=8;marvel_smoke_record[1]=0x4c4f4144u;
    for(;;)svcSleepThread(100000000LL);
failed:
    report();marvel_smoke_record[1]=0x4641494cu;
    for(;;)svcSleepThread(100000000LL);
}
