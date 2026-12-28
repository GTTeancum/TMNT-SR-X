#include "marvel_source_input_data_description.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputDataDescriptionOps *ops)
{
    const MarvelSourceInputDataMetadataOps *m=ops?ops->metadata:0;
    const MarvelSourceInputButtonMappingOps *map=m?m->mapping:0;
    const MarvelSourceControllerActionSetOps *owner=map&&map->bindings?map->bindings->owner:0;
    return owner&&owner->lifecycle&&map->edges&&map->edges->owner==owner&&
        m->manager&&m->manager->owner==owner?owner->lifecycle->scalar:0;
}
static bool read_source(const MarvelSourceInputDataDescriptionOps *ops,const MarvelSourceInputScalarOps *s,
                        const MarvelSourceDirectionInputData *data,int32_t *out)
{
    const MarvelSourceInputActionEdgeOps *e=ops->metadata->mapping->edges;
    return e->get_input_source&&e->get_input_source(s->ctx,data,out);
}

/* #11954 actual Source read for boxed String.Format("{0}:"), then
 * separately re-read Source switch. Known branch uses actual raw typed
 * editor enum field and constrained Enum.ToString (not mapped InputID);
 * unknown appends original "?" literal. */
bool marvel_source_input_data_description(const MarvelSourceInputDataDescriptionOps *ops,
                                         const MarvelSourceDirectionInputData *data,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputSetName *prefix=0,*part=0,*text=0;
    int32_t source,value;
    if(!s||!data||!out||!read_source(ops,s,data,&source)||
        !ops->format_source||!ops->format_source(s->ctx,MARVEL_SOURCE_INPUT_DATA_FORMAT_DESCRIPTION,source,&prefix)||!prefix||
        !read_source(ops,s,data,&source))return false;
    if(source>=0&&source<=3) {
        MarvelSourceInputDataEditorField field=(MarvelSourceInputDataEditorField)source;
        if(!ops->metadata->read_editor_field||
            !ops->metadata->read_editor_field(s->ctx,data,field,&value)||
            !ops->editor_enum_to_string||!ops->editor_enum_to_string(s->ctx,field,value,&part)||!part)
            return false;
    } else if(!ops->get_literal||!ops->get_literal(s->ctx,MARVEL_SOURCE_INPUT_DATA_LITERAL_UNKNOWN,&part)||!part)
        return false;
    if(!ops->concat||!ops->concat(s->ctx,prefix,part,&text)||!text)return false;
    *out=text;return true;
}

/* #11955 start literal InputData, actual Source read. None4 branch uses
 * empty literal with no second read; otherwise separately re-read Source
 * for original boxed String.Format(" ({0})"). */
bool marvel_source_input_data_to_string(const MarvelSourceInputDataDescriptionOps *ops,
                                       const MarvelSourceDirectionInputData *data,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputSetName *prefix=0,*part=0,*text=0;
    int32_t source;
    if(!s||!data||!out||!ops->get_literal||
        !ops->get_literal(s->ctx,MARVEL_SOURCE_INPUT_DATA_LITERAL_NAME,&prefix)||!prefix||
        !read_source(ops,s,data,&source))return false;
    if(source==4){
        if(!ops->get_literal(s->ctx,MARVEL_SOURCE_INPUT_DATA_LITERAL_EMPTY,&part)||!part)return false;
    }else{
        if(!read_source(ops,s,data,&source)||!ops->format_source||
            !ops->format_source(s->ctx,MARVEL_SOURCE_INPUT_DATA_FORMAT_TOSTRING,source,&part)||!part)return false;
    }
    if(!ops->concat||!ops->concat(s->ctx,prefix,part,&text)||!text)return false;
    *out=text;return true;
}
