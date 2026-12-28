#include "marvel_original_tinted_overlay_lifecycle.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
bool marvel_original_animator_data_has_indexed_shader(const MarvelIndexedShaderQueryOps*o,void*c,const MarvelOriginalAnimationMetadataCall*a,bool*out){
 MarvelOriginalAnimatorRef ref;
 if(!o||!a||!a->object||!a->source_visit||!out||!o->owns_body||!o->owns_body(c,a)||!o->indexed_shader_data_field||!o->indexed_shader_data_field(c,a,&ref))return false;
 *out=ref!=0;return true;
}
static bool has_indexed(const MarvelTintedOverlayLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,bool*out){
 const MarvelOverlayLifecycleOps*b=o->common->overlay;
 if(!b||!b->animator||!b->animator->lifecycle||!b->animator->lifecycle->setter||!b->animator->lifecycle->setter->play)return false;
 const MarvelOriginalAnimatorQueryOps*q=b->animator->lifecycle->setter->play->query;
 MarvelOriginalAnimatorRef animator,data;MarvelOriginalAnimatorCall visit={0};MarvelOriginalAnimationMetadataCall child={0};
 return q&&b->animator_field&&b->animator_field(c,a,&animator)&&animator&&b->animator_visit&&b->animator_visit(c,a,animator,16815,&visit)&&visit.animator==animator&&visit.source_visit&&visit.source_visit!=a->source_visit&&q->owns_body&&q->owns_body(q->ctx,&visit,16815)&&q->animation_data&&q->animation_data(q->ctx,&visit,&data)&&data&&o->data_has_indexed_visit&&o->data_has_indexed_visit(c,&visit,data,&child)&&child.object==data&&child.source_visit&&child.source_visit!=visit.source_visit&&child.source_visit!=a->source_visit&&marvel_original_animator_data_has_indexed_shader(o->indexed,c,&child,out);
}
MarvelComponentStatus marvel_original_tinted_overlay_lifecycle(const MarvelTintedOverlayLifecycleOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelTintedOverlayMethod m){
 MarvelOriginalComponentCall base={0};MarvelOriginalAnimatorRef manager,shader,fx;bool editor,indexed;MarvelOverlayLifecycleMethod b;
 if(!o||!a||!a->component||!a->source_visit||(m!=MARVEL_TINTED_OVERLAY_INIT&&m!=MARVEL_TINTED_OVERLAY_UNINIT)||!o->owns_body||!o->owns_body(c,a,m))return NS;
 const MarvelTintedOverlayResetOps*common=o->common;
 b=m==MARVEL_TINTED_OVERLAY_INIT?MARVEL_OVERLAY_INIT:MARVEL_OVERLAY_UNINIT;
 if(!common||!common->overlay||!o->base_lifecycle_visit||!o->base_lifecycle_visit(c,a,b,&base)||base.component!=a->component||!base.source_visit||base.source_visit==a->source_visit||marvel_original_overlay_lifecycle(common->overlay,c,&base,b,false)!=DONE)return INC;
 if(m==MARVEL_TINTED_OVERLAY_UNINIT){
  if(!common->tinted_flash_field||!common->tinted_flash_field(c,a,&fx))return INC;
  if(fx&&(!o->virtual_flash_lifecycle||!o->virtual_flash_lifecycle(c,a,fx,17933)))return INC;
  return o->store_tinted_flash_field&&o->store_tinted_flash_field(c,a,0)?DONE:INC;
 }
 if(!common->context_manager_singleton||!common->context_manager_singleton(c,a,&manager)||!manager||!common->editor_mode||!common->editor_mode(c,a,manager,&editor))return INC;
 if(editor)return DONE;
 if(!has_indexed(o,c,a,&indexed)||!o->game_context_singleton||!o->game_context_singleton(c,a,&manager)||!manager||!o->shader_getter||!o->shader_getter(c,a,manager,indexed?139:138,&shader)||!o->construct_flash||!o->construct_flash(c,a,indexed?17903:17943,shader,&fx)||!fx||!o->store_tinted_flash_field||!o->store_tinted_flash_field(c,a,fx)||!common->tinted_flash_field||!common->tinted_flash_field(c,a,&fx)||!fx)return INC;
 return o->virtual_flash_lifecycle&&o->virtual_flash_lifecycle(c,a,fx,17932)?DONE:INC;
}
#undef NS
#undef INC
#undef DONE
