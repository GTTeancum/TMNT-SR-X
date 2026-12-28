#include "marvel_source_menu_controller_id_reset.h"
/* Original exact #19937 direct base.Reset (#19886 literal ret), then
 * ordered two direction and thirteen scalar named ID newobj/setter calls.
 * Prior successfully published fields survive failed later source operation.
 * No old-field read, cache reuse, activation or Tick. */
bool marvel_source_menu_controller_reset_ids(const MarvelSourceMenuControllerIdResetOps *o,const MarvelSourceScalarController *c)
{
    const MarvelSourceControllerActionSetOps *owner=o&&o->metadata&&o->metadata->base?o->metadata->base->owner:0;
    const MarvelSourceInputScalarOps *s=owner&&owner->lifecycle?owner->lifecycle->scalar:0;
    static const struct {
        MarvelSourceMenuResetIdLiteral literal;
        MarvelSourceMenuDirectionIdField field;
    } directions[]={
        {MARVEL_SOURCE_RESET_MENU_MOVE,MARVEL_SOURCE_MENU_MOVE},
        {MARVEL_SOURCE_RESET_MENU_MOVE_SECONDARY,MARVEL_SOURCE_MENU_MOVE_SECONDARY}
    };
    static const struct {
        MarvelSourceMenuResetIdLiteral literal;
        MarvelSourceMenuScalarIdField field;
    } actions[]={
        {MARVEL_SOURCE_RESET_MENU_ACCEPT,MARVEL_SOURCE_MENU_ACCEPT},
        {MARVEL_SOURCE_RESET_MENU_CANCEL,MARVEL_SOURCE_MENU_CANCEL},
        {MARVEL_SOURCE_RESET_MENU_UP,MARVEL_SOURCE_MENU_UP},
        {MARVEL_SOURCE_RESET_MENU_DOWN,MARVEL_SOURCE_MENU_DOWN},
        {MARVEL_SOURCE_RESET_MENU_LEFT,MARVEL_SOURCE_MENU_LEFT},
        {MARVEL_SOURCE_RESET_MENU_RIGHT,MARVEL_SOURCE_MENU_RIGHT},
        {MARVEL_SOURCE_RESET_MENU_PAUSE,MARVEL_SOURCE_MENU_PAUSE},
        {MARVEL_SOURCE_RESET_MENU_START,MARVEL_SOURCE_MENU_START},
        {MARVEL_SOURCE_RESET_MENU_BACK,MARVEL_SOURCE_MENU_BACK},
        {MARVEL_SOURCE_RESET_MENU_X,MARVEL_SOURCE_MENU_X},
        {MARVEL_SOURCE_RESET_MENU_Y,MARVEL_SOURCE_MENU_Y},
        {MARVEL_SOURCE_RESET_MENU_LB,MARVEL_SOURCE_MENU_LB},
        {MARVEL_SOURCE_RESET_MENU_RB,MARVEL_SOURCE_MENU_RB}
    };
    if(!s||!c||!marvel_source_controller_base_reset(owner,c))return false;
    for(unsigned i=0;i<sizeof directions/sizeof directions[0];++i){
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceDirectionId *id=0;
        if(!o->get_literal||!o->get_literal(s->ctx,directions[i].literal,&name)||!name||
           !o->construct_direction_id||!o->construct_direction_id(s->ctx,name,&id)||!id||
           !marvel_source_menu_controller_set_direction_id(o->metadata,c,directions[i].field,id))return false;
    }
    for(unsigned i=0;i<sizeof actions/sizeof actions[0];++i){
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceScalarId *id=0;
        if(!o->get_literal||!o->get_literal(s->ctx,actions[i].literal,&name)||!name||
           !o->construct_scalar_id||!o->construct_scalar_id(s->ctx,name,&id)||!id||
           !marvel_source_menu_controller_set_scalar_id(o->metadata,c,actions[i].field,id))return false;
    }
    return true;
}
