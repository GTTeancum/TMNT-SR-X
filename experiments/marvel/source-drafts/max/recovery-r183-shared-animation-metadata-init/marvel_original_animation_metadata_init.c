#include "marvel_original_animation_metadata_init.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_body,c,method);}
static bool enter(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c,unsigned method,bool *already)
{
    return own(o,c,method) && CALL(o,initialized,c,already) &&
        (*already || CALL(o,set_initialized,c,true));
}
static bool child(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c,MarvelOriginalAnimatorRef ref,unsigned method,MarvelOriginalAnimationMetadataCall *out)
{
    *out=(MarvelOriginalAnimationMetadataCall){0};
    return ref && CALL(o,child_visit,c,ref,method,out) && out->object==ref && out->source_visit;
}
static bool frame_entries(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c,MarvelOriginalFrameMetadataKind kind)
{
    MarvelOriginalAnimatorRef list=0,en=0;
    if (!CALL(o,frame_metadata_list,c,kind,&list) || !list || !CALL(o,enumerator,c,list,&en) || !en) return false;
    bool ok=true,more;
    for(;;){
        if (!CALL(o,move_next,c,en,&more)) {ok=false;break;}
        if (!more) break;
        MarvelOriginalAnimatorRef obj=0,dict=0,name=0;
        if (!CALL(o,current,c,en,&obj) || !obj ||
            (kind!=MARVEL_FRAME_ANCHOR_POINT && !CALL(o,hitbox_setup,c,obj)) ||
            !CALL(o,frame_metadata_dictionary,c,kind,&dict) || !dict ||
            !CALL(o,metadata_name,c,kind,obj,&name) ||
            !CALL(o,set_metadata_by_name,c,kind,dict,name,obj)) {ok=false;break;}
    }
    bool retired=CALL(o,dispose,c,en);
    return ok && retired;
}
bool marvel_original_frame_init(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c)
{
    bool already;
    if (!enter(o,c,17034,&already)) return false;
    return already || (frame_entries(o,c,MARVEL_FRAME_ATTACK_BOX) &&
        frame_entries(o,c,MARVEL_FRAME_VULNERABILITY_BOX) && frame_entries(o,c,MARVEL_FRAME_ANCHOR_POINT));
}
bool marvel_original_animation_init(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c)
{
    bool already;
    if (!enter(o,c,17046,&already)) return false;
    if (already) return true;
    MarvelOriginalAnimatorRef list=0,en=0;
    if (!CALL(o,frames,c,&list) || !list || !CALL(o,enumerator,c,list,&en) || !en) return false;
    bool ok=true,more;
    for(;;){
        if (!CALL(o,move_next,c,en,&more)) {ok=false;break;}
        if (!more) break;
        MarvelOriginalAnimatorRef f=0;
        MarvelOriginalAnimationMetadataCall call;
        if (!CALL(o,current,c,en,&f) || !child(o,c,f,17034,&call) ||
            !marvel_original_frame_init(o,&call)) {ok=false;break;}
    }
    bool retired=CALL(o,dispose,c,en);
    return ok && retired;
}
bool marvel_original_animator_data_init(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c)
{
    bool already;
    if (!enter(o,c,16988,&already)) return false;
    if (already) return true;
    MarvelOriginalAnimatorRef dict=0;
    if (!CALL(o,animation_indexes_by_name,c,&dict) || !dict || !CALL(o,clear_index_dictionary,c,dict)) return false;
    /* Original list Count at each loop bound, fresh list index then
     * typed child Init, fresh dictionary and actual local animation.Name.
     * Indexer assignment preserves source overwrite of duplicate names. */
    for(int32_t i=0;;i++){
        MarvelOriginalAnimatorRef list=0,a=0,name=0;
        int32_t count;
        MarvelOriginalAnimationMetadataCall call;
        if (!CALL(o,animations,c,&list) || !list || !CALL(o,animation_count,c,list,&count) || count<0) return false;
        if (i>=count) break;
        if (!CALL(o,animations,c,&list) || !list || !CALL(o,animation_at,c,list,i,&a) ||
            !child(o,c,a,17046,&call) || !marvel_original_animation_init(o,&call) ||
            !CALL(o,animation_indexes_by_name,c,&dict) || !dict || !CALL(o,animation_name,c,a,&name) ||
            !CALL(o,set_animation_index,c,dict,name,i)) return false;
    }
    return true;
}
bool marvel_original_animator_data_uninit(const MarvelOriginalAnimationMetadataInitOps *o,const MarvelOriginalAnimationMetadataCall *c)
{return own(o,c,16989);}
static bool animator_own(const MarvelOriginalAnimatorInitOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && CALL(o,owns_body,c,method);}
bool marvel_original_animator_init(const MarvelOriginalAnimatorInitOps *o,const MarvelOriginalAnimatorCall *c)
{
    if (!animator_own(o,c,16898) || !o->lifecycle || !o->lifecycle->setter ||
        !o->lifecycle->setter->play || !o->lifecycle->setter->play->query) return false;
    const MarvelOriginalAnimatorDataLifecycleOps *l=o->lifecycle;
    const MarvelOriginalAnimatorPlayOps *p=l->setter->play;
    const MarvelOriginalAnimatorQueryOps *q=p->query;
    MarvelOriginalAnimatorRef d=0,path=0;
    if (!CALL(p,set_visible,c,true) || !CALL(l,set_blink_type,c,0) || !CALL(l,set_blink_texture,c,0) ||
        !CALL0(l,set_blink_color_white,c) || !CALL(l,set_blink_time,c,.1f) || !CALL(p,store_play_reversed,c,false) ||
        !CALL(o,set_audio_message_enabled,c,true) || !CALL(q,animation_data,c,&d)) return false;
    if (!d) return CALL(o,animation_set_path,c,&path) && CALL(o,warn_unloaded_animation_data,c,path);
    MarvelOriginalAnimationMetadataCall call={0};
    return CALL(q,animation_data,c,&d) && d && CALL(o,data_visit,c,d,&call) && call.object==d && call.source_visit &&
        marvel_original_animator_data_init(o->metadata,&call);
}
bool marvel_original_animator_uninit(const MarvelOriginalAnimatorInitOps *o,const MarvelOriginalAnimatorCall *c)
{return animator_own(o,c,16899);}
#undef CALL
#undef CALL0
