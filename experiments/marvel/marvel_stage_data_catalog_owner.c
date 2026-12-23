#include "marvel_stage_data_catalog_owner.h"
#include <string.h>

static bool same_span(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.data && a.size && a.data==b.data && a.size==b.size;
}
static bool disjoint(const void *a,size_t na,const void *b,size_t nb)
{
    const uintptr_t x=(uintptr_t)a,y=(uintptr_t)b;
    if (!a || !b || !na || !nb || na-1>UINTPTR_MAX-x || nb-1>UINTPTR_MAX-y)
        return false;
    return x<=y ? y-x>=na : x-y>=nb;
}
typedef struct Capture {
    MarvelStageDataObject *objects;
    size_t count, capacity;
} Capture;

static bool capture(void *opaque,size_t ordinal,const MarvelCookedStageRow *row)
{
    Capture *q=opaque;
    if (!row || ordinal!=q->count || q->count>=q->capacity || !row->name.data || !row->name.size)
        return false;
    q->objects[q->count++]=(MarvelStageDataObject){
        .occurrence={.source_ordinal=ordinal,.row=*row}
    };
    return true;
}

bool marvel_stage_data_catalog_capture(MarvelStageDataCatalogOwner *o,
    MarvelCookedBytes source,MarvelStageDataObject *objects,size_t cap,uint64_t *serial)
{
    if (!o || o->live || o->objects || o->story || !source.data || !source.size ||
        !objects || !cap || cap>(size_t)INT32_MAX || cap>SIZE_MAX/sizeof *objects || !serial)
        return false;
    const size_t extent=cap*sizeof *objects;
    if (!disjoint(o,sizeof *o,source.data,source.size) ||
        !disjoint(objects,extent,source.data,source.size) ||
        !disjoint(serial,sizeof *serial,source.data,source.size) ||
        !disjoint(o,sizeof *o,objects,extent) ||
        !disjoint(o,sizeof *o,serial,sizeof *serial) ||
        !disjoint(objects,extent,serial,sizeof *serial))
        return false;
    Capture q={.objects=objects,.capacity=cap};
    const MarvelCookedStageListOps ops={.ctx=&q,.stage=capture};
    if (marvel_cooked_stage_list_read(source,&ops,NULL)!=MARVEL_STAGE_LIST_OK ||
        !q.count || *serial>UINT64_MAX-2u-(uint64_t)q.count) {
        /* Typed callback visits are provisional until exact full EOF. No
         * generation or handle is issued on partial/failed input. */
        memset(objects,0,q.count*sizeof *objects);
        return false;
    }
    const MarvelStage01Id artifact=*serial+1u,generation=artifact+1u;
    for (size_t i=0;i<q.count;++i)
        objects[i].handle=generation+1u+i;
    *serial=generation+q.count;
    *o=(MarvelStageDataCatalogOwner){
        .source=source,.objects=objects,.count=q.count,.capacity=cap,.serial=serial,
        .artifact=artifact,.generation=generation,
        .pending_ordinal=SIZE_MAX,.selected_ordinal=SIZE_MAX,.live=true
    };
    return true;
}

bool marvel_stage_data_catalog_adopt_story(MarvelStageDataCatalogOwner *o,
    MarvelNYStoryStartup *s,const MarvelNYStoryGlobals *globals,
    MarvelStageDataObject *objects,size_t cap,uint64_t *serial)
{
    /* The real Story preparation has already parsed Engine/Menu/Game and
     * the StageList. This is the actual adopt_globals reached visit, before
     * READY or any CharacterSelect/CurrentStageData side effects. */
    if (!s || globals!=&s->globals || s->phase!=MARVEL_NY_STORY_EMPTY ||
        !s->ops || !s->ops->adopt_globals || !s->buffers || s->native_stage ||
        s->seat || s->ticket || s->context ||
        s->file_status!=MARVEL_COOKED_CONTENT_OK ||
        s->global_status!=MARVEL_GAME_SETTINGS_OK || s->stage_status!=MARVEL_STAGE_LIST_OK ||
        !globals->stages.data || globals->stages.data!=s->buffers->stages.data ||
        !globals->stages.size || globals->stages.size>s->buffers->stages.size ||
        !marvel_stage_data_catalog_capture(o,globals->stages,objects,cap,serial))
        return false;
    o->story=s;
    return true;
}

const MarvelStageDataObject *marvel_stage_data_catalog_at(const MarvelStageDataCatalogOwner *o,size_t raw)
{
    if (!o || !o->live || !o->artifact || !o->generation || !o->source.data ||
        !o->serial || o->artifact==UINT64_MAX || o->generation!=o->artifact+1u ||
        o->generation>UINT64_MAX-o->count || *o->serial<o->generation+o->count ||
        !o->objects || o->count>o->capacity || raw>=o->count ||
        o->objects[raw].handle!=o->generation+1u+raw ||
        o->objects[raw].occurrence.source_ordinal!=raw)
        return NULL;
    return o->objects+raw;
}

bool marvel_stage_data_catalog_origin_at(const MarvelStageDataCatalogOwner *o,size_t raw,
    MarvelLevelStageOrigin *out)
{
    if (!out || !marvel_stage_data_catalog_at(o,raw)) return false;
    *out=(MarvelLevelStageOrigin){.stage_list_artifact=o->artifact,.source_ordinal=raw};
    return true;
}

static bool story_live(const MarvelStageDataCatalogOwner *o)
{
    const MarvelNYStoryStartup *s=o?o->story:NULL;
    return o && o->live && s && s->ops && s->buffers &&
        s->phase!=MARVEL_NY_STORY_EMPTY && s->phase!=MARVEL_NY_STORY_FAILED &&
        same_span(o->source,s->globals.stages) && s->globals.stages.data==s->buffers->stages.data &&
        s->globals.stages.size<=s->buffers->stages.size;
}

static bool source_occurrence_same(const MarvelCookedStageRow *a,const MarvelCookedStageRow *b)
{
    /* Each accepted name/room/intro slice is a source occurrence view, not
     * a name lookup. The real selection callback holds the exact row read
     * by Story from the same retained catalog. No filtered ordinal guess. */
    return a && b && same_span(a->name,b->name) &&
        a->rooms.data==b->rooms.data && a->rooms.size==b->rooms.size &&
        a->intro.data==b->intro.data && a->intro.size==b->intro.size &&
        a->index==b->index && a->game_stage==b->game_stage &&
        a->room_count==b->room_count && a->challenge_count==b->challenge_count;
}

bool marvel_stage_data_lookup_confirmed(MarvelStageDataCatalogOwner *o,
    const MarvelCookedStageRow *row,MarvelStage01Id *out)
{
    if (!out || !story_live(o) || o->story->phase!=MARVEL_NY_STORY_READY ||
        row!=&o->story->stage || !o->story->seat || o->story->native_stage ||
        o->pending || o->selected || o->entered_context)
        return false;
    const MarvelStageDataObject *selected=NULL;
    size_t raw=SIZE_MAX;
    for (size_t i=0;i<o->count;++i) {
        const MarvelStageDataObject *a=marvel_stage_data_catalog_at(o,i);
        if (!a) return false;
        if (!source_occurrence_same(row,&a->occurrence.row)) continue;
        if (selected) return false;
        selected=a;raw=i;
    }
    if (!selected) return false;
    o->pending=selected->handle;
    o->pending_ordinal=raw;
    *out=selected->handle;
    return true;
}

bool marvel_stage_data_set_current(MarvelStageDataCatalogOwner *o,MarvelStage01Id stage)
{
    if (!story_live(o) || o->story->phase!=MARVEL_NY_STORY_READY || !stage ||
        stage!=o->pending || stage!=o->story->native_stage || o->selected ||
        !o->story->seat || o->entered_context)
        return false;
    const MarvelStageDataObject *a=marvel_stage_data_catalog_at(o,o->pending_ordinal);
    if (!a || a->handle!=stage || !source_occurrence_same(&o->story->stage,&a->occurrence.row))
        return false;
    o->selected=stage;
    o->selected_ordinal=o->pending_ordinal;
    o->pending=0;
    o->pending_ordinal=SIZE_MAX;
    return true;
}

static bool committed(const MarvelStageDataCatalogOwner *o)
{
    if (!story_live(o) || !o->selected || o->pending || o->story->native_stage!=o->selected)
        return false;
    const MarvelStageDataObject *a=marvel_stage_data_catalog_at(o,o->selected_ordinal);
    return a && a->handle==o->selected &&
        source_occurrence_same(&o->story->stage,&a->occurrence.row);
}

bool marvel_stage_data_entered_original_stage(MarvelStageDataCatalogOwner *o,MarvelStage01Id context)
{
    if (!committed(o) || !context || o->entered_context || o->entered_ticket)
        return false;
    const MarvelNYStoryStartup *s=o->story;
    /* WAIT_STAGE follows the actual illustration player's End branch and
     * requested Stage transition. Still require the real context OWNER to
     * authenticate that precise ticket/context entry, not just its request. */
    if (s->phase!=MARVEL_NY_STORY_WAIT_STAGE || !s->ticket ||
        (s->context && s->context!=context) || !s->ops->owns_entered_context ||
        !s->ops->owns_entered_context(s->ops->ctx,MARVEL_NY_STORY_STAGE,s->ticket,context))
        return false;
    o->entered_context=context;
    o->entered_ticket=s->ticket;
    return true;
}

bool marvel_stage_data_read_live_selection(const MarvelStageDataCatalogOwner *o,MarvelStageDataLiveSelection *out)
{
    if (!out || !committed(o) || !o->entered_context || !o->entered_ticket)
        return false;
    const MarvelNYStoryStartup *s=o->story;
    if ((s->phase!=MARVEL_NY_STORY_WAIT_STAGE && s->phase!=MARVEL_NY_STORY_STAGE_INITIALIZED &&
         s->phase!=MARVEL_NY_STORY_FOCUSED) || s->ticket!=o->entered_ticket ||
        (s->context && s->context!=o->entered_context) || !s->ops->owns_entered_context ||
        !s->ops->owns_entered_context(s->ops->ctx,MARVEL_NY_STORY_STAGE,o->entered_ticket,o->entered_context))
        return false;
    *out=(MarvelStageDataLiveSelection){
        .stage_data=o->selected,.catalog_generation=o->generation,
        .stage_context=o->entered_context,.stage_ticket=o->entered_ticket,.original_story_handoff=true
    };
    return true;
}

static bool live_origin(void *opaque,uint64_t stage,MarvelLevelStageOrigin *out)
{
    const MarvelStageDataCatalogOwner *o=opaque;
    MarvelStageDataLiveSelection live;
    return stage && marvel_stage_data_read_live_selection(o,&live) && live.stage_data==stage &&
        marvel_stage_data_catalog_origin_at(o,o->selected_ordinal,out);
}
MarvelLevelSelectionOwner marvel_stage_data_level_selection_owner(MarvelStageDataCatalogOwner *o)
{
    return (MarvelLevelSelectionOwner){.ctx=o,.read_live_origin=live_origin};
}

void marvel_stage_data_catalog_retire(MarvelStageDataCatalogOwner *o)
{
    if (!o) return;
    if (o->live && o->objects && o->count<=o->capacity && o->count<=SIZE_MAX/sizeof *o->objects)
        memset(o->objects,0,o->count*sizeof *o->objects);
    *o=(MarvelStageDataCatalogOwner){0};
}
