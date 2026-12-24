#include "marvel_body_retained_anim_bridge.h"
#include <string.h>

#define KEY(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool norm(MarvelCookedBytes a,const char*b){
 if(!a.data||!b||a.size!=strlen(b))return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(uint8_t)b[i])return false;
 return true;
}
static bool data_role(MarvelStage01BodyResourceRole r){
 return r==MARVEL_BODY_RES_PRIMARY_DATA||r==MARVEL_BODY_RES_SPECIAL_HUD_DATA||r==MARVEL_BODY_RES_PLAYERS_HUD_DATA||
        r==MARVEL_BODY_RES_SWAP_DATA||r==MARVEL_BODY_RES_SHADOW_DATA||r==MARVEL_BODY_RES_WEB_ROPE_DATA;
}
static bool clip_role(MarvelStage01BodyResourceRole r){
 return r==MARVEL_BODY_RES_PRIMARY_CLIP||r==MARVEL_BODY_RES_SWAP_CLIP||r==MARVEL_BODY_RES_SHADOW_CLIP||r==MARVEL_BODY_RES_WEB_ROPE_CLIP;
}
static const MarvelRetainedAnimAsset*find_asset(const MarvelRetainedAnimOwner*o,const MarvelStage01BodyNativeResourceView*v){
 if(!o||!v||!o->accepted_manifest)return NULL;
 for(size_t i=0;i<o->count;i++){
    const MarvelRetainedAnimAsset*a=o->assets+i;
    if(v->native_artifact==a->native_artifact&&v->source_artifact==a->source_artifact&&
       v->parse_generation==a->parse_generation&&v->native_anim==&a->base&&v->actual_native_key==a->native_key&&
       v->expected_backing==&a->backing&&v->native_blob_extent==a->backing.blob_bytes&&
       v->dependency.retained_lease==a->lease&&v->paged_metadata==a->paged&&
       (a->paged?marvel_retained_anim_owns_paged(o,a):marvel_retained_anim_owns(o,a)))return a;
 }
 return NULL;
}
bool marvel_body_retained_anim_owns(const MarvelRetainedAnimOwner*o,const MarvelStage01BodyNativeResourceView*v){
 const MarvelRetainedAnimAsset*a=find_asset(o,v);
 if(!a||!v->typed_input||v->template_id!=v->typed_input->source.template_id||v->native_object)return false;
 const MarvelStage01BodyDependency*d=&v->dependency;
 if(data_role(d->role))return !d->parent_resource&&d->resource==a->resource&&norm(d->requested_key,a->source_key);
 if(d->parent_resource!=a->resource)return false;
 if(clip_role(d->role)){
    int32_t ix;uint64_t id;
    return marvel_retained_anim_clip(a,d->requested_key,&ix,&id)&&id==d->resource&&ix==v->native_clip_ordinal;
 }
 if(d->role==MARVEL_BODY_RES_SILHOUETTE_PALETTE){
    int32_t raw,effective;uint64_t id;
    return marvel_retained_anim_palette(a,d->requested_key,&raw,&effective,&id)&&id==d->resource&&
       raw==d->palette_index&&v->source_palette_row_count==(int32_t)a->source_palette_rows&&
       effective==v->effective_source_palette_row&&effective==v->native_palette_row;
 }
 return false;
}
static MarvelStage01BodyNativeResourceView common(const MarvelStage01BodyInput*d,
 const MarvelRetainedAnimAsset*a,MarvelStage01BodyResourceRole role,MarvelCookedBytes key){
 return (MarvelStage01BodyNativeResourceView){.typed_input=d,.template_id=d->source.template_id,
   .dependency={.role=role,.requested_key=key,.resource=a->resource,.retained_lease=a->lease},
   .source_artifact=a->source_artifact,.native_artifact=a->native_artifact,.parse_generation=a->parse_generation,
   .native_anim=&a->base,.native_blob_extent=a->backing.blob_bytes,.actual_native_key=a->native_key,
   .expected_backing=&a->backing,.native_clip_ordinal=-1,.paged_metadata=a->paged};
}
static bool publish(MarvelStage01BodyNativeRegistry*r,const MarvelStage01BodyNativeResourceView*v){
 for(size_t i=0;i<r->count;i++){
  const MarvelStage01BodyNativeResourceView*x=r->rows+i;
  if(x->dependency.role==v->dependency.role&&x->dependency.parent_resource==v->dependency.parent_resource&&
     eq(x->dependency.requested_key,v->dependency.requested_key))
    return x->dependency.resource==v->dependency.resource&&x->dependency.retained_lease==v->dependency.retained_lease&&
      x->native_clip_ordinal==v->native_clip_ordinal&&x->native_artifact==v->native_artifact&&x->parse_generation==v->parse_generation&&x->paged_metadata==v->paged_metadata&&
      r->proof->owns_native_resource(r->proof->ctx,x);
 }
 return marvel_stage01_body_native_resource_publish(r,v);
}
static const MarvelRetainedAnimAsset*data(MarvelRetainedAnimOwner*o,MarvelStage01BodyNativeRegistry*r,const MarvelStage01BodyInput*d,
 MarvelStage01BodyResourceRole role,MarvelCookedBytes key){
 const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(o,key);
 if(!a&&r->allow_paged_metadata)a=marvel_retained_anim_read_paged(o,key);
 if(!a)return NULL;
 MarvelStage01BodyNativeResourceView v=common(d,a,role,key);
 return publish(r,&v)?a:NULL;
}
static bool clip(MarvelStage01BodyNativeRegistry*r,const MarvelStage01BodyInput*d,const MarvelRetainedAnimAsset*a,
 MarvelStage01BodyResourceRole role,MarvelCookedBytes key){
 if(!key.size)return true;
 MarvelStage01BodyNativeResourceView v=common(d,a,role,key);v.dependency.parent_resource=a->resource;
 if(!marvel_retained_anim_clip(a,key,&v.native_clip_ordinal,&v.dependency.resource))return false;
 return publish(r,&v);
}
static bool palette(MarvelStage01BodyNativeRegistry*r,const MarvelStage01BodyInput*d,const MarvelRetainedAnimAsset*a){
 MarvelCookedBytes key=KEY("Silhouette");MarvelStage01BodyNativeResourceView v=common(d,a,MARVEL_BODY_RES_SILHOUETTE_PALETTE,key);
 v.dependency.parent_resource=a->resource;v.source_palette_row_count=(int32_t)a->source_palette_rows;
 if(!marvel_retained_anim_palette(a,key,&v.dependency.palette_index,&v.effective_source_palette_row,&v.dependency.resource))return false;
 v.native_palette_row=v.effective_source_palette_row;return publish(r,&v);
}
bool marvel_body_retained_anim_publish(MarvelRetainedAnimOwner*o,
 MarvelStage01BodyNativeRegistry*r,const MarvelStage01BodyInput*d,const MarvelStage01BodyGlobals*g){
 if(!o||!r||!d||r->input!=d||!g||!r->proof||!r->proof->owns_original_template(r->proof->ctx,d)||
    !d->decoded||!g->ordinary_non_editor)return false;
 const MarvelRetainedAnimAsset*a=data(o,r,d,MARVEL_BODY_RES_PRIMARY_DATA,d->animator_key);
 if(!a)return false;
 for(size_t i=0;i<MARVEL_STAGE01_CHARACTER_INIT_CLIPS;i++)
    if(!clip(r,d,a,MARVEL_BODY_RES_PRIMARY_CLIP,d->character_clips[i]))return false;
 if(!palette(r,d,a)||!data(o,r,d,MARVEL_BODY_RES_SPECIAL_HUD_DATA,g->special_hud_key)||
    !data(o,r,d,MARVEL_BODY_RES_PLAYERS_HUD_DATA,KEY("Animations\\HUD\\Players\\Players")))return false;
 a=data(o,r,d,MARVEL_BODY_RES_SWAP_DATA,KEY("Animations\\FX\\Swap\\Swap"));
 if(!a||!clip(r,d,a,MARVEL_BODY_RES_SWAP_CLIP,KEY("SparkSwap"))||
    !clip(r,d,a,MARVEL_BODY_RES_SWAP_CLIP,KEY("SparkAssist")))return false;
 if(g->effective_shadow_type==2){
   a=data(o,r,d,MARVEL_BODY_RES_SHADOW_DATA,KEY("Animations\\Shadow\\Shadow"));
   if(!a||!clip(r,d,a,MARVEL_BODY_RES_SHADOW_CLIP,d->blob_clip))return false;
 }
 if(d->has_web_rope){
   a=data(o,r,d,MARVEL_BODY_RES_WEB_ROPE_DATA,d->web_rope_key);
   if(!a||(d->web_pull_can_activate&&(!clip(r,d,a,MARVEL_BODY_RES_WEB_ROPE_CLIP,d->web_grazed_clip)||
     !clip(r,d,a,MARVEL_BODY_RES_WEB_ROPE_CLIP,d->web_idle_clip))))return false;
 }
 return true;
}
bool marvel_body_retained_anim_selected(MarvelRetainedAnimOwner*o,
 const MarvelStage01BodySelectedRequest*q,const MarvelStage01BodyNativeResourceView*primary,
 int32_t variant,MarvelRetainedAnimView*storage,MarvelStage01BodySelectedView*out){
 if(!q||!primary||!storage||!out||primary->dependency.role!=MARVEL_BODY_RES_PRIMARY_DATA||
    !primary->typed_input||primary->template_id!=q->template_id||primary->typed_input->source.character_info!=q->character_info||
    !marvel_body_retained_anim_owns(o,primary))return false;
 const MarvelRetainedAnimAsset*a=find_asset(o,primary);
 if(!a||!(a->paged?marvel_retained_anim_create_paged_view(o,a,q->original_palette_index,variant,storage):marvel_retained_anim_create_view(o,a,q->original_palette_index,variant,storage)))return false;
 *out=(MarvelStage01BodySelectedView){.selected=*q,.native_view=&storage->native_view,.resource=a->resource,.resource_lease=a->lease,
   .native_artifact=a->native_artifact,.parse_generation=a->parse_generation,
   .expected_native_variant=variant,.expected_native_palette_row=storage->effective_source_palette,.paged_metadata=a->paged};
 return true;
}
