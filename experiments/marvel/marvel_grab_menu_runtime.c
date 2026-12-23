#include "marvel_grab_menu_runtime.h"
#include <string.h>
#include <limits.h>

#define KEY(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static void control_shell(MarvelGrabRuntimeControl*c,const MarvelCookedObjectPrefix*s,const MenuControlData*record,const MenuControlExt*ext){
 memset(c,0,sizeof *c);c->source=s;c->authored_id=s->id;c->native_record=record;c->native_ext=ext;
 c->object.kind=OBJ_OTHER;c->object.index=-1;c->object.name=record->name;c->object.startActive=c->object.active=s->starts_active;
 c->object.initialPos=c->object.pos=(Vec3){s->x,s->y,s->z};c->max_lines=INT_MAX;
}
bool marvel_grab_menu_runtime_live(const MarvelGrabMenuRuntime*o,bool initialized){
 if(!o||!o->loaded||!o->content_owner||!o->source_artifact||!o->native_artifact||!o->generation||
    !o->menu_resource||!o->menu_lease||!o->control_resource||!o->control_lease||
    !o->menu.blob||o->menu.count!=2||!o->menu.ext||!o->menu.controls||
    &o->menu.controls[0]!=o->group.native_record||&o->menu.controls[1]!=o->button.native_record||
    o->group.source!=&o->source.group||o->button.source!=&o->source.button||
    memcmp(&o->button.authored_id,&o->source.button.id,sizeof o->button.authored_id)||
    menuFind(&o->menu,"ButtonToPress",-1)!=1||o->menu.controls[1].parent!=0||
    strcmp(o->menu.controls[1].type,"MenuTextControl"))return false;
 return !initialized||(o->init_visits&&o->reset_visits&&o->group.object.initialized&&o->button.object.initialized&&o->button.parent==&o->group);
}
static bool owns_source(void*u,const MarvelStage01GrabReactionMenu*s){
 MarvelGrabMenuRuntime*o=u;return s==&o->source&&marvel_grab_menu_runtime_live(o,false);
}
static bool loaded(void*u,const MarvelStage01GrabReactionMenu*s,MarvelStage01GrabMenuLoaded*out){
 MarvelGrabMenuRuntime*o=u;if(!out||!owns_source(o,s))return false;
 *out=(MarvelStage01GrabMenuLoaded){.content_owner=o->content_owner,.menu_resource=o->menu_resource,.menu_lease=o->menu_lease,
  .source_artifact=o->source_artifact,.native_artifact=o->native_artifact,.generation=o->generation,
  .typed_source=&o->source,.actual_game_menu=&o->menu};return true;
}
static bool control(void*u,const MarvelStage01GrabMenuLoaded*m,MarvelCookedBytes name,MarvelStage01GrabMenuControl*out){
 MarvelGrabMenuRuntime*o=u;
 if(!out||!m||m->actual_game_menu!=&o->menu||m->menu_resource!=o->menu_resource||
    !marvel_grab_menu_runtime_live(o,false)||!eq(name,KEY("ButtonToPress")))return false;
 if(menuFind(&o->menu,"ButtonToPress",-1)!=1)return false;
 *out=(MarvelStage01GrabMenuControl){.parent_menu_resource=o->menu_resource,.control_resource=o->control_resource,
   .control_lease=o->control_lease,.generation=o->generation,.actual_game_menu=&o->menu,.actual_menu_text_control=&o->button,
   .authored_control_id=o->button.authored_id,.name=o->source.button.name,.menu_text_control=true};
 return true;
}
static bool owns_both(void*u,const MarvelStage01GrabReactionMenu*s,const MarvelStage01GrabMenuLoaded*m,const MarvelStage01GrabMenuControl*c){
 MarvelGrabMenuRuntime*o=u;
 return owns_source(o,s)&&m&&c&&m->actual_game_menu==&o->menu&&c->actual_game_menu==&o->menu&&
   c->actual_menu_text_control==&o->button&&m->content_owner==o->content_owner&&m->menu_resource==o->menu_resource&&
   m->menu_lease==o->menu_lease&&m->source_artifact==o->source_artifact&&m->native_artifact==o->native_artifact&&m->generation==o->generation&&
   c->parent_menu_resource==o->menu_resource&&c->control_resource==o->control_resource&&c->control_lease==o->control_lease&&
   c->generation==o->generation&&c->menu_text_control&&eq(c->name,o->source.button.name)&&
   !memcmp(&c->authored_control_id,&o->button.authored_id,sizeof c->authored_control_id);
}
bool marvel_grab_menu_runtime_load(MarvelGrabMenuRuntime*o,MarvelCookedBytes key,MarvelCookedBytes bytes,uint64_t owner){
 if(!o||!owner)return false;
 if(o->loaded)return o->content_owner==owner&&eq(key,o->source.exact_key)&&eq(bytes,o->source.exact_payload)&&marvel_grab_menu_runtime_live(o,false);
 if(!marvel_stage01_grab_menu_read(key,bytes,&o->source))return false;
 uint8_t native[MARVEL_GRAB_MENU_NATIVE_SIZE];size_t written=0;
 if(!marvel_stage01_grab_menu_native_candidate(&o->source,native,sizeof native,&written)||written!=sizeof native||
    !menuLoadCopy(&o->menu,native,written))return false;
 if(o->menu.count!=2||!o->menu.ext||memcmp(o->menu.blob,native,written)||
    menuFind(&o->menu,"ButtonToPress",-1)!=1){menuFree(&o->menu);return false;}
 control_shell(&o->group,&o->source.group,o->menu.controls,o->menu.ext);
 control_shell(&o->button,&o->source.button,o->menu.controls+1,o->menu.ext+1);
 o->button.override_text=o->source.override_string;
 /* Stable real original global content owner and native occurrence
  * identities, namespaced by this unique global menu owner generation. */
 o->content_owner=owner;o->source_artifact=1;o->native_artifact=2;o->generation=owner;
 o->menu_resource=3;o->menu_lease=4;o->control_resource=5;o->control_lease=6;
 o->proof=(MarvelStage01GrabMenuOwnerOps){o,owns_source,loaded,control,owns_both};
 o->loaded=true;return marvel_grab_menu_runtime_live(o,false);
}
const MarvelGrabMenuRuntime*marvel_grab_menu_runtime_get(MarvelGrabMenuRuntime*o,MarvelCookedBytes key,uint64_t owner){
 return marvel_grab_menu_runtime_live(o,false)&&owner==o->content_owner&&eq(key,o->source.exact_key)?o:NULL;
}
bool marvel_grab_menu_runtime_bind(MarvelGrabMenuRuntime*o,MarvelStage01GrabMenuLease*out){
 return marvel_grab_menu_runtime_live(o,false)&&marvel_stage01_grab_menu_bind(&o->source,&o->proof,out);
}
static bool queue(Scene*s,SceneObject*o){
 if(!s)return true;
 sceneInvalidate(s,o);
 for(int i=0;i<s->invalidatedCount;i++)if(s->invalidated[i]==o)return true;
 return false;
}
static bool reset(MarvelGrabRuntimeControl*c,Scene*scene,const MarvelGrabMenuSceneOps*ops,bool group){
 bool visibility=false;
 if(scene&&(!ops||!ops->visibility_member||!ops->visibility_member(ops->ctx,scene,c->authored_id,&visibility)))return false;
 /* ParisObject.Reset has-focus true; actual nonpool AddMessageLinks
  * branch is not reached. GameObject2d.Reset original base fields. */
 c->has_focus=true;c->object.active=!visibility&&c->object.startActive;
 c->activate_by_visibility=visibility;c->object.flipped=false;c->force_network_sync=false;
 c->object.link=NULL;c->link_type=0;c->overridden_render_priority=false;
 Vec3 prev=c->object.pos;c->object.pos=c->object.initialPos;
 c->dirty=prev.x!=c->object.pos.x||prev.y!=c->object.pos.y||prev.z!=c->object.pos.z;
 if(!queue(scene,&c->object))return false;
 c->render_offset[0]=c->render_offset[1]=0;c->disable_button_flashing=false;c->has_forced_text_color=false;c->forced_text_color=0;
 if(!group)c->max_lines=INT_MAX; /* MenuTextControl.Reset #14858 */
 return true;
}
bool marvel_grab_menu_runtime_init_reset(MarvelGrabMenuRuntime*o,Scene*scene,const MarvelGrabMenuSceneOps*ops){
 if(!marvel_grab_menu_runtime_live(o,false)||o->init_visits==UINT64_MAX||o->reset_visits==UINT64_MAX||
    (scene&&(!ops||!ops->owns_active_scene||!ops->owns_active_scene(ops->ctx,scene))))return false;
 /* GameMenu.Init #14013 -> actual root GroupControl.Init then child.
  * ParisObject.Init nonpool AddMessageLinks inherited #9452→#9701
  * is actual no-op; GameObject2d.Init sets disposed false. */
 o->group.has_focus=true;o->group.object.initialized=true;o->group.object.disposed=false;
 /* MenuObject.SetParent(parent,-1) detects already-present typed child,
  * assigns real parent pointer without reordering. */
 o->button.parent=&o->group;o->button.has_focus=true;o->button.object.initialized=true;o->button.object.disposed=false;
 ++o->init_visits;
 Vec3 prior=o->group.object.pos;
 if(!reset(&o->group,scene,ops,true))return false;
 /* MenuObject.Position setter moves initialized children by the group's
  * delta before original recursive child Reset returns its own initial pose. */
 o->button.object.pos.x+=o->group.object.pos.x-prior.x;
 o->button.object.pos.y+=o->group.object.pos.y-prior.y;
 o->button.object.pos.z+=o->group.object.pos.z-prior.z;
 if(!reset(&o->button,scene,ops,false))return false;
 ++o->reset_visits;return true;
}
bool marvel_grab_menu_runtime_owns_body_view(const MarvelGrabMenuRuntime*o,const MarvelStage01BodyNativeResourceView*v){
 if(!marvel_grab_menu_runtime_live(o,false)||!v||v->source_artifact!=o->source_artifact||
    v->native_artifact!=o->native_artifact||v->parse_generation!=o->generation||v->native_anim||
    !v->typed_input||v->template_id!=v->typed_input->source.template_id)return false;
 const MarvelStage01BodyDependency*d=&v->dependency;
 if(d->role==MARVEL_BODY_RES_GRAB_MENU)return !d->parent_resource&&d->resource==o->menu_resource&&d->retained_lease==o->menu_lease&&
    eq(d->requested_key,o->source.exact_key)&&v->native_object==&o->menu;
 if(d->role==MARVEL_BODY_RES_GRAB_CONTROL)return d->parent_resource==o->menu_resource&&d->resource==o->control_resource&&
    d->retained_lease==o->control_lease&&eq(d->requested_key,o->source.button.name)&&v->native_object==&o->button;
 return false;
}
bool marvel_grab_menu_runtime_body_publish(MarvelGrabMenuRuntime*o,MarvelStage01BodyNativeRegistry*r){
 if(!r||!r->input||!marvel_grab_menu_runtime_live(o,false))return false;
 MarvelStage01BodyNativeResourceView m={.typed_input=r->input,.template_id=r->input->source.template_id,
  .source_artifact=o->source_artifact,.native_artifact=o->native_artifact,.parse_generation=o->generation,
  .dependency={.role=MARVEL_BODY_RES_GRAB_MENU,.requested_key=o->source.exact_key,.resource=o->menu_resource,.retained_lease=o->menu_lease},
  .native_object=&o->menu};
 if(!marvel_stage01_body_native_resource_publish(r,&m))return false;
 MarvelStage01BodyNativeResourceView c=m;c.dependency.role=MARVEL_BODY_RES_GRAB_CONTROL;
 c.dependency.requested_key=o->source.button.name;c.dependency.parent_resource=o->menu_resource;
 c.dependency.resource=o->control_resource;c.dependency.retained_lease=o->control_lease;c.native_object=&o->button;
 return marvel_stage01_body_native_resource_publish(r,&c);
}
void marvel_grab_menu_runtime_release(MarvelGrabMenuRuntime*o){
 if(!o)return; /* actual Scene invalidation and BodyLease references must be retired first */
 if(o->menu.blob)menuFree(&o->menu);
 memset(o,0,sizeof *o);
}
