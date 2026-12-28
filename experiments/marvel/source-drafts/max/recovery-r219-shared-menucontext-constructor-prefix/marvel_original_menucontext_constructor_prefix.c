#include "marvel_original_menucontext_constructor_prefix.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool sound_child(const MarvelOriginalMenuContextCtorPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalMenuContextCtorField field,const MarvelOriginalFSMCall *fsm,const MarvelOriginalMenuSoundChild *prior,MarvelOriginalMenuSoundChild *out)
{
    *out=(MarvelOriginalMenuSoundChild){0};
    if (!o->sound || !CALL(o,reserve_sound_id,a,field,out) || !out->ref || out->ref==a->object || out->ref==fsm->fsm ||
        !out->source_visit || out->source_visit==a->source_visit || out->source_visit==fsm->source_visit ||
        !marvel_original_representative_valid(out->id) ||
        (prior && (out->ref==prior->ref || mscc_same(out->id,prior->id) || out->source_visit==prior->source_visit)) ||
        !CALL(o,owns_sound_id_ctor,a,field,out,o->sound) ||
        marvel_original_indexed_ctor_entry(out->id,o->sound,MARVEL_ORIGINAL_INDEXED_CTOR_SOUND,false,(MarvelOriginalCollectionValue){0})!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED) return false;
    return CALL(o,store_sound_id,a,field,out->ref);
}
bool marvel_original_menu_context_constructor_prefix(const MarvelOriginalMenuContextCtorPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalFSMCall f={0};MarvelOriginalMenuSoundChild confirm={0},cancel={0};
    MarvelOriginalContextConstructorRef base={0};
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,13895) ||
        !CALL(o,reserve_fsm,a,&f) || !f.fsm || f.fsm==a->object || !f.source_visit || f.source_visit==a->source_visit ||
        !marvel_original_fsm_ctor(o->fsm,&f) || !CALL(o,store_fsm,a,f.fsm) ||
        !sound_child(o,a,MARVEL_MENU_CONTEXT_CONFIRM_SOUND,&f,0,&confirm) ||
        !sound_child(o,a,MARVEL_MENU_CONTEXT_CANCEL_SOUND,&f,&confirm,&cancel) ||
        !o->context || !CALL(o,context_ctor_visit,a,&base) || !marvel_original_representative_valid(base.context) ||
        !marvel_original_representative_valid(base.actual_constructor_occurrence) ||
        !CALL(o,owns_same_context_ctor,a,&base,o->context)) return false;
    /* Same allocation (actual derived runtime type), not separately
     * constructed Context or guessed typename. Canonical source
     * NetworkChannelID metadata only, no network activity. */
    return marvel_original_context_construct_with_shared_network_id(&base,o->context)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef CALL
