#include "marvel_stage01_room_intro_source.h"
#include <string.h>

static bool intro_request(const MarvelNYRoomIntroSourceVisit *visit,MarvelCookedBytes *key)
{
    if (!visit || !visit->scene || !visit->controller || !visit->content_owner ||
        !visit->source_scene.data || !visit->source_scene.size ||
        !visit->requested_key.data || !visit->requested_key.size)
        return false;
    const MarvelStage01TypedCatalog *c=visit->room_catalog;
    if (!c || c->staged || c->accepted_scene.data!=visit->source_scene.data ||
        c->accepted_scene.size!=visit->source_scene.size || !c->objects ||
        c->object_count>c->object_capacity || c->field_count>c->field_capacity ||
        visit->source_ordinal>=c->object_count)
        return false;
    const MarvelStage01TypedActor *a=c->objects+visit->source_ordinal;
    if (a->is_texture || a->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER ||
        memcmp(a->common.id.identity,visit->source_actor.identity,sizeof visit->source_actor.identity) ||
        !marvel_cooked_string_equals(a->common.name,"IntroCutscene"))
        return false;
    const MarvelCookedRoleField *field=marvel_stage01_typed_scalar(c,a,"CutscenePlayer","CutscenePath");
    if (!field || field->kind!=MARVEL_ROLE_STRING) return false;
    const MarvelCookedBytes authored=field->value.text[0];
    if (!authored.data || authored.size!=visit->requested_key.size ||
        memcmp(authored.data,visit->requested_key.data,authored.size))
        return false;
    *key=authored;
    return true;
}

bool marvel_ny_room_intro_source_select(MarvelNYRoomIntroSource *source,
    const MarvelNYRoomIntroSourceVisit *visit,const MarvelCookedFileOps *files,
    const MarvelNYRoomIntroSourceStorage *storage,const MarvelNYRoomIntroSourceInstall *install)
{
    MarvelCookedBytes logical_key={0};
    if (!source || source->phase!=MARVEL_NY_INTRO_SOURCE_EMPTY ||
        !files || !files->open_relative || !files->pull || !files->close ||
        !storage || !storage->path || !storage->path_capacity || !storage->decoded ||
        !storage->decoded_capacity || !storage->staging || !storage->staging_capacity ||
        !storage->typed.casts || !storage->typed.chapters || !storage->typed.actions ||
        !install || !install->attach_selected || !intro_request(visit,&logical_key))
        return false;
    source->phase=MARVEL_NY_INTRO_SOURCE_LOADING;
    const MarvelStage01Id scene=visit->scene,controller=visit->controller,owner=visit->content_owner;
    MarvelCookedBytes decoded={0};
    source->file_status=marvel_cooked_open_typed(logical_key,files,storage->path,
        storage->path_capacity,storage->decoded,storage->decoded_capacity,
        storage->staging,storage->staging_capacity,&decoded);
    if (source->file_status!=MARVEL_COOKED_CONTENT_OK) {
        source->phase=MARVEL_NY_INTRO_SOURCE_FILE_REFUSED;
        return false;
    }
    if (!marvel_ny_cut_program_read(decoded,&storage->typed,&source->prepared,&source->type_issue)) {
        source->phase=MARVEL_NY_INTRO_SOURCE_TYPE_REFUSED;
        return false;
    }
    MarvelStage01Id selected=0;
    if (!install->attach_selected(install->ctx,scene,controller,owner,decoded,
                                  &source->prepared,&selected) || !selected) {
        source->phase=MARVEL_NY_INTRO_SOURCE_ATTACH_INCOMPLETE;
        return false;
    }

    source->scene=scene;
    source->controller=controller;
    source->content_owner=owner;
    source->selected_cutscene=selected;
    source->decoded=decoded;
    source->phase=MARVEL_NY_INTRO_SOURCE_SELECTED;
    return true;
}

bool marvel_ny_room_intro_source_init(MarvelNYRoomIntroSource *source,
    MarvelNYRoomIntroBridge *bridge,MarvelStage01Id scene,MarvelStage01Id controller,
    MarvelStage01Id content_owner,MarvelStage01Id selected_cutscene,
    const MarvelNYCutOps *inner,const MarvelNYCutPlayerOps *outer)
{
    if (!source || source->phase!=MARVEL_NY_INTRO_SOURCE_SELECTED ||
        !bridge || bridge->phase!=MARVEL_NY_ROOM_INTRO_BOUND || bridge->actor!=controller ||
        !scene || source->scene!=scene || !controller || source->controller!=controller ||
        !content_owner || source->content_owner!=content_owner || !selected_cutscene ||
        source->selected_cutscene!=selected_cutscene || !inner || !outer)
        return false;
    source->phase=MARVEL_NY_INTRO_SOURCE_INITIALIZING;
    const bool ok=marvel_ny_room_intro_init_prepared(bridge,scene,controller,selected_cutscene,
                                                   &source->prepared,inner,outer);
    source->phase=ok?MARVEL_NY_INTRO_SOURCE_LIVE:MARVEL_NY_INTRO_SOURCE_INIT_INCOMPLETE;
    return ok;
}
