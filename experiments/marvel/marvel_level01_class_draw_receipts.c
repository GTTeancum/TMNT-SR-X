#include "marvel_level01_class_draw_receipts.h"
#include <string.h>
typedef struct {bool opacity,priority,shadow;float a;MarvelCookedBytes p;int type;} OriginalGlobals;
static bool engine(void*u,const MarvelCookedEngineSharedField*f)
{
    OriginalGlobals*g=u;
    if(!strcmp(f->name,"ShadowOpacity")){if(g->opacity||f->kind!=MARVEL_ENGINE_SHARED_F32||!isfinite(f->value.vector[0]))return false;g->opacity=true;g->a=f->value.vector[0];}
    else if(!strcmp(f->name,"ShadowPriority")){if(g->priority||f->kind!=MARVEL_ENGINE_SHARED_TEXT||!f->value.text.size)return false;g->priority=true;g->p=f->value.text;}
    return true;
}
static bool game(void*u,const MarvelCookedGlobalField*f)
{
    OriginalGlobals*g=u;
    if(!f->list&&!strcmp(f->owner,"GameSettings")&&!strcmp(f->name,"ShadowType")){if(g->shadow||f->kind!=MARVEL_GLOBAL_I32||f->width!=1)return false;g->shadow=true;g->type=f->u.ints[0];}
    return true;
}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool live(const MarvelLevel01ClassDrawReceipts*r)
{
    return r&&r->prepared&&r->proof&&r->proof->prepared&&!r->proof->failed&&!r->proof->room.failed&&r->proof->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
       !r->proof->room.scene_id&&r->package&&r->package->accepted&&r->proof->stage==r->draw.stage&&r->proof->room.scene==r->draw.room&&
       !r->draw.stage->marvelOriginalSourceCount&&!r->draw.room->marvelOriginalSourceCount;
}
static bool sprite(void*u,const Stage*s,size_t i,size_t ordinal)
{MarvelLevel01ClassDrawReceipts*r=u;return live(r)&&s==r->proof->stage&&i<5&&r->sprites[i]==ordinal+1;}
static bool animation(void*u,const Stage*s,size_t i,size_t ordinal)
{MarvelLevel01ClassDrawReceipts*r=u;return live(r)&&s==r->proof->stage&&i<60&&r->animations[i]==ordinal+1;}
static bool join(void*u,const Scene*s,size_t i,const LvlObject*row,const SceneObject*b)
{
    MarvelLevel01ClassDrawReceipts*r=u;return live(r)&&s==r->proof->room.scene&&i<r->package->receipts.placed.count&&
       r->ops->verify_class_actor_join(r->ops->ctx,s,i,row,b);
}
static MarvelLevel01ClassBasicEntry*entry(MarvelLevel01ClassDrawReceipts*r,const BasicAnim*b)
{
    if(!live(r)||!r->basics||!r->basics->prepared||r->basics->failed||!b)return NULL;
    for(size_t i=0;i<60;i++){MarvelLevel01ClassBasicEntry*e=r->basics->entries+i;if(e->constructed && &e->body==b)return e;}return NULL;
}
static bool owns_views(MarvelLevel01ClassDrawReceipts*r,MarvelLevel01ClassBasicEntry*e)
{return e&&r->basics->ops&&r->basics->ops->owns_actual_views(r->basics->ops->ctx,r->package,e->receipt,e->native_set,e->body_view,e->blob_view);}
static bool body(void*u,const BasicAnim*b,const MarvelStage01BasicReceipt*receipt,const AnimSet*view)
{
    MarvelLevel01ClassDrawReceipts*r=u;MarvelLevel01ClassBasicEntry*e=entry(r,b);
    return owns_views(r,e)&&e->receipt==receipt&&e->native_set==b->anim.set&&e->body_view==view&&view->blob==b->anim.set->blob;
}
static bool shadow(void*u,const BasicAnim*b,MarvelCookedBytes name,const AnimSet*view)
{
    MarvelLevel01ClassDrawReceipts*r=u;MarvelLevel01ClassBasicEntry*e=entry(r,b);
    return owns_views(r,e)&&e->blob_view==view&&eq(name,e->receipt->blob_animation);
}
static bool globals(void*u,const MarvelCookedPlayfield*p,MarvelCookedBytes priorities,MarvelCookedBytes shadow_priority,float opacity,int type)
{
    MarvelLevel01ClassDrawReceipts*r=u;
    return live(r)&&r->package->source->admitted&&p==&r->package->source->original.playfield&&eq(priorities,r->package->priorities)&&
       eq(shadow_priority,r->shadow_priority)&&opacity==r->shadow_opacity&&type==r->shadow_type;
}
bool marvel_level01_class_draw_receipts_prepare(MarvelLevel01ClassDrawReceipts*r,MarvelStage01ClassAdmissionProof*p,
    const MarvelLevel01VisualPackage*k,MarvelLevel01ClassBasicOwner*b,const MarvelLevel01ClassDrawReceiptOps*ops)
{
    if(!r||r->prepared||!p||!p->prepared||p->failed||p->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||p->room.scene_id||
       !k||!k->accepted||!k->source||!k->source->admitted||!k->catalog||!p->room.plan||p->room.plan->catalog!=k->catalog||
       p->room.plan->original!=&k->source->original||!k->artifacts.accepted||!b||!ops||!ops->owns_actual_stage_sheet||!ops->verify_class_actor_join||
       !p->stage||!p->stage->hdr||!p->stage->blob||!p->stage->sheets||!p->stage->animLive||!p->stage->sheetNames||
       p->stage->hdr->spriteCount!=5||p->stage->hdr->animCount!=60||p->stage->hdr->sheetCount!=8||
       p->stage_extent!=k->stage.size||memcmp(p->stage->blob,k->stage.data,k->stage.size)||
       !marvel_stage01_verify_paired_stage_metadata(&k->paired,&k->receipts.placed,&k->receipts.basics,k->appends,k->append_count))return false;
    OriginalGlobals g={0};MarvelCookedBootEngineSettings e;MarvelCookedStage01Globals gg;
    MarvelCookedEngineSharedOps eo={.ctx=&g,.field=engine};MarvelCookedGameSettingsOps go={.ctx=&g,.field=game};
    if(!marvel_cooked_boot_engine_settings_visit(k->source->visits[MARVEL_SOURCE_ENGINE].decoded,&eo,&e)||
       marvel_cooked_game_settings_read(k->source->visits[MARVEL_SOURCE_GAME].decoded,&go,&gg,NULL)!=MARVEL_GAME_SETTINGS_OK||
       !g.opacity||!g.priority||!g.shadow||g.type!=2||g.a<0||g.a>1)return false;
    for(size_t i=0;i<8;i++){const char*key=marvel_draw_native_string(p->stage,p->stage->sheetNames[i]);
      if(!key||!p->stage->sheets[i].data||!ops->owns_actual_stage_sheet(ops->ctx,p->stage,i,key,&k->artifacts))return false;}
    memset(r,0,sizeof *r);r->proof=p;r->package=k;r->basics=b;r->ops=ops;r->shadow_priority=g.p;r->shadow_opacity=g.a;r->shadow_type=g.type;
    for(size_t i=0;i<k->append_count;i++){const MarvelStage01StageAppend*a=k->appends+i;
      if(a->source_ordinal>=k->catalog->object_count)return false;
      if(a->role==MARVEL_STAGE_SPRITE){if(a->index>=5||r->sprites[a->index])return false;r->sprites[a->index]=(uint32_t)a->source_ordinal+1;}
      else if(a->role==MARVEL_STAGE_ANIM){if(a->index>=60||r->animations[a->index]||p->stage->animLive[a->index])return false;r->animations[a->index]=(uint32_t)a->source_ordinal+1;}}
    for(size_t i=0;i<5;i++)if(!r->sprites[i])return false;for(size_t i=0;i<60;i++)if(!r->animations[i])return false;
    r->draw=(MarvelLevel01OriginalDrawOwner){.ctx=r,.stage=(Stage*)p->stage,.room=p->room.scene,.typed_playfield=&k->source->original.playfield,
       .placed=&k->receipts.placed,.basics=&k->receipts.basics,.original_priorities=k->priorities,.original_shadow_priority=g.p,.original_shadow_opacity=g.a,.original_shadow_type=g.type,
       .sprite_source_plus_one=r->sprites,.anim_source_plus_one=r->animations,.sprite_count=5,.anim_count=60,.verify_sprite_append=sprite,.verify_anim_append=animation,
       .verify_actor_join=join,.verify_body_view=body,.verify_shadow_view=shadow,.verify_original_global_receipt=globals};
    r->prepared=true;int layer;if(!marvel_draw_match_priority_rows(&r->draw,&layer)){r->prepared=false;return false;}return true;
}
