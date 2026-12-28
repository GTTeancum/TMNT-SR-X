#include "marvel_original_font_id_logical.h"
#define RETURNED MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED
#define UNAVAILABLE MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE
#define INCOMPLETE MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE
static bool own(const MarvelOriginalFontIdOps *o,MarvelOriginalRepresentativeRef id,unsigned method)
{
    return o && o->indexed && o->owns_font_method && marvel_original_representative_valid(id) &&
        marvel_original_collection_string_indexed_owned(id,o->indexed) &&
        o->owns_font_method(o->indexed->setter.collection.ctx,id,method);
}
MarvelOriginalRepresentativeResult marvel_original_font_id_ctor(const MarvelOriginalFontIdOps *o,MarvelOriginalRepresentativeRef id)
{
    if (!own(o,id,16192)) return UNAVAILABLE;
    /* #16192 invokes default #9166, not named overload. */
    return marvel_original_collection_string_indexed_ctor(id,o->indexed,false,(MarvelOriginalCollectionValue){0})==RETURNED &&
        own(o,id,16192)?RETURNED:INCOMPLETE;
}
MarvelOriginalRepresentativeResult marvel_original_font_id_set_id(const MarvelOriginalFontIdOps *o,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue value)
{
    if (!own(o,id,9169) || !marvel_original_representative_valid(value.token)) return UNAVAILABLE;
    return marvel_original_collection_string_set_id_virtual(id,o->indexed,value)==RETURNED && own(o,id,9169)?RETURNED:INCOMPLETE;
}
MarvelOriginalRepresentativeResult marvel_original_font_id_ctor_string(const MarvelOriginalFontIdOps *o,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue value)
{
    if (!own(o,id,16193) || !marvel_original_representative_valid(value.token)) return UNAVAILABLE;
    /* #16193 original calls default #9166 first (not #9167), then actual
     * virtual set_ID supplied source String. Inherited default binding is
     * a separate reached occurrence; no skip or cached index fallback. */
    if (marvel_original_collection_string_indexed_ctor(id,o->indexed,false,(MarvelOriginalCollectionValue){0})!=RETURNED ||
        !own(o,id,16193)) return INCOMPLETE;
    return marvel_original_font_id_set_id(o,id,value)==RETURNED && own(o,id,16193)?RETURNED:INCOMPLETE;
}
MarvelOriginalRepresentativeResult marvel_original_font_id_get_id(const MarvelOriginalFontIdOps *o,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue *out)
{
    if (!out || !own(o,id,9168) || !o->indexed->indexed_getter ||
        o->indexed->indexed_getter->ctx!=o->indexed->setter.collection.ctx) return UNAVAILABLE;
    return marvel_original_collection_id_string_indexed_get_id(id,o->indexed->indexed_getter,out)==RETURNED &&
        own(o,id,9168)?RETURNED:INCOMPLETE;
}
#undef RETURNED
#undef UNAVAILABLE
#undef INCOMPLETE
