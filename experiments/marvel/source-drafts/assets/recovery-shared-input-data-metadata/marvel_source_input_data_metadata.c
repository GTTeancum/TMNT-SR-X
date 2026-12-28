#include "marvel_source_input_data_metadata.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputDataMetadataOps *ops)
{
    const MarvelSourceActionInputBindingsOps *b=ops&&ops->mapping?ops->mapping->bindings:0;
    const MarvelSourceControllerActionSetOps *owner=b?b->owner:0;
    return owner&&owner->lifecycle&&ops->mapping->edges&&ops->mapping->edges->owner==owner&&
        ops->manager&&ops->manager->owner==owner?owner->lifecycle->scalar:0;
}
static bool read_source(const MarvelSourceInputDataMetadataOps *ops,const MarvelSourceInputScalarOps *s,
                        const MarvelSourceDirectionInputData *data,int32_t *out)
{
    return ops->mapping->edges->get_input_source&&ops->mapping->edges->get_input_source(s->ctx,data,out);
}
static bool read_id(const MarvelSourceInputDataMetadataOps *ops,const MarvelSourceInputScalarOps *s,
                    const MarvelSourceDirectionInputData *data,int32_t *out)
{
    return ops->mapping->edges->get_input_id&&ops->mapping->edges->get_input_id(s->ctx,data,out);
}
static bool get_editor(const MarvelSourceInputDataMetadataOps *ops,const MarvelSourceInputScalarOps *s,bool *out)
{
    const MarvelSourceDirectionContextManager *context=0;
    return ops->manager->get_context_manager&&ops->manager->get_context_manager(s->ctx,&context)&&context&&
        ops->get_editor_mode&&ops->get_editor_mode(s->ctx,context,out);
}
static bool get_serializing(const MarvelSourceInputDataMetadataOps *ops,bool *out)
{
    const MarvelSourceInputActionManager *manager=0;
    return marvel_source_input_action_manager_get_singleton(ops->manager,&manager)&&manager&&
        marvel_source_input_action_manager_get_serializing(ops->manager,manager,out);
}

/* #11957 actual source field switch then input ID for applicable source
 * only. Exact typed axis/button mapping owners previously recovered;
 * keys and mouse enum fields are literal original values. */
bool marvel_source_input_data_apply_source_to_editor(const MarvelSourceInputDataMetadataOps *ops,
                                                      const MarvelSourceDirectionInputData *data)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    int32_t source,id;
    if(!s||!data||!read_source(ops,s,data,&source))return false;
    if(source<0||source>3)return true;
    if(!read_id(ops,s,data,&id))return false;
    if(source==MARVEL_SOURCE_INPUT_DATA_AXIS)id=marvel_source_paris_to_gamepad_axis(id);
    else if(source==MARVEL_SOURCE_INPUT_DATA_BUTTON)id=marvel_source_paris_to_gamepad_button(id);
    return ops->write_editor_field&&ops->write_editor_field(s->ctx,data,(MarvelSourceInputDataEditorField)source,id);
}

/* Shared exact original field-to-ID body reused across source setter and
 * per-type setters. #11964/#11965 direct key/mouse field copy; button and
 * axis exact prior mapping. Direct backing write NOT recursive set_InputID. */
static bool apply_editor_field(const MarvelSourceInputDataMetadataOps *ops,const MarvelSourceInputScalarOps *s,
                               const MarvelSourceDirectionInputData *data,MarvelSourceInputDataEditorField field)
{
    int32_t value;
    if(!ops->read_editor_field||!ops->read_editor_field(s->ctx,data,field,&value))return false;
    if(field==MARVEL_SOURCE_INPUT_DATA_AXIS)value=marvel_source_gamepad_axis_to_paris(value);
    else if(field==MARVEL_SOURCE_INPUT_DATA_BUTTON)value=marvel_source_gamepad_button_to_paris(value);
    return ops->write_input_id&&ops->write_input_id(s->ctx,data,value);
}
bool marvel_source_input_data_apply_keyboard(const MarvelSourceInputDataMetadataOps *ops,const MarvelSourceDirectionInputData *data)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&apply_editor_field(ops,s,data,MARVEL_SOURCE_INPUT_DATA_KEY);
}
bool marvel_source_input_data_apply_mouse(const MarvelSourceInputDataMetadataOps *ops,const MarvelSourceDirectionInputData *data)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&apply_editor_field(ops,s,data,MARVEL_SOURCE_INPUT_DATA_MOUSE);
}

/* #11947/#11949/#11951/#11953 store typed editor field FIRST then actual
 * Source read. Matching source rereads typed field, derives direct ID.
 * No shortcut from incoming value, no second context/serializing guard. */
bool marvel_source_input_data_set_editor_field(const MarvelSourceInputDataMetadataOps *ops,
                                                const MarvelSourceDirectionInputData *data,
                                                MarvelSourceInputDataEditorField field,int32_t value)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    int32_t source;
    if(!s||!data||(int32_t)field<0||(int32_t)field>3||!ops->write_editor_field||
        !ops->write_editor_field(s->ctx,data,field,value)||!read_source(ops,s,data,&source))return false;
    return source!=(int32_t)field||apply_editor_field(ops,s,data,field);
}

/* #11927 actual backing InputID write before Context.EditorMode. Only
 * editor+actual manager.Serializing and source != None4 invokes #11957
 * on a distinct actual source read. No direct live input or context write. */
bool marvel_source_input_data_set_input_id(const MarvelSourceInputDataMetadataOps *ops,
                                           const MarvelSourceDirectionInputData *data,int32_t id)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    bool editor,serializing;
    int32_t source;
    if(!s||!data||!ops->write_input_id||!ops->write_input_id(s->ctx,data,id)||!get_editor(ops,s,&editor))return false;
    if(!editor)return true;
    if(!get_serializing(ops,&serializing))return false;
    if(!serializing)return true;
    if(!read_source(ops,s,data,&source))return false;
    return source==4||marvel_source_input_data_apply_source_to_editor(ops,data);
}

/* #11929 equality guard before store, then EditorMode, actual manager
 * Serializing. True checks actual InputID != -1 then #11957. False reads
 * current Source again and invokes exact field-to-ID switch. */
bool marvel_source_input_data_set_source(const MarvelSourceInputDataMetadataOps *ops,
                                         const MarvelSourceDirectionInputData *data,int32_t incoming)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    int32_t source,id;
    bool editor,serializing;
    if(!s||!data||!read_source(ops,s,data,&source))return false;
    if(source==incoming)return true;
    if(!ops->write_source||!ops->write_source(s->ctx,data,incoming)||!get_editor(ops,s,&editor))return false;
    if(!editor)return true;
    if(!get_serializing(ops,&serializing))return false;
    if(serializing){
        if(!read_id(ops,s,data,&id))return false;
        return id==-1||marvel_source_input_data_apply_source_to_editor(ops,data);
    }
    if(!read_source(ops,s,data,&source))return false;
    return source<0||source>3||apply_editor_field(ops,s,data,(MarvelSourceInputDataEditorField)source);
}
