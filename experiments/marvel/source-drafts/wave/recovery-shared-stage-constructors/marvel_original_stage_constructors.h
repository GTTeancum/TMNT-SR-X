#ifndef MARVEL_ORIGINAL_STAGE_CONSTRUCTORS_H
#define MARVEL_ORIGINAL_STAGE_CONSTRUCTORS_H
#include "marvel_original_stage_data_lifecycle.h"
#include "marvel_original_stage_list_lookup.h"
typedef enum MarvelOriginalStageRefField {
    MARVEL_ORIGINAL_STAGE_FIELD_NAME=0x1a74,MARVEL_ORIGINAL_STAGE_FIELD_LOC_ID=0x1a75,
    MARVEL_ORIGINAL_STAGE_FIELD_PRE_LIST=0x1a76,MARVEL_ORIGINAL_STAGE_FIELD_NEXT_LIST=0x1a77,
    MARVEL_ORIGINAL_STAGE_FIELD_SCENE_PATHS=0x1a78,MARVEL_ORIGINAL_STAGE_FIELD_RECOMMENDED=0x1a7b,
    MARVEL_ORIGINAL_STAGE_FIELD_INTRO=0x1a7c,MARVEL_ORIGINAL_STAGE_FIELD_ENDING=0x1a7d,
    MARVEL_ORIGINAL_STAGE_FIELD_TITLE_VO=0x1a81,MARVEL_ORIGINAL_STAGE_FIELD_LOCATION=0x1a82,
    MARVEL_ORIGINAL_STAGE_FIELD_PREREQUISITES=0x1a84,MARVEL_ORIGINAL_STAGE_FIELD_NEXT=0x1a85,
    MARVEL_ORIGINAL_STAGE_FIELD_TAGS=0x1a86
} MarvelOriginalStageRefField;
typedef bool (*MarvelOriginalNewStageCtorObject)(void *,MarvelOriginalRepresentativeRef *);
typedef struct MarvelOriginalStageDataCtorOps {
    MarvelOriginalStageDataLifecycleOps lifecycle;
    bool (*get_empty_string_literal)(void *,MarvelOriginalRepresentativeRef *);
    MarvelOriginalNewStageCtorObject new_loc_id,new_sound_id,new_string_list;
    bool (*write_ref_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalStageRefField,MarvelOriginalRepresentativeRef);
    bool (*write_post_boss_delay)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*write_score_reward)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*base_object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalStageDataCtorOps;
#define MSTC_CALL(op,...) (o->op&&o->op(o->lifecycle.ctx,__VA_ARGS__)&&marvel_original_stage_data_owned(owner,&o->lifecycle))
static inline bool marvel_original_stage_ctor_empty(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataCtorOps *o,MarvelOriginalStageRefField field)
{
    MarvelOriginalRepresentativeRef s={0};return MSTC_CALL(get_empty_string_literal,&s)&&marvel_original_representative_valid(s)&&MSTC_CALL(write_ref_field,owner,field,s);
}
static inline bool marvel_original_stage_ctor_new(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataCtorOps *o,MarvelOriginalStageRefField field,MarvelOriginalNewStageCtorObject create)
{
    MarvelOriginalRepresentativeRef x={0};return create&&create(o->lifecycle.ctx,&x)&&marvel_original_stage_data_owned(owner,&o->lifecycle)&&marvel_original_representative_valid(x)&&MSTC_CALL(write_ref_field,owner,field,x);
}
/* #10732 and #10733 same original field-initializer body, before Object ctor. */
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_ctor_source(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataCtorOps *o,bool has_name,MarvelOriginalRepresentativeRef name)
{
    if(!o||!marvel_original_stage_data_owned(owner,&o->lifecycle)||(has_name&&!marvel_original_representative_nullable(name)))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!marvel_original_stage_ctor_empty(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_NAME)||
       !marvel_original_stage_ctor_new(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_LOC_ID,o->new_loc_id)||
       !marvel_original_stage_ctor_new(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_PRE_LIST,o->lifecycle.new_stage_id_list)||
       !marvel_original_stage_ctor_new(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_NEXT_LIST,o->lifecycle.new_stage_id_list)||
       !marvel_original_stage_ctor_new(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_SCENE_PATHS,o->new_string_list)||
       !marvel_original_stage_ctor_empty(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_RECOMMENDED)||
       !marvel_original_stage_ctor_empty(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_INTRO)||
       !marvel_original_stage_ctor_empty(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_ENDING)||
       !MSTC_CALL(write_post_boss_delay,owner,2.0f)||
       !marvel_original_stage_ctor_new(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_TITLE_VO,o->new_sound_id)||
       !marvel_original_stage_ctor_new(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_LOCATION,o->new_loc_id)||
       !MSTC_CALL(write_score_reward,owner,20)||
       !marvel_original_stage_ctor_empty(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_PREREQUISITES)||
       !marvel_original_stage_ctor_empty(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_NEXT)||
       !marvel_original_stage_ctor_empty(owner,o,MARVEL_ORIGINAL_STAGE_FIELD_TAGS)||
       !MSTC_CALL(base_object_ctor,owner))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(has_name&&!MSTC_CALL(write_ref_field,owner,MARVEL_ORIGINAL_STAGE_FIELD_NAME,name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_ctor(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataCtorOps *o)
{return marvel_original_stage_data_ctor_source(owner,o,false,(MarvelOriginalRepresentativeRef){0});}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_ctor_name(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataCtorOps *o,MarvelOriginalRepresentativeRef name)
{return marvel_original_stage_data_ctor_source(owner,o,true,name);}
#undef MSTC_CALL
/* #18394 actual shared EditorList<T> constructor. */
typedef bool (*MarvelOriginalEditorListSetItems)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
typedef struct MarvelOriginalEditorListCtorOps {
    void *ctx;
    bool (*owns_editor_list)(void *,MarvelOriginalRepresentativeRef);
    bool (*base_object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_items_list)(void *,MarvelOriginalRepresentativeRef *);
    MarvelOriginalEditorListSetItems virtual_set_items;
} MarvelOriginalEditorListCtorOps;
static inline bool marvel_original_editor_list_ctor_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalEditorListCtorOps *o)
{return o&&o->owns_editor_list&&marvel_original_representative_valid(owner)&&o->owns_editor_list(o->ctx,owner);}
static inline MarvelOriginalRepresentativeResult marvel_original_editor_list_ctor_source(MarvelOriginalRepresentativeRef owner,const MarvelOriginalEditorListCtorOps *o,MarvelOriginalEditorListSetItems setter,void *set_ctx)
{
    if(!marvel_original_editor_list_ctor_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0};
    if(!o->base_object_ctor||!o->base_object_ctor(o->ctx,owner)||!marvel_original_editor_list_ctor_owned(owner,o)||!o->new_items_list||!o->new_items_list(o->ctx,&list)||!marvel_original_editor_list_ctor_owned(owner,o)||!marvel_original_representative_valid(list)||!setter||!setter(set_ctx,owner,list)||!marvel_original_editor_list_ctor_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_editor_list_ctor(MarvelOriginalRepresentativeRef owner,const MarvelOriginalEditorListCtorOps *o)
{return o?marvel_original_editor_list_ctor_source(owner,o,o->virtual_set_items,o->ctx):MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;}
typedef struct MarvelOriginalStageListCtorOps {
    MarvelOriginalEditorListCtorOps editor;
    MarvelOriginalStageListLookupOps lookup;
    bool (*owns_actual_stage_set_items)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_items)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_items_literal)(void *,MarvelOriginalRepresentativeRef *);
    bool (*virtual_notify_property_changed)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalStageListCtorOps;
static inline bool marvel_original_stage_list_ctor_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListCtorOps *o)
{return o&&o->editor.ctx==o->lookup.ctx&&marvel_original_editor_list_ctor_owned(owner,&o->editor)&&marvel_original_stage_list_owned(owner,&o->lookup)&&o->owns_actual_stage_set_items&&o->owns_actual_stage_set_items(o->editor.ctx,owner);}
/* #10755 exact actual virtual StageList.Items setter. */
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_set_items(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListCtorOps *o,MarvelOriginalRepresentativeRef list)
{
    if(!marvel_original_stage_list_ctor_owned(owner,o)||!marvel_original_representative_nullable(list))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    void *ctx=o->editor.ctx;MarvelOriginalRepresentativeRef literal={0};
    if(!o->write_items||!o->write_items(ctx,owner,list)||!marvel_original_stage_list_ctor_owned(owner,o)||!o->get_items_literal||!o->get_items_literal(ctx,&literal)||!marvel_original_stage_list_ctor_owned(owner,o)||!marvel_original_representative_valid(literal)||!o->virtual_notify_property_changed||!o->virtual_notify_property_changed(ctx,owner,literal)||!marvel_original_stage_list_ctor_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline bool marvel_original_stage_list_ctor_set_dispatch(void *v,MarvelOriginalRepresentativeRef owner,MarvelOriginalRepresentativeRef list)
{return marvel_original_stage_list_set_items(owner,v,list)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
/* #10764 calls actual #18394; its virtual setter is the qualified #10755 source method. */
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_ctor(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListCtorOps *o)
{
    if(!marvel_original_stage_list_ctor_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return marvel_original_editor_list_ctor_source(owner,&o->editor,marvel_original_stage_list_ctor_set_dispatch,(void*)o);
}
#endif
