#include "marvel_stage01_source_admission.h"
#include <string.h>

#define KEY(s) ((MarvelCookedBytes){(const uint8_t *)(s),sizeof(s)-1u})
typedef struct Span { const void *p; size_t size; } Span;

static bool spans_disjoint(const Span *a,size_t n)
{
    for (size_t i=0;i<n;++i) {
        if (!a[i].p || !a[i].size || a[i].size-1u>UINTPTR_MAX-(uintptr_t)a[i].p)
            return false;
        for (size_t j=0;j<i;++j) {
            uintptr_t x=(uintptr_t)a[i].p,y=(uintptr_t)a[j].p;
            if (x<=y ? y-x<a[i].size : x-y<a[j].size) return false;
        }
    }
    return true;
}

static bool storage_ok(MarvelXboxOwnedFiles *owner,const MarvelStage01SourceStorage *b,
                       MarvelStage01SourceAdmission *out)
{
    if (!owner || !owner->compressed_limit || owner->active || !b || !b->catalog || !out)
        return false;
    const MarvelStage01TypedCatalog *c=b->catalog;
    if (c->object_capacity>SIZE_MAX/sizeof *c->objects ||
        c->field_capacity>SIZE_MAX/sizeof *c->fields ||
        c->group_capacity>SIZE_MAX/sizeof *c->groups ||
        c->member_capacity>SIZE_MAX/sizeof *c->members ||
        b->height_capacity>SIZE_MAX/sizeof *b->height_rows) return false;
    Span spans[MARVEL_SOURCE_VISIT_COUNT+11];
    size_t n=0;
    for (size_t i=0;i<MARVEL_SOURCE_VISIT_COUNT;++i)
        spans[n++]=(Span){b->payload[i].data,b->payload[i].capacity};
    spans[n++]=(Span){b->staging.data,b->staging.capacity};
    spans[n++]=(Span){b->path,b->path_capacity};
    spans[n++]=(Span){c->objects,c->object_capacity*sizeof *c->objects};
    spans[n++]=(Span){c->fields,c->field_capacity*sizeof *c->fields};
    spans[n++]=(Span){c->groups,c->group_capacity*sizeof *c->groups};
    spans[n++]=(Span){c->members,c->member_capacity*sizeof *c->members};
    spans[n++]=(Span){b->height_rows,b->height_capacity*sizeof *b->height_rows};
    spans[n++]=(Span){owner,sizeof *owner};
    spans[n++]=(Span){out,sizeof *out};
    spans[n++]=(Span){c,sizeof *c};
    spans[n++]=(Span){b,sizeof *b};
    return spans_disjoint(spans,n);
}

static uint32_t owner_flags(const MarvelXboxOwnedFiles *o)
{
    return (o->opened?1u:0u)|(o->closed?2u:0u)|(o->close_ok?4u:0u)|
           (o->eof?8u:0u)|(o->read_error?16u:0u)|(o->budget_exceeded?32u:0u);
}

static bool load(MarvelXboxOwnedFiles *owner,const MarvelCookedFileOps *files,
                 const MarvelStage01SourceStorage *b,MarvelStage01SourceAdmission *out,
                 MarvelStage01SourceVisitKind i,MarvelCookedBytes key)
{
    /* Reject before open (e.g. path failure) must not reuse prior visit flags. */
    *owner=(MarvelXboxOwnedFiles){.compressed_limit=owner->compressed_limit};
    MarvelStage01SourceVisit *v=out->visits+i;
    v->attempted=true;
    v->key=key;
    v->file_status=marvel_cooked_open_typed_observed(key,files,b->path,b->path_capacity,
        b->payload[i].data,b->payload[i].capacity,b->staging.data,b->staging.capacity,
        &v->decoded,&v->observation);
    v->compressed_bytes=owner->bytes_read;
    v->owner_flags=owner_flags(owner);
    return v->file_status==MARVEL_COOKED_CONTENT_OK;
}

static bool equal(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.data && b.data && a.size==b.size && !memcmp(a.data,b.data,a.size);
}

static bool path_is(MarvelCookedBytes b,const char *name)
{
    if (!b.data || b.size!=strlen(name)) return false;
    for (size_t i=0;i<b.size;++i) {
        const uint8_t a=b.data[i]=='\\' ? '/' : b.data[i];
        if (a!=(uint8_t)name[i]) return false;
    }
    return true;
}

static bool stage_row(void *x,size_t ordinal,const MarvelCookedStageRow *row)
{
    MarvelStage01SourceAdmission *s=x;
    if (ordinal!=s->stage_rows) return false;
    if (!ordinal) {
        if (!row->name.size) return false;
        s->first_stage_index=row->index;
        s->first_stage_room_count=row->room_count;
    }
    if (equal(row->name,s->game.first_stage)) {
        s->selection=*row;
        s->stage_ordinal=ordinal;
        ++s->stage_matches;
    }
    ++s->stage_rows;
    return true;
}

static bool tile(void *x,size_t i,const MarvelCookedTileLayer *layer)
{
    MarvelStage01SourceAdmission *s=x;
    if (i==0 && !s->has_collision &&
        marvel_cooked_string_equals(layer->description,"Collision")) {
        s->collision=*layer;
        s->has_collision=true;
    } else if (i==1 && !s->has_ground &&
               marvel_cooked_string_equals(layer->description,"Ground")) {
        s->visible_ground=*layer;
        s->has_ground=true;
    } else return false;
    return true;
}

static bool objects(void *x,size_t i,MarvelCookedBytes description,bool hidden)
{
    MarvelStage01SourceAdmission *s=x;
    if (i!=2 || s->has_object_layer) return false;
    s->object_layer_name=description;
    s->object_layer_hidden=hidden;
    s->has_object_layer=true;
    return true;
}

static MarvelStage01SourceStatus failed(MarvelStage01SourceAdmission *s,
    MarvelStage01TypedCatalog *catalog,MarvelStage01SourceVisitKind step,
    MarvelStage01SourceStatus reason)
{
    /* Invalidate prior/full catalog admission if later source/identity fails.
     * The separately recorded typed visit counts remain useful diagnostics. */
    MarvelCookedSceneOps reset;
    (void)marvel_stage01_typed_catalog_bind(catalog,&reset);
    s->admitted=false;
    s->status=reason;
    s->step=step;
    return reason;
}

MarvelStage01SourceStatus marvel_stage01_source_admit(MarvelXboxOwnedFiles *owner,
    const MarvelStage01SourceStorage *b,MarvelStage01SourceAdmission *s)
{
    if (!storage_ok(owner,b,s)) return MARVEL_SOURCE_BAD_INPUT;
    MarvelStage01TypedCatalog *c=b->catalog;
    MarvelCookedSceneOps reset;
    if (!marvel_stage01_typed_catalog_bind(c,&reset)) return MARVEL_SOURCE_BAD_INPUT;
    *s=(MarvelStage01SourceAdmission){.status=MARVEL_SOURCE_BAD_INPUT,.stage_ordinal=SIZE_MAX};
    const MarvelCookedFileOps files=marvel_xbox_owned_file_ops(owner);
#define VISIT(i,key) do { if (!load(owner,&files,b,s,(i),(key))) { \
    return failed(s,c,(i),MARVEL_SOURCE_FILE_REJECTED); } } while(0)
#define PARSE(i,ok) do { if (!(ok)) { \
    return failed(s,c,(i),MARVEL_SOURCE_TYPED_REJECTED); } \
    s->visits[i].typed=true; } while(0)
#define IDENTITY(i,ok) do { if (!(ok)) { \
    return failed(s,c,(i),MARVEL_SOURCE_IDENTITY_REJECTED); } } while(0)
#define DATA(i) (s->visits[i].decoded)

    VISIT(MARVEL_SOURCE_ENGINE,KEY("Global/EngineSettings"));
    PARSE(MARVEL_SOURCE_ENGINE,marvel_cooked_boot_engine_settings(DATA(MARVEL_SOURCE_ENGINE),&s->engine));
    IDENTITY(MARVEL_SOURCE_ENGINE,s->engine.max_players>0);
    VISIT(MARVEL_SOURCE_MENU,KEY("Global/MenuSettings"));
    PARSE(MARVEL_SOURCE_MENU,marvel_cooked_boot_menu_settings(DATA(MARVEL_SOURCE_MENU),&s->menu));
    VISIT(MARVEL_SOURCE_GAME,KEY("Global/GameSettings"));
    s->game_status=marvel_cooked_game_settings_read(DATA(MARVEL_SOURCE_GAME),NULL,&s->game,&s->game_issue);
    PARSE(MARVEL_SOURCE_GAME,s->game_status==MARVEL_GAME_SETTINGS_OK);

    /* The selected source name is FirstStageName, not a hardcoded lookup.
     * This scoped diagnostic refuses a different mission instead of
     * substituting one. No real player/CharacterSelect is enrolled here. */
    IDENTITY(MARVEL_SOURCE_GAME,s->game.max_heroes_per_seat==2 &&
        marvel_cooked_string_equals(s->game.first_stage,"Stage01"));
    VISIT(MARVEL_SOURCE_STAGES,KEY("Stages/StageData"));
    const MarvelCookedStageListOps stage_ops={.ctx=s,.stage=stage_row};
    s->stage_status=marvel_cooked_stage_list_read(DATA(MARVEL_SOURCE_STAGES),&stage_ops,&s->stage_issue);
    PARSE(MARVEL_SOURCE_STAGES,s->stage_status==MARVEL_STAGE_LIST_OK);
    IDENTITY(MARVEL_SOURCE_STAGES,s->stage_rows==16 && s->stage_matches==1 &&
        s->selection.game_stage && s->selection.index==1 && s->selection.room_count==1 &&
        marvel_cooked_stage_room_at(&s->selection,0,&s->room) &&
        path_is(s->room,"Level/Scene2d/Level01/Level01") &&
        path_is(s->selection.intro,"Cutscenes/Level01Illustration/Intro"));

    /* Open only the retained source row's actual room key, never the
     * serialized BaseScene companion, already flattened in cooked data. */
    VISIT(MARVEL_SOURCE_SCENE,s->room);
    PARSE(MARVEL_SOURCE_SCENE,marvel_stage01_typed_catalog_read(c,DATA(MARVEL_SOURCE_SCENE),&s->scene));
    s->typed_objects=c->object_count;
    s->typed_fields=c->field_count;
    s->typed_groups=c->group_count;
    s->group_members=c->member_count;
    for (size_t i=0;i<c->object_count;++i)
        s->texture_objects+=c->objects[i].is_texture;
    IDENTITY(MARVEL_SOURCE_SCENE,c->accepted_scene.data==DATA(MARVEL_SOURCE_SCENE).data &&
        c->accepted_scene.size==DATA(MARVEL_SOURCE_SCENE).size && !c->staged &&
        s->scene.row_count==c->object_count && s->scene.group_count==c->group_count &&
        c->object_count==417 && c->group_count==185 &&
        path_is(s->scene.base_scene,"Level/Scene2d/Level01/Level01Art") &&
        path_is(s->scene.playfield,"Level/Playfield/Level01/Level01"));
    for (size_t i=0;i<c->group_count;++i)
        IDENTITY(MARVEL_SOURCE_SCENE,c->groups[i].type==1);

    /* The typed Scene's own Playfield path owns the next original read. */
    VISIT(MARVEL_SOURCE_PLAYFIELD,s->scene.playfield);
    const MarvelCookedPlayfieldOps fields={.ctx=s,.tile_layer=tile,.game_object_layer=objects};
    PARSE(MARVEL_SOURCE_PLAYFIELD,marvel_cooked_playfield_read(DATA(MARVEL_SOURCE_PLAYFIELD),&fields,&s->playfield));
    IDENTITY(MARVEL_SOURCE_PLAYFIELD,s->playfield.version==3 && !s->playfield.has_minimap &&
        s->playfield.is_3d && s->playfield.declared_layers==3 && s->playfield.accepted_layers==3 &&
        s->has_collision && s->has_ground && s->has_object_layer &&
        s->collision.hidden && !s->visible_ground.hidden && !s->object_layer_hidden &&
        s->collision.width>0 && s->collision.height>0 &&
        s->collision.width==s->visible_ground.width && s->collision.height==s->visible_ground.height);
    const size_t height_count=(size_t)s->collision.width*(size_t)s->collision.height;
    if (height_count>b->height_capacity ||
        !marvel_cooked_heightmap(&s->collision,marvel_stage01_collision_mask,NULL,b->height_rows,height_count))
        return failed(s,c,MARVEL_SOURCE_PLAYFIELD,MARVEL_SOURCE_HEIGHT_REJECTED);

    /* No second read, decode, buffer copy or authored fallback. Native owner
     * may later use this exact retained source projection, but must still
     * construct/adopt its real physical Stage and Scene in original order. */
    s->original=(MarvelStage01NativeContent){
        .scene_bytes=DATA(MARVEL_SOURCE_SCENE),.playfield_bytes=DATA(MARVEL_SOURCE_PLAYFIELD),
        .scene=s->scene,.playfield=s->playfield,.collision=s->collision,.visible_ground=s->visible_ground,
        .has_collision=s->has_collision,.has_ground=s->has_ground,.has_object_layer=s->has_object_layer,
        .height_count=height_count,.height_rows=b->height_rows
    };
    s->admitted=true;
    s->status=MARVEL_SOURCE_ADMITTED;
    s->step=MARVEL_SOURCE_VISIT_COUNT;
    return MARVEL_SOURCE_ADMITTED;
#undef VISIT
#undef PARSE
#undef IDENTITY
#undef DATA
}
