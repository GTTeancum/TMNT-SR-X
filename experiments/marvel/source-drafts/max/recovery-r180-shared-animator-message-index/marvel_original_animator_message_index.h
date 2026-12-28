#ifndef MARVEL_ORIGINAL_ANIMATOR_MESSAGE_INDEX_H
#define MARVEL_ORIGINAL_ANIMATOR_MESSAGE_INDEX_H
#include "marvel_original_animator_query.h"

/* Generic logical Animator message metadata search. Genuine typed message
 * and actual list enumerator source occurrences, not message dispatch. */
typedef struct MarvelOriginalAnimatorMessageIndexOps {
    void *ctx;
    const MarvelOriginalAnimatorQueryOps *query;
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*messages)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*get_enumerator)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*move_next)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*current_message)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*dispose_enumerator)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
    /* Original source isinst; actual cast result may be null. */
    bool (*as_string_message)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*as_custom_message)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*string_data)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*string_equality)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool *);
    /* Actual original CustomMessageTypes enum has Int32 backing. */
    bool (*custom_type)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t *);
} MarvelOriginalAnimatorMessageIndexOps;

bool marvel_original_animator_index_of_string_message(const MarvelOriginalAnimatorMessageIndexOps *,const MarvelOriginalAnimatorCall *,int32_t,MarvelOriginalAnimatorRef,int32_t,int32_t *);
bool marvel_original_animator_last_index_of_string_message(const MarvelOriginalAnimatorMessageIndexOps *,const MarvelOriginalAnimatorCall *,int32_t,MarvelOriginalAnimatorRef,int32_t,int32_t *);
bool marvel_original_animator_time_until_string_message(const MarvelOriginalAnimatorMessageIndexOps *,const MarvelOriginalAnimatorCall *,int32_t,MarvelOriginalAnimatorRef,int32_t,float *);
bool marvel_original_animator_index_of_custom_message(const MarvelOriginalAnimatorMessageIndexOps *,const MarvelOriginalAnimatorCall *,int32_t,int32_t,int32_t,int32_t *);
bool marvel_original_animator_last_index_of_custom_message(const MarvelOriginalAnimatorMessageIndexOps *,const MarvelOriginalAnimatorCall *,int32_t,int32_t,int32_t,int32_t *);
bool marvel_original_animator_time_until_custom_message(const MarvelOriginalAnimatorMessageIndexOps *,const MarvelOriginalAnimatorCall *,int32_t,int32_t,int32_t,float *);
#endif
