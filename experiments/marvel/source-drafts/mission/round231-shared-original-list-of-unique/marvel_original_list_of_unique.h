#ifndef MARVEL_ORIGINAL_LIST_OF_UNIQUE_H
#define MARVEL_ORIGINAL_LIST_OF_UNIQUE_H
#include "marvel_original_collection_id.h"
typedef struct MarvelOriginalListOfUniqueRef {
    MarvelOriginalRepresentativeRef collection,element_type;
} MarvelOriginalListOfUniqueRef;
typedef struct MarvelOriginalListOfUniqueCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalListOfUniqueRef*,MarvelOriginalRepresentativeRef);
    bool (*new_typed_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*write_list_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_typed_hashset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*write_present_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalListOfUniqueCtorOps;
static inline bool molu_ref(const MarvelOriginalListOfUniqueRef*r)
{return r&&marvel_original_representative_valid(r->collection)&&marvel_original_representative_valid(r->element_type);}
static inline bool moluc_owned(const MarvelOriginalListOfUniqueRef*r,MarvelOriginalRepresentativeRef occurrence,const MarvelOriginalListOfUniqueCtorOps*o)
{return molu_ref(r)&&marvel_original_representative_valid(occurrence)&&o&&o->owns_constructor&&o->owns_constructor(o->ctx,r,occurrence);}
#define MOLUC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&moluc_owned(r,occurrence,o))
/* #13570 source new List<T>, actual field; new HashSet<T>, actual field;
 * Object base. No actual runtime collection creation here. */
static inline MarvelOriginalRepresentativeResult marvel_original_list_of_unique_construct(const MarvelOriginalListOfUniqueRef*r,MarvelOriginalRepresentativeRef occurrence,const MarvelOriginalListOfUniqueCtorOps*o)
{
    if(!moluc_owned(r,occurrence,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};
    return MOLUC(new_typed_list,r->element_type,&v)&&marvel_original_representative_valid(v)&&MOLUC(write_list_field,r->collection,v)&&
       MOLUC(new_typed_hashset,r->element_type,&v)&&marvel_original_representative_valid(v)&&MOLUC(write_present_field,r->collection,v)&&
       MOLUC(object_ctor,r->collection)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOLUC
typedef struct MarvelOriginalListOfUniqueOps {
    void *ctx;
    bool (*owns_collection)(void *,const MarvelOriginalListOfUniqueRef*);
    bool (*owns_typed_value)(void *,const MarvelOriginalListOfUniqueRef*,MarvelOriginalCollectionValue);
    bool (*list_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*present_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*list_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalCollectionValue*);
    bool (*list_count)(void *,MarvelOriginalRepresentativeRef,int32_t*);
    bool (*list_clear)(void *,MarvelOriginalRepresentativeRef);
    bool (*present_clear)(void *,MarvelOriginalRepresentativeRef);
    bool (*present_contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,bool*);
    bool (*list_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue);
    bool (*list_insert)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalCollectionValue);
    bool (*list_remove)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,bool*);
    bool (*present_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,bool*);
    bool (*present_remove)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,bool*);
} MarvelOriginalListOfUniqueOps;
static inline bool molu_owned(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o)
{return molu_ref(r)&&o&&o->owns_collection&&o->owns_collection(o->ctx,r);}
static inline bool molu_value(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,MarvelOriginalCollectionValue v)
{return molu_owned(r,o)&&o->owns_typed_value&&marvel_original_representative_valid(v.token)&&o->owns_typed_value(o->ctx,r,v);}
#define MOLU(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&molu_owned(r,o))
static inline bool molu_get_list(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,MarvelOriginalRepresentativeRef*out)
{return MOLU(list_field,r->collection,out)&&marvel_original_representative_valid(*out);}
static inline bool molu_get_present(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,MarvelOriginalRepresentativeRef*out)
{return MOLU(present_field,r->collection,out)&&marvel_original_representative_valid(*out);}
static inline MarvelOriginalRepresentativeResult marvel_original_list_of_unique_get_item(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,int32_t index,MarvelOriginalCollectionValue*out)
{
    if(!out||!molu_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0};MarvelOriginalCollectionValue v={0};
    if(!molu_get_list(r,o,&list)||!MOLU(list_item,list,index,&v)||!molu_value(r,o,v))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=v;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_list_of_unique_get_count(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,int32_t*out)
{
    if(!out||!molu_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0};int32_t n;
    if(!molu_get_list(r,o,&list)||!MOLU(list_count,list,&n)||n<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=n;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #13566: list.Clear THEN freshly retained present.Clear. */
static inline MarvelOriginalRepresentativeResult marvel_original_list_of_unique_clear(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o)
{
    if(!molu_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},present={0};
    return molu_get_list(r,o,&list)&&MOLU(list_clear,list)&&molu_get_present(r,o,&present)&&MOLU(present_clear,present)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #13567: actual HashSet.Contains(T), absent List.Add then fresh
 * present.Add, original bool discarded. No C equality/dedup/rollback. */
static inline MarvelOriginalRepresentativeResult marvel_original_list_of_unique_add(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,MarvelOriginalCollectionValue v)
{
    if(!molu_value(r,o,v))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},present={0};bool contains,ignored;
    if(!molu_get_present(r,o,&present)||!MOLU(present_contains,present,v,&contains))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(contains)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    return molu_get_list(r,o,&list)&&MOLU(list_add,list,v)&&molu_get_present(r,o,&present)&&MOLU(present_add,present,v,&ignored)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #13569: actual present.Contains first, then List.Remove and
 * fresh present.Remove, both bool results ignored. */
static inline MarvelOriginalRepresentativeResult marvel_original_list_of_unique_remove(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,MarvelOriginalCollectionValue v)
{
    if(!molu_value(r,o,v))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},present={0};bool contains,ignored;
    if(!molu_get_present(r,o,&present)||!MOLU(present_contains,present,v,&contains))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!contains)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    return molu_get_list(r,o,&list)&&MOLU(list_remove,list,v,&ignored)&&molu_get_present(r,o,&present)&&MOLU(present_remove,present,v,&ignored)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #13568 direct shared Remove then actual List.Insert(0,T), fresh
 * present.Add. No synthesized actor or value, no rollback. */
static inline MarvelOriginalRepresentativeResult marvel_original_list_of_unique_push_front(const MarvelOriginalListOfUniqueRef*r,const MarvelOriginalListOfUniqueOps*o,MarvelOriginalCollectionValue v)
{
    if(!molu_value(r,o,v))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},present={0};bool ignored;
    return marvel_original_list_of_unique_remove(r,o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
       molu_get_list(r,o,&list)&&MOLU(list_insert,list,0,v)&&molu_get_present(r,o,&present)&&MOLU(present_add,present,v,&ignored)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOLU
#endif
