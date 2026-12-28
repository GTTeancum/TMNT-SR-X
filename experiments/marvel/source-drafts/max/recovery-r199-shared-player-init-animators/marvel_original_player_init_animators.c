#include "marvel_original_player_init_animators.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool field(const MarvelOriginalPlayerInitAnimatorsOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerAnimatorField f,MarvelOriginalAnimatorRef *retained)
{
    MarvelOriginalAnimatorRef r=0;
    if (!CALL(o,animator_field,a,f,&r) || !r || (*retained && *retained!=r)) return false;
    *retained=r;return true;
}
static bool visit(const MarvelOriginalPlayerInitAnimatorsOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef r,unsigned offset,unsigned method,MarvelOriginalAnimatorCall *q)
{
    *q=(MarvelOriginalAnimatorCall){0};
    return CALL(o,animator_visit,a,r,offset,method,q) && q->animator==r && q->source_visit;
}
static bool pair(const MarvelOriginalPlayerInitAnimatorsOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerAnimatorField f,unsigned path_offset,unsigned init_offset,MarvelOriginalPlayerInitLiteral literal,MarvelOriginalAnimatorRef *retained,MarvelOriginalAnimatorRef prior1,MarvelOriginalAnimatorRef prior2,MarvelOriginalAnimatorRef prior3)
{
    MarvelOriginalAnimatorRef path=0,settings=0;MarvelOriginalAnimatorCall q;
    if (!field(o,a,f,retained) || *retained==prior1 || *retained==prior2 || *retained==prior3) return false;
    if (f==MARVEL_PLAYER_SPECIAL_HUD_ANIMATOR) {
        if (!CALL(o,game_settings,a,&settings) || !settings || !CALL(o,special_hud_animation_set,a,settings,&path)) return false;
    } else if (!CALL(o,literal,a,literal,&path) || !path) return false;
    return visit(o,a,*retained,path_offset,16842,&q) && marvel_original_animator_set_animation_set_path(o->path,&q,path) &&
        field(o,a,f,retained) && visit(o,a,*retained,init_offset,16898,&q) && marvel_original_animator_init(o->init,&q);
}
static bool set_name(const MarvelOriginalPlayerInitAnimatorsOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerAnimatorField f,MarvelOriginalAnimatorRef retained,unsigned offset,MarvelOriginalPlayerInitLiteral literal)
{
    MarvelOriginalAnimatorRef name=0;MarvelOriginalAnimatorCall q;
    return field(o,a,f,&retained) && CALL(o,literal,a,literal,&name) && name &&
        visit(o,a,retained,offset,16857,&q) && marvel_original_animator_set_current_animation_name(o->setter,&q,name);
}
bool marvel_original_player_init_animators(const MarvelOriginalPlayerInitAnimatorsOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,9592) || !CALL(o,completed_prefix,a)) return false;
    MarvelOriginalAnimatorRef hud=0,spawn=0,out=0,in=0;
    return pair(o,a,MARVEL_PLAYER_SPECIAL_HUD_ANIMATOR,0x0098,0x00a3,MARVEL_PLAYER_SPAWN_ANIMATION_SET,&hud,0,0,0) &&
        pair(o,a,MARVEL_PLAYER_SPAWN_ID_ANIMATOR,0x00b3,0x00be,MARVEL_PLAYER_SPAWN_ANIMATION_SET,&spawn,hud,0,0) &&
        pair(o,a,MARVEL_PLAYER_SWAP_OUT_FX,0x00ce,0x00d9,MARVEL_PLAYER_SWAP_ANIMATION_SET,&out,hud,spawn,0) &&
        set_name(o,a,MARVEL_PLAYER_SWAP_OUT_FX,out,0x00e9,MARVEL_PLAYER_SWAP_OUT_ANIMATION) &&
        pair(o,a,MARVEL_PLAYER_SWAP_IN_FX,0x00f9,0x0104,MARVEL_PLAYER_SWAP_ANIMATION_SET,&in,hud,spawn,out) &&
        set_name(o,a,MARVEL_PLAYER_SWAP_IN_FX,in,0x0114,MARVEL_PLAYER_SWAP_IN_ANIMATION);
}
#undef CALL
