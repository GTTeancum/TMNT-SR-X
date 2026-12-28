#include "marvel_original_animation_metadata_registration.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
bool marvel_original_hitbox_setup(const MarvelOriginalHitBoxSetupOps *o,const MarvelOriginalAnimationMetadataCall *c)
{
    if (!o || !c || !c->object || !c->source_visit || !CALL(o,owns_body,c,17004)) return false;
    MarvelOriginalAnimatorRef name=0,literal=0;
    if (!CALL(o,name,c,&name)) return false;
    /* Original source semantic string comparisons in exact order;
     * BoxType enum Int32 setters, unmatched leaves original field. */
    static const struct {MarvelOriginalHitBoxNameLiteral literal;int32_t type;} p[]={
        {MARVEL_HITBOX_SHIELD,2},{MARVEL_HITBOX_BODY_SHIELD,4},{MARVEL_HITBOX_DODGE,32},
        {MARVEL_HITBOX_INSTANT_KO,64},{MARVEL_HITBOX_BODY_ATTACK,8},{MARVEL_HITBOX_GRAB,16}
    };
    for(unsigned i=0;i<sizeof(p)/sizeof(*p);i++){
        bool equal;
        if (!CALL(o,source_string_literal,c,p[i].literal,&literal) || !literal ||
            !CALL(o,string_equality,c,name,literal,&equal)) return false;
        if (equal) return CALL(o,set_box_type,c,p[i].type);
    }
    return true;
}
static bool own(const MarvelOriginalAnimatorPathOps *o,const MarvelOriginalAnimatorCall *c,unsigned method)
{return o && c && c->animator && c->source_visit && CALL(o,owns_body,c,method);}
bool marvel_original_animator_load_animation_data(const MarvelOriginalAnimatorPathOps *o,const MarvelOriginalAnimatorCall *c,bool reload,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalAnimatorRef path=0;
    return own(o,c,16843) && CALL(o,animation_set_path,c,&path) &&
        CALL(o,load_typed_animation_data,c,c->animator,path,reload,out);
}
bool marvel_original_animator_set_animation_set_path(const MarvelOriginalAnimatorPathOps *o,const MarvelOriginalAnimatorCall *c,MarvelOriginalAnimatorRef path)
{
    if (!own(o,c,16842)) return false;
    bool audio,empty;
    if (!CALL(o,audio_message_enabled,c,&audio) || !CALL(o,set_audio_message_enabled,c,false) ||
        !CALL(o,store_animation_set_path,c,path) || !CALL(o,string_is_null_or_empty,c,path,&empty)) return false;
    if (!empty) {
        MarvelOriginalAnimatorRef data=0;
        if (!marvel_original_animator_load_animation_data(o,c,false,&data) ||
            !marvel_original_animator_set_animation_data(o->lifecycle,c,data,true)) return false;
    }
    /* Original final write is not in a finally; callback failure earlier
     * must not invent restoration or proceed as successful load. */
    return CALL(o,set_audio_message_enabled,c,audio);
}
#undef CALL
