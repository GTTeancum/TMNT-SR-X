#include "marvel_product_prologue_texture.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelProloguePhysicalTexture,native)==0&&offsetof(TextureObject,obj)==0,"native texture physical base");
static bool fail(MarvelProloguePhysicalTexture*t){if(t){t->failed=true;t->ops->fault(t->ops->ctx,t);}return false;}
static bool live(const MarvelProloguePhysicalTexture*t){
 return t&&t->constructed&&!t->failed&&t->layer&&!t->layer->failed&&t->data&&t->data->typed==t->typed&&t->data->member&&t->data->incarnation&&t->typed->is_texture&&t->lease.source_texture&&t->lease.native_texture&&t->lease.source_generation&&t->lease.lease&&t->lease.width&&t->lease.height&&t->ops->owns_texture(t->ops->ctx,t,&t->lease)&&
 (!t->appended||(t->native.obj.index>=0&&t->native.obj.index<t->layer->scene->objectCount&&t->layer->scene->objects[t->native.obj.index]==&t->native.obj));
}
bool marvel_product_prologue_texture_visit(MarvelProloguePhysicalTexture*t,MarvelPrologueTextureVisit v,float dt,SceneObject*s,int m,const void*p){
 if(!live(t)||t->layer->diagnostic||!t->appended||!t->ops->owns_source(t->ops->ctx,t,v))return fail(t);
 if(!t->ops->base_visit(t->ops->ctx,t,v,dt,s,m,p))return fail(t);
 if(v==MARVEL_PROLOGUE_TEXTURE_RESET){t->fade_duration=0;t->fade_state=0;memcpy(t->color,t->typed->texture.rgba,4);t->has_override=false;}
 if(v==MARVEL_PROLOGUE_TEXTURE_TICK&&t->fade_duration>0)return fail(t); /* no trigger fade reached by white equal source rows */
 if(v==MARVEL_PROLOGUE_TEXTURE_MESSAGE&&(m==21||m==22))return fail(t); /* not linked for equal source colors; explicit unexpected direct message */
 return true;
}
static void visit(SceneObject*o,Scene*s,MarvelPrologueTextureVisit v,float dt,SceneObject*x,int m,const void*p){MarvelProloguePhysicalTexture*t=(MarvelProloguePhysicalTexture*)o;if(!t||!t->layer||t->layer->scene!=s){fail(t);return;}(void)marvel_product_prologue_texture_visit(t,v,dt,x,m,p);}
#define V(fn,v) static void fn(SceneObject*o,Scene*s){visit(o,s,v,0,NULL,0,NULL);}
#define T(fn,v) static void fn(SceneObject*o,Scene*s,float dt){visit(o,s,v,dt,NULL,0,NULL);}
V(reset,MARVEL_PROLOGUE_TEXTURE_RESET) V(postreset,MARVEL_PROLOGUE_TEXTURE_POST_RESET) T(tick,MARVEL_PROLOGUE_TEXTURE_TICK) T(post,MARVEL_PROLOGUE_TEXTURE_POST_TICK) V(vis,MARVEL_PROLOGUE_TEXTURE_VISIBILITY) V(links,MARVEL_PROLOGUE_TEXTURE_LINKS) V(lose,MARVEL_PROLOGUE_TEXTURE_LOSE) V(regain,MARVEL_PROLOGUE_TEXTURE_REGAIN) V(postregain,MARVEL_PROLOGUE_TEXTURE_POST_REGAIN)
static void message(SceneObject*o,Scene*s,SceneObject*x,int m,const void*p){visit(o,s,MARVEL_PROLOGUE_TEXTURE_MESSAGE,0,x,m,p);}
static const ObjectVT vt={.reset=reset,.postReset=postreset,.tick=tick,.postTick=post,.updateVisibility=vis,.message=message,.addMessageLinks=links,.loseFocus=lose,.regainFocus=regain,.postRegainFocus=postregain};
bool marvel_product_prologue_texture_construct(MarvelProloguePhysicalTexture**out,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData*d,const MarvelPrologueTextureOps*o,MarvelPrologueLayerItem*i){
 if(!out||*out||!l||l->failed||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||!d||d->game_object||d->character||!d->saveable||!d->member||!d->incarnation||!o||!o->owns_source||!o->load_texture||!o->owns_texture||!o->fault||!i||
 (l->diagnostic?(!o->diagnostic_construct_base||!o->diagnostic_read_base):(!o->base_visit||!o->read_render_priority||!o->draw_texture)))return false;
 const MarvelStage01TypedActor*a=d->typed;
 if(!a||a!=l->constructing_row||!a->is_texture||!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.TextureGameObjectReadWriter")||!a->common.name.data||!a->common.name.size||memchr(a->common.name.data,0,a->common.name.size))return false;
 const MarvelCookedTextureActor*x=&a->texture;const uint8_t white[4]={255,255,255,255};
 /* Exact current two static source textures only, no generic fade/crop fallback. */
 if(x->crop_x||x->crop_y||x->crop_w||x->crop_h||x->origin_x||x->origin_y||x->parallax_x||x->parallax_y||x->rotation||x->hflip||x->vflip||x->translucent||memcmp(x->rgba,white,4)||memcmp(x->triggered_rgba,white,4)||!x->texture_asset_path.size)return false;
 MarvelProloguePhysicalTexture*t=sceneObjectsAlloc(1,sizeof *t);if(!t)return false;
 t->layer=l;t->data=d;t->typed=a;t->ops=o;*out=t;
 t->name=malloc(a->common.name.size+1);if(!t->name)return fail(t);
 memcpy(t->name,a->common.name.data,a->common.name.size);t->name[a->common.name.size]=0;
 memcpy(t->color,white,4);t->native.alpha=1.f;
 if(l->diagnostic){
  /* Actual #9330 constructor starts active/startActive true, Position
     zero, Name empty; original Disposed setter reached by root base. */
  t->native.obj=(SceneObject){.vt=&vt,.kind=OBJ_TEXTURE,.name="",.index=-1,.active=true,.startActive=true};
  if(!o->owns_source(o->ctx,t,MARVEL_PROLOGUE_TEXTURE_CTOR)||!o->diagnostic_construct_base(o->ctx,t)||
     !t->native.obj.disposed||!o->diagnostic_read_base(o->ctx,t)||t->native.obj.name!=t->name||t->native.obj.startActive!=a->common.starts_active||
     t->native.obj.pos.x!=a->common.x||t->native.obj.pos.y!=a->common.y||t->native.obj.pos.z!=a->common.z)return fail(t);
 }else t->native.obj=(SceneObject){.vt=&vt,.kind=OBJ_TEXTURE,.name=t->name,.index=-1,.active=a->common.starts_active,.startActive=a->common.starts_active,.pos={a->common.x,a->common.y,a->common.z},.initialPos={a->common.x,a->common.y,a->common.z}};
 if(!o->owns_source(o->ctx,t,MARVEL_PROLOGUE_TEXTURE_CTOR)||!o->load_texture(o->ctx,t,x->texture_asset_path,&t->lease))return fail(t);
 t->constructed=true;if(!live(t))return fail(t);
 *i=(MarvelPrologueLayerItem){.data=d,.body=&t->native.obj,.typed=a,.member=d->member,.incarnation=d->incarnation,.saveable=true};return true;
}
bool marvel_product_prologue_texture_owns(const MarvelProloguePhysicalTexture*t,const MarvelPrologueLayerItem*i){return live(t)&&i&&i->data==t->data&&i->body==&t->native.obj&&i->typed==t->typed&&i->member==t->data->member&&i->incarnation==t->data->incarnation&&i->saveable&&!i->pool_object&&i->body->vt==&vt;}
bool marvel_product_prologue_texture_set_game_object(MarvelProloguePhysicalTexture*t){
 if(!live(t)||t->appended||t->data->game_object||t->layer->constructing_row!=t->typed||t->layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT)return false;
 t->data->game_object=&t->native.obj;return true;
}
bool marvel_product_prologue_texture_set_empty_template(MarvelProloguePhysicalTexture*t){
 if(!live(t)||t->appended||t->data->game_object!=&t->native.obj||!t->data->game_object_template||t->data->game_object_template[0]||t->layer->constructing_row!=t->typed||t->layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT)return false;
 t->data->game_object_template="";return true;
}
bool marvel_product_prologue_texture_append(MarvelProloguePhysicalTexture*t){
 if(!live(t)||t->appended||t->layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT||t->layer->constructing_row!=t->typed||t->data->game_object!=&t->native.obj||!t->ops->owns_source(t->ops->ctx,t,MARVEL_PROLOGUE_TEXTURE_APPEND))return false;
 Scene*s=t->layer->scene;int n=s->objectCount,l=s->levelCount;if(s->started||n>=SCENE_MAX_OBJECTS||l>=SCENE_MAX_OBJECTS)return false;
 sceneAdd(s,&t->native.obj);t->appended=s->objectCount==n+1&&s->levelCount==l+1&&s->objects[n]==&t->native.obj&&s->level[l]==&t->native.obj;return t->appended||fail(t);
}
bool marvel_product_prologue_texture_visibility_zone(const MarvelProloguePhysicalTexture*t,Rect*r){
 if(!live(t)||!r||t->lease.width>INT32_MAX||t->lease.height>INT32_MAX)return false;
 const Vec3 p=t->native.obj.pos;
 if(!isfinite(p.x)||!isfinite(p.y)||p.x<=-2147483648.f||p.x>=2147483648.f||p.y<=-2147483648.f||p.y>=2147483648.f)return false;
 *r=(Rect){(int)p.x,(int)p.y,(int)t->lease.width,(int)t->lease.height};return true;
}
bool marvel_product_prologue_texture_render(MarvelProloguePhysicalTexture*t){
 if(!live(t)||t->layer->diagnostic||!t->appended||!t->ops->owns_source(t->ops->ctx,t,MARVEL_PROLOGUE_TEXTURE_RENDER))return fail(t);
 float priority;if(!t->ops->read_render_priority(t->ops->ctx,t,&priority))return fail(t);
 const Vec3 p=t->native.obj.pos;
 return (t->ops->draw_texture(t->ops->ctx,t,&t->lease,0,0,0,0,p.x,p.y,0,0,0,0,0,0,t->has_override?t->override:t->color,priority)&&t->ops->base_visit(t->ops->ctx,t,MARVEL_PROLOGUE_TEXTURE_RENDER,0,NULL,0,NULL))||fail(t);
}
#endif
