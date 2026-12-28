#include "marvel_original_overlay_lifecycle.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool animator_call(const MarvelOverlayLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,unsigned method){
    MarvelOriginalAnimatorRef ref;MarvelOriginalAnimatorCall child={0};
    if(!o->animator_field||!o->animator_field(c,a,&ref)||!ref||!o->animator_visit||!o->animator_visit(c,a,ref,method,&child)||child.animator!=ref||!child.source_visit||child.source_visit==a->source_visit)return false;
    if(!o->animator)return false;
    switch(method){
    case 16898:return marvel_original_animator_init(o->animator,&child);
    case 16899:return marvel_original_animator_uninit(o->animator,&child);
    case 16900:return marvel_original_animator_reset(o->animator->lifecycle,&child);
    case 16912:return o->animator->lifecycle&&marvel_original_animator_stop_request(o->animator->lifecycle->setter,&child);
    default:return false;
    }
}
MarvelComponentStatus marvel_original_overlay_lifecycle(const MarvelOverlayLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelOverlayLifecycleMethod m,bool clear_resume){
    MarvelOriginalComponentCall child={0};
    if(!o||!a||!a->component||!a->source_visit||!o->owns_body||!o->owns_body(c,a,m))return NS;
    switch(m){
    case MARVEL_OVERLAY_INIT:return animator_call(o,c,a,16898)?DONE:INC;
    case MARVEL_OVERLAY_UNINIT:return animator_call(o,c,a,16899)?DONE:INC;
    case MARVEL_OVERLAY_STOP:
        if(clear_resume&&(!o->set_can_resume||!o->set_can_resume(c,a,false)))return INC;
        return animator_call(o,c,a,16912)?DONE:INC;
    case MARVEL_OVERLAY_RESET:
        if(!animator_call(o,c,a,16900))return INC;
        if(!o->stop_visit||!o->stop_visit(c,a,&child)||child.component!=a->component||!child.source_visit||child.source_visit==a->source_visit)return INC;
        if(marvel_original_overlay_lifecycle(o,c,&child,MARVEL_OVERLAY_STOP,true)!=DONE)return INC;
        if(!o->set_can_track_owner||!o->set_can_track_owner(c,a,true))return INC;
        if(!o->set_priority_offset||!o->set_priority_offset(c,a,-0.0001f))return INC;
        return DONE;
    default:return NS;
    }
}
