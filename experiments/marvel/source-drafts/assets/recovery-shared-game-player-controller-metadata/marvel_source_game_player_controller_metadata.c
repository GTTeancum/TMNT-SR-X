#include "marvel_source_game_player_controller_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceGamePlayerControllerMetadataOps *o)
{return o&&o->base&&o->base->base&&o->base->base->owner&&o->base->base->owner->lifecycle?o->base->base->owner->lifecycle->scalar:0;}
/* Game.exe #3758 calls original PlayerController ctor only. */
bool marvel_source_game_player_controller_ctor(const MarvelSourceGamePlayerControllerMetadataOps *o,const MarvelSourceScalarController *c)
{return scalar(o)&&marvel_source_player_controller_ctor(o->base,c);}
/* Game.exe #3759–78 direct nullable typed metadata fields, not input. */
bool marvel_source_game_player_controller_get_direction_id(const MarvelSourceGamePlayerControllerMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceGameControllerDirectionField field,const MarvelSourceDirectionId **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceDirectionId *v=0;
    if(!s||!c||!out||field<MARVEL_SOURCE_GAME_MOVEMENT_ANALOG||field>MARVEL_SOURCE_GAME_MOVEMENT_DIGITAL||
       !o->get_direction||!o->get_direction(s->ctx,c,field,&v))return false;
    *out=v;return true;
}
bool marvel_source_game_player_controller_set_direction_id(const MarvelSourceGamePlayerControllerMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceGameControllerDirectionField field,const MarvelSourceDirectionId *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&c&&field>=MARVEL_SOURCE_GAME_MOVEMENT_ANALOG&&field<=MARVEL_SOURCE_GAME_MOVEMENT_DIGITAL&&
        o->set_direction&&o->set_direction(s->ctx,c,field,v);
}
bool marvel_source_game_player_controller_get_scalar_id(const MarvelSourceGamePlayerControllerMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceGameControllerScalarField field,const MarvelSourceScalarId **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarId *v=0;
    if(!s||!c||!out||field<MARVEL_SOURCE_GAME_JUMP||field>MARVEL_SOURCE_GAME_PAUSE||
       !o->get_scalar||!o->get_scalar(s->ctx,c,field,&v))return false;
    *out=v;return true;
}
bool marvel_source_game_player_controller_set_scalar_id(const MarvelSourceGamePlayerControllerMetadataOps *o,const MarvelSourceScalarController *c,MarvelSourceGameControllerScalarField field,const MarvelSourceScalarId *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&c&&field>=MARVEL_SOURCE_GAME_JUMP&&field<=MARVEL_SOURCE_GAME_PAUSE&&
        o->set_scalar&&o->set_scalar(s->ctx,c,field,v);
}
/* Game.exe #3779 direct MenuController.Reset, then exact original two
 * direction and eight scalar named ID newobj/store pairs. Native input,
 * action dispatch, or physical selection are not part of this body. */
bool marvel_source_game_player_controller_reset_ids(const MarvelSourceGamePlayerControllerMetadataOps *o,const MarvelSourceScalarController *c)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    static const struct {MarvelSourceGameControllerIdLiteral literal;MarvelSourceGameControllerDirectionField field;} dirs[]={
        {MARVEL_SOURCE_GAME_PLAYER_MOVE_ANALOG,MARVEL_SOURCE_GAME_MOVEMENT_ANALOG},
        {MARVEL_SOURCE_GAME_PLAYER_MOVE_DIGITAL,MARVEL_SOURCE_GAME_MOVEMENT_DIGITAL}
    };
    static const struct {MarvelSourceGameControllerIdLiteral literal;MarvelSourceGameControllerScalarField field;} actions[]={
        {MARVEL_SOURCE_GAME_PLAYER_JUMP,MARVEL_SOURCE_GAME_JUMP},
        {MARVEL_SOURCE_GAME_PLAYER_ATTACK,MARVEL_SOURCE_GAME_ATTACK},
        {MARVEL_SOURCE_GAME_PLAYER_POWER_ATTACK,MARVEL_SOURCE_GAME_POWER_ATTACK},
        {MARVEL_SOURCE_GAME_PLAYER_SPECIAL_ATTACK,MARVEL_SOURCE_GAME_SPECIAL_ATTACK},
        {MARVEL_SOURCE_GAME_PLAYER_DODGE_BLOCK_PARRY,MARVEL_SOURCE_GAME_DODGE_BLOCK_PARRY},
        {MARVEL_SOURCE_GAME_PLAYER_TEAM_SWAP,MARVEL_SOURCE_GAME_TEAM_SWAP},
        {MARVEL_SOURCE_GAME_PLAYER_SHOW_ID,MARVEL_SOURCE_GAME_SHOW_PLAYER_ID},
        {MARVEL_SOURCE_GAME_PLAYER_PAUSE,MARVEL_SOURCE_GAME_PAUSE}
    };
    if(!s||!c||!o->named||!o->named->reset||!o->named->reset->metadata||
       o->named->reset->metadata->base!=o->base->base||
       !marvel_source_menu_controller_reset_ids_composed(o->named,c))return false;
    for(unsigned j=0;j<sizeof dirs/sizeof dirs[0];++j){
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceDirectionId *id=0;
        if(!o->get_literal||!o->get_literal(s->ctx,dirs[j].literal,&name)||!name||
           !marvel_source_named_construct_direction_id(o->named,name,&id)||!id||
           !marvel_source_game_player_controller_set_direction_id(o,c,dirs[j].field,id))return false;
    }
    for(unsigned j=0;j<sizeof actions/sizeof actions[0];++j){
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceScalarId *id=0;
        if(!o->get_literal||!o->get_literal(s->ctx,actions[j].literal,&name)||!name||
           !marvel_source_named_construct_scalar_id(o->named,name,&id)||!id||
           !marvel_source_game_player_controller_set_scalar_id(o,c,actions[j].field,id))return false;
    }
    return true;
}
