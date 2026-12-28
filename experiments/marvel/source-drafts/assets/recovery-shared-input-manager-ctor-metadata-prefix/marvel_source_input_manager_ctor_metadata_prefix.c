#include "marvel_source_input_manager_ctor_metadata_prefix.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputManagerCtorMetadataPrefixOps *o)
{return o&&o->owner&&o->owner->lifecycle?o->owner->lifecycle->scalar:0;}
static bool construct_logical(const MarvelSourceInputManagerCtorMetadataPrefixOps *o,MarvelSourceInputManagerCtorName l,const MarvelSourceLogicalSteamInputHandle **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *n=0;
    const MarvelSourceLogicalSteamInputHandle *h=0;
    if(!s||!out||!o->logical||o->logical->owner!=o->owner||
       !o->get_literal||!o->get_literal(s->ctx,l,&n)||!n||
       !o->reserve_logical_handle||!o->reserve_logical_handle(s->ctx,&h)||!h||
       !marvel_source_logical_steam_handle_ctor(o->logical,h,n,0))return false;
    *out=h;return true;
}
static bool construct_logical_array(const MarvelSourceInputManagerCtorMetadataPrefixOps *o,const MarvelSourceInputManagerCtorName *names,int32_t n,MarvelSourceInputLogicalHandleArray **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    MarvelSourceInputLogicalHandleArray *a=0;
    if(!s||!out||!o->construct_logical_array||!o->construct_logical_array(s->ctx,n,&a)||!a)return false;
    for(int32_t i=0;i<n;++i){
        const MarvelSourceLogicalSteamInputHandle *h=0;
        if(!construct_logical(o,names[i],&h)||!o->store_logical_at||!o->store_logical_at(s->ctx,a,i,h))return false;
    }
    *out=a;return true;
}
bool marvel_source_input_manager_ctor_metadata_prefix(const MarvelSourceInputManagerCtorMetadataPrefixOps *o,const MarvelSourceInputManager *m)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputPlatformHandleArray *handles=0;
    const MarvelSourceInputButtonPressStateJaggedArray *states=0;
    const MarvelSourceInputActiveSetArray *sets=0;
    const MarvelSourceInputRumbleInfoArray *rumble=0;
    const MarvelSourceLogicalSteamInputHandle *a=0;
    MarvelSourceInputLogicalHandleArray *pressed=0,*start=0;
    const MarvelSourceInputLogicalActionSetDictionary *dictionary=0;
    static const MarvelSourceInputManagerCtorName pressed_names[]={
        MARVEL_SOURCE_INPUT_MANAGER_MENU_ACCEPT,MARVEL_SOURCE_INPUT_MANAGER_MENU_CANCEL,
        MARVEL_SOURCE_INPUT_MANAGER_MENU_X,MARVEL_SOURCE_INPUT_MANAGER_MENU_Y,MARVEL_SOURCE_INPUT_MANAGER_MENU_PAUSE
    };
    static const MarvelSourceInputManagerCtorName start_names[]={
        MARVEL_SOURCE_INPUT_MANAGER_PLAYER_PAUSE,MARVEL_SOURCE_INPUT_MANAGER_MENU_PAUSE
    };
    /* Original four exact distinct array allocations and immediately
     * assigned fields, no actual element reads/current state query. */
    if(!s||!m||!o->construct_handles||!o->construct_handles(s->ctx,16,&handles)||!handles||
       !o->write_handles||!o->write_handles(s->ctx,m,handles)||
       !o->construct_input_states||!o->construct_input_states(s->ctx,16,&states)||!states||
       !o->write_input_states||!o->write_input_states(s->ctx,m,states)||
       !o->construct_active_sets||!o->construct_active_sets(s->ctx,16,&sets)||!sets||
       !o->write_active_sets||!o->write_active_sets(s->ctx,m,sets)||
       !o->construct_rumble_infos||!o->construct_rumble_infos(s->ctx,16,&rumble)||!rumble||
       !o->write_rumble_infos||!o->write_rumble_infos(s->ctx,m,rumble)||
       !construct_logical(o,MARVEL_SOURCE_INPUT_MANAGER_MENU_ACCEPT,&a)||
       !o->write_pressed_a||!o->write_pressed_a(s->ctx,m,a))return false;
    /* Original filled arrays only publish after all exact child stores. */
    if(!construct_logical_array(o,pressed_names,5,&pressed)||
       !o->write_someone_pressed||!o->write_someone_pressed(s->ctx,m,pressed)||
       !construct_logical_array(o,start_names,2,&start)||
       !o->write_someone_start||!o->write_someone_start(s->ctx,m,start)||
       !o->construct_action_sets||!o->construct_action_sets(s->ctx,&dictionary)||!dictionary||
       !o->write_action_sets||!o->write_action_sets(s->ctx,m,dictionary))return false;
    /* Actual next source call #12000 is outside this prefix. */
    return true;
}
