#include "marvel_original_character_component_foreach.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool child_lifecycle(const MarvelCharacterComponentForeachOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef ref,MarvelComponentMethod slot,MarvelOverlayLifecycleMethod overlay_method){
    MarvelOriginalComponentCall child={0};unsigned method;
    if(!ref||!o->resolve_virtual_visit||!o->resolve_virtual_visit(c,a,ref,slot,&method,&child)||child.component!=ref||!child.source_visit||child.source_visit==a->source_visit)return false;
    if(method==(unsigned)slot)return marvel_original_component_base_lifecycle(o->component,c,&child,slot)==DONE;
    if(method==(unsigned)overlay_method)return marvel_original_overlay_lifecycle(o->overlay,c,&child,overlay_method,false)==DONE;
    return false;
}
MarvelComponentStatus marvel_original_character_component_foreach(const MarvelCharacterComponentForeachOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterComponentForeachMethod m){
    unsigned entry,continuation;MarvelComponentMethod slot;MarvelOverlayLifecycleMethod overlay_method;
    MarvelOriginalAnimatorRef list,cursor,ref;bool more,ok=true;
    switch(m){
    case MARVEL_CHAR_INIT_FOREACH:entry=0x0443;continuation=0x0476;slot=MARVEL_COMPONENT_INIT;overlay_method=MARVEL_OVERLAY_INIT;break;
    case MARVEL_CHAR_RESET_FOREACH:entry=0x0006;continuation=0x0039;slot=MARVEL_COMPONENT_RESET;overlay_method=MARVEL_OVERLAY_RESET;break;
    case MARVEL_CHAR_UNINIT_FOREACH:entry=0x0000;continuation=0x0033;slot=MARVEL_COMPONENT_UNINIT;overlay_method=MARVEL_OVERLAY_UNINIT;break;
    default:return NS;
    }
    if(!o||!a||!a->object||!a->source_visit||!o->owns_foreach||!o->owns_foreach(c,a,m,entry,continuation))return NS;
    if(!o->dispose||!o->component||!o->component->components_field||!o->component->components_field(c,a,&list)||!list||!o->get_enumerator||!o->get_enumerator(c,a,list,&cursor)||!cursor)return INC;
    for(;;){
        if(!o->move_next||!o->move_next(c,a,cursor,&more)){ok=false;break;}
        if(!more)break;
        if(!o->current||!o->current(c,a,cursor,&ref)||!child_lifecycle(o,c,a,ref,slot,overlay_method)){ok=false;break;}
    }
    if(!o->dispose(c,a,cursor))ok=false;
    return ok?DONE:INC;
}
