#ifndef MARVEL_ORIGINAL_LAYER_NAME_VALIDATION_H
#define MARVEL_ORIGINAL_LAYER_NAME_VALIDATION_H
#include "marvel_original_layer_init.h"
typedef struct MarvelOriginalLayerNameOps {
    void *ctx;
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    const MarvelOriginalLayerInitOps* list_owner;
    bool (*string_equals_empty)(void *,MarvelOriginalRepresentativeRef,bool*);
    bool (*list_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*enumerator_next)(void *,MarvelOriginalRepresentativeRef,bool*);
    bool (*enumerator_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*enumerator_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*data_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*actual_actor_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*string_equal)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool*);
    bool (*actual_actor_filename)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    /* #12511 source Path.GetFileNameWithoutExtension when true, else
     * GetFileName; string-only provider, no filesystem operation. */
    bool (*actual_filename_part)(void *,MarvelOriginalRepresentativeRef,bool,MarvelOriginalRepresentativeRef*);
    bool (*actual_object_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*actual_type_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    /* Actual original String.Format("{0}_{1:000}",originalName,index)
     * retaining source formatting semantics/culture. */
    bool (*format_suffix)(void *,const char*,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef*);
} MarvelOriginalLayerNameOps;
static inline bool moln_owned(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerNameOps*o)
{return o&&o->owns_layer&&marvel_original_representative_valid(layer)&&o->owns_layer(o->ctx,layer);}
#define MOLN(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&moln_owned(layer,o))
/* #16442 original IsNameAlreadyInUse. Null list false. Actual ordered
 * GameObjectData.Name equality and original enumerator finally. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_is_name_already_used(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerNameOps*o,MarvelOriginalRepresentativeRef list,MarvelOriginalRepresentativeRef name,bool*out)
{
    if(!out||!moln_owned(layer,o)||!marvel_original_representative_nullable(list)||!marvel_original_representative_nullable(name))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!list.object){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    MarvelOriginalRepresentativeRef en={0};bool complete=false,used=false;
    if(!MOLN(list_enumerator,list,&en)||!marvel_original_representative_valid(en))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(;;){
        bool more,equal;MarvelOriginalRepresentativeRef data={0},actor={0},current={0};
        if(!MOLN(enumerator_next,en,&more))break;
        if(!more){complete=true;break;}
        if(!MOLN(enumerator_current,en,&data)||!marvel_original_representative_valid(data)||
           !MOLN(data_game_object,data,&actor)||!marvel_original_representative_valid(actor)||
           !MOLN(actual_actor_name,actor,&current)||!marvel_original_representative_nullable(current)||
           !MOLN(string_equal,current,name,&equal))break;
        if(equal){used=true;complete=true;break;}
    }
    if(!moln_owned(layer,o)||!MOLN(enumerator_dispose,en)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=used;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline bool moln_fresh_used(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerNameOps*o,MarvelOriginalRepresentativeRef name,bool*out)
{
    MarvelOriginalRepresentativeRef list={0};
    return o->list_owner&&o->list_owner->ctx==o->ctx&&
       marvel_original_game_object_layer_get_list(layer,o->list_owner,&list)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&moln_owned(layer,o)&&
       marvel_original_layer_is_name_already_used(layer,o,list,name,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #16443 source generation before direct ValidateObjectName. Source
 * filename part is not an asset lookup. Type.Name only for exact empty. */
static inline bool moln_generate_candidate(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerNameOps*o,MarvelOriginalRepresentativeRef actor,MarvelOriginalRepresentativeRef*out)
{
    MarvelOriginalRepresentativeRef filename={0},name={0},type={0};bool empty;
    if(!marvel_original_representative_valid(actor)||!MOLN(actual_actor_filename,actor,&filename)||!marvel_original_representative_nullable(filename)||
       !MOLN(actual_filename_part,filename,true,&name)||!marvel_original_representative_nullable(name)||
       !MOLN(string_equals_empty,name,&empty))return false;
    if(empty&&(!MOLN(actual_object_type,actor,&type)||!marvel_original_representative_valid(type)||
       !MOLN(actual_type_name,type,&name)||!marvel_original_representative_nullable(name)))return false;
    *out=name;return true;
}
/* #16441 exact ValidateObjectName. Empty calls GenerateObjectName then
 * ValidateObjectName again (tail-only recurrence represented as loop).
 * Original first collision scan is repeated before first suffix;
 * suffix uses original base name and original counter, not current
 * candidate. Managed stack overflow/exception behavior not emulated. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_validate_object_name(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerNameOps*o,MarvelOriginalRepresentativeRef actor,MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!moln_owned(layer,o)||!marvel_original_representative_nullable(actor)||!marvel_original_representative_nullable(name))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(;;){
        bool empty;
        if(!MOLN(string_equals_empty,name,&empty))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!empty)break;
        if(!moln_generate_candidate(layer,o,actor,&name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    MarvelOriginalRepresentativeRef candidate=name;bool used;int32_t i=0;
    if(!moln_fresh_used(layer,o,candidate,&used))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    while(used){
        i=i==INT32_MAX?INT32_MIN:i+1;
        if(!moln_fresh_used(layer,o,candidate,&used))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(used&&(!MOLN(format_suffix,"{0}_{1:000}",name,i,&candidate)||!marvel_original_representative_nullable(candidate)))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    *out=candidate;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_layer_generate_object_name(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerNameOps*o,MarvelOriginalRepresentativeRef actor,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!moln_owned(layer,o)||!marvel_original_representative_nullable(actor))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef name={0};
    if(!moln_generate_candidate(layer,o,actor,&name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return marvel_original_layer_validate_object_name(layer,o,actor,name,out);
}
#undef MOLN
#endif
