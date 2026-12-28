#include "marvel_original_character_component_lifecycle.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool own_component(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelComponentMethod m){return o&&a&&a->component&&a->source_visit&&o->owns_component_body&&o->owns_component_body(c,a,m);}
MarvelComponentStatus marvel_original_component_get_owner(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*out){
    MarvelOriginalAnimatorRef r;
    if(!out||!own_component(o,c,a,MARVEL_COMPONENT_GET_OWNER))return NS;
    if(!o->owner_field||!o->owner_field(c,a,&r))return INC;
    *out=r;return DONE;
}
MarvelComponentStatus marvel_original_component_set_owner(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef owner){
    if(!own_component(o,c,a,MARVEL_COMPONENT_SET_OWNER))return NS;
    return o->set_owner_field&&o->set_owner_field(c,a,owner)?DONE:INC;
}
MarvelComponentStatus marvel_original_component_event(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelComponentMethod m){
    if(m!=MARVEL_COMPONENT_ON_ADD&&m!=MARVEL_COMPONENT_ON_REMOVE)return NS;
    return own_component(o,c,a,m)?DONE:NS;
}
static bool owner(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef component,MarvelOriginalAnimatorRef value){
    MarvelOriginalComponentCall child={0};
    return component&&o->component_setter_visit&&o->component_setter_visit(c,a,component,&child)&&child.component==component&&child.source_visit&&marvel_original_component_set_owner(o,c,&child,value)==DONE;
}
static bool event(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef component,MarvelComponentMethod expected){
    MarvelOriginalComponentCall child={0};MarvelComponentMethod method;
    return component&&o->resolve_event_visit&&o->resolve_event_visit(c,a,component,expected,&method,&child)&&method==expected&&child.component==component&&child.source_visit&&marvel_original_component_event(o,c,&child,method)==DONE;
}
MarvelComponentStatus marvel_original_character_component_lifecycle(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelComponentMethod m,MarvelOriginalAnimatorRef component){
    MarvelOriginalAnimatorRef list;bool ignored;
    if(!o||!a||!a->object||!a->source_visit||!o->owns_character_body||!o->owns_character_body(c,a,m,component))return NS;
    switch(m){
    case MARVEL_CHARACTER_ADD_COMPONENT:
        if(!o->components_field||!o->components_field(c,a,&list)||!list||!o->list_add||!o->list_add(c,a,list,component))return INC;
        if(!owner(o,c,a,component,a->object))return INC;
        return event(o,c,a,component,MARVEL_COMPONENT_ON_ADD)?DONE:INC;
    case MARVEL_CHARACTER_REMOVE_COMPONENT:
        if(!component)return DONE;
        if(!event(o,c,a,component,MARVEL_COMPONENT_ON_REMOVE))return INC;
        if(!o->components_field||!o->components_field(c,a,&list)||!list||!o->list_remove||!o->list_remove(c,a,list,component,&ignored))return INC;
        return owner(o,c,a,component,0)?DONE:INC;
    default:return NS;
    }
}

MarvelComponentStatus marvel_original_component_base_lifecycle(const MarvelComponentLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelComponentMethod m){
    if(m!=MARVEL_COMPONENT_INIT&&m!=MARVEL_COMPONENT_UNINIT&&m!=MARVEL_COMPONENT_RESET)return NS;
    return own_component(o,c,a,m)?DONE:NS;
}
