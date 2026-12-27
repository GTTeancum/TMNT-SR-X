#ifndef MARVEL_PROLOGUE_RUSHER_CONTENT_SOURCE_H
#define MARVEL_PROLOGUE_RUSHER_CONTENT_SOURCE_H
#include "marvel_prologue_diagnostic_enemy_root.h"
#include "cooked_animation_read.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueRusherContent MarvelPrologueRusherContent;
typedef enum {MRC_SELECT=1,MRC_REPLACEMENT,MRC_NOTICE,MRC_DLC,MRC_BINARY,MRC_READ,MRC_DONE} MarvelRusherContentVisit;
typedef struct MarvelRusherSourceAnchor {MarvelCookedBytes key;float x,y;} MarvelRusherSourceAnchor;
typedef struct MarvelRusherSourceBox {MarvelCookedRect rect;MarvelCookedBytes name;} MarvelRusherSourceBox;
typedef struct MarvelRusherSourceFrame {
 uint64_t id,lists[4],dicts[3];
 MarvelCookedFrame value;
 MarvelRusherSourceAnchor anchors[16];
 MarvelRusherSourceBox boxes[2][16];
 MarvelCookedFrameMessage messages[5];
 uint64_t message_ids[5],sound_ids[5];
 const MarvelOriginalBinaryReader*message_readers[5];
 MarvelCookedBytes sound_id_value[5];
 int sound_id_index[5];
 unsigned custom_ctor_type[5];
 unsigned message_ctor;
 unsigned anchor_count,box_count[2],message_count;
 bool read;
} MarvelRusherSourceFrame;
typedef struct MarvelRusherSourceClip {
 uint64_t id,frames_id;
 MarvelCookedClip value;
 unsigned first_frame,frame_count;
 bool read;
} MarvelRusherSourceClip;
typedef struct MarvelRusherSourceAnimator {
 uint64_t id,collections[5];
 MarvelCookedAnimatorMeta meta;
 MarvelCookedAnimatorPaletteSource palette;
 MarvelRusherSourceClip clips[8];
 MarvelRusherSourceFrame frames[65];
 MarvelCookedBytes filename;
 unsigned clip_ctor,clip_count,frame_ctor,frame_count,messages;
 bool shader_palette_enabled,read;
} MarvelRusherSourceAnimator;
typedef struct MarvelRusherContentOps {
 void*ctx;
 /* Actual prior complete typed manager dictionary/stack, not raw cache or
    first early Global row. Same actual Scene ObjectCacheItem. */
 bool(*owns_coverage)(void*,const MarvelPrologueRusherContent*,MarvelProductContentContext,const MarvelSourceObjectCache*);
 bool(*owns_scene_item)(void*,const MarvelPrologueRusherContent*,const MarvelSourceObjectCacheItem*,uint64_t);
 /* Exact original source visits: manager/names, AssetPack, notice, DLC,
    manifest .zpbn, DONE. Root must actually dispatch, not infer. */
 bool(*visit)(void*,const MarvelPrologueRusherContent*,MarvelRusherContentVisit);
} MarvelRusherContentOps;
struct MarvelPrologueRusherContent {
 const MarvelRusherContentOps*ops;
 MarvelPrologueDiagnosticEnemyRoot*enemy;
 const MarvelSourceObjectCacheItem*scene_item;
 const MarvelDiagnosticRusher*rusher;
 const MarvelDiagnosticRusherRead*read;
 const MarvelOriginalBinaryReader*reader;
 MarvelProductContentContext manager;
 MarvelSourceObjectCache*cache;
 MarvelSourceObjectCacheItem*item;
 MarvelPrologueNamedContentFile file;
 MarvelRusherSourceAnimator data;
 MarvelRusherContentVisit visit;
 unsigned saved_scope;
 bool prepared,locked,failed,complete;
};
bool marvel_prologue_rusher_content_prepare(MarvelPrologueRusherContent*,const MarvelRusherContentOps*,MarvelPrologueDiagnosticEnemyRoot*,const MarvelSourceObjectCacheItem*);
bool marvel_prologue_rusher_content_load(MarvelPrologueRusherContent*,const MarvelDiagnosticRusher*,MarvelDiagnosticRusherRead*,MarvelCookedBytes,bool,bool,MarvelDiagnosticRusherAnimatorData*);
bool marvel_prologue_rusher_content_owns(const MarvelPrologueRusherContent*,const MarvelDiagnosticRusher*,const MarvelDiagnosticRusherRead*,const MarvelDiagnosticRusherAnimatorData*);
#endif
#endif
