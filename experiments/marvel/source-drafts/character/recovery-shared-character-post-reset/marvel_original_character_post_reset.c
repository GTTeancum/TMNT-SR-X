#include "marvel_original_character_post_reset.h"
MarvelComponentStatus marvel_original_character_post_reset(const MarvelCharacterPostResetOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 MarvelOriginalGameObjectCall base={0};MarvelOriginalAnimatedObjectCall child={0};
 if(!o||!a||!a->object||!a->source_visit||!o->owns_body||!o->owns_body(c,a))return MARVEL_COMPONENT_NOT_STARTED;
 if(!o->base||!o->base_visit||!o->base_visit(c,a,&base)||base.object!=a->object||!base.source_visit||base.source_visit==a->source_visit||!marvel_original_game_object_post_reset(o->base,&base))return MARVEL_COMPONENT_INCOMPLETE;
 if(!o->foreach||!o->foreach_visit||!o->foreach_visit(c,a,&child)||child.object!=a->object||!child.source_visit||child.source_visit==a->source_visit||child.source_visit==base.source_visit||marvel_original_character_component_foreach(o->foreach,c,&child,MARVEL_CHAR_POST_RESET_FOREACH)!=MARVEL_COMPONENT_COMPLETE)return MARVEL_COMPONENT_INCOMPLETE;
 return MARVEL_COMPONENT_COMPLETE;
}
