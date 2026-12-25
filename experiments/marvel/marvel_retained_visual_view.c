#include "marvel_retained_visual_view.h"
#include <string.h>
static const MarvelRetainedAnimAsset*find(const MarvelRetainedAnimOwner*o,const char*key){
 if(!o||!o->accepted_manifest||!key||!*key)return NULL;
 for(size_t i=0;i<o->count;i++)if(o->assets[i].native_key&&!strcmp(o->assets[i].native_key,key))return o->assets+i;
 return NULL;
}
static bool backing(const MarvelRetainedVisualView*v,const MarvelRetainedAnimAsset*a){
 if(!v||!a||!v->ops||!v->native_key||!v->visual_blob||!v->extent||!v->visual_generation||
    !marvel_retained_anim_owns(v->master,a)||a->backing.blob_bytes!=v->extent||
    strcmp(a->native_key,v->native_key)||!a->parsed.blob||
    !v->ops->owns_visual_material(v->ops->ctx,v->native_key,v->visual_blob,v->extent,v->visual_generation)||
    memcmp(a->parsed.blob,v->visual_blob,v->extent))return false;
 MarvelCookedBytes k={(const uint8_t*)a->source_key,strlen(a->source_key)};
 return v->ops->owns_original_animator(v->ops->ctx,k,a->source_data,a->source_generation);
}
bool marvel_retained_visual_view_bind(MarvelRetainedVisualView*v,const MarvelRetainedAnimOwner*o,
 const MarvelRetainedVisualViewOps*ops,const void*consumer,uint64_t allocation,const char*key,const void*blob,
 size_t extent,uint64_t visual,int32_t palette,int32_t variant){
 if(!v||v->live||v->view.live||!ops||!ops->owns_original_animator||!ops->owns_visual_material||
    !ops->owns_consumer||!ops->owns_retired_consumer||!consumer||!allocation||!ops->owns_consumer(ops->ctx,consumer,allocation))return false;
 const MarvelRetainedAnimAsset*a=find(o,key);
 *v=(MarvelRetainedVisualView){.master=o,.ops=ops,.consumer=consumer,.visual_blob=blob,.native_key=key,.extent=extent,
    .visual_generation=visual,.allocation_generation=allocation};
 if(!backing(v,a)||!marvel_retained_anim_create_view(o,a,palette,variant,&v->view)){memset(v,0,sizeof *v);return false;}
 v->live=true;return true;
}
bool marvel_retained_visual_view_live(const MarvelRetainedVisualView*v){
 return v&&v->live&&v->consumer&&v->allocation_generation&&v->view.asset&&
    v->ops->owns_consumer(v->ops->ctx,v->consumer,v->allocation_generation)&&backing(v,v->view.asset)&&
    marvel_retained_anim_owns_view(v->master,&v->view);
}
const AnimSet*marvel_retained_visual_view_anim(const MarvelRetainedVisualView*v){
 return marvel_retained_visual_view_live(v)?&v->view.native_view:NULL;
}
bool marvel_retained_visual_view_retire(MarvelRetainedVisualView*v){
 if(!v||!v->live||!v->ops||!v->ops->owns_retired_consumer(v->ops->ctx,v->consumer,v->allocation_generation)||
    !marvel_retained_anim_owns_view(v->master,&v->view))return false;
 if(!marvel_retained_anim_release_view_checked(&v->view))return false;memset(v,0,sizeof *v);return true;
}
