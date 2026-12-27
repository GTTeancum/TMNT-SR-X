#include "marvel_product_mission_init_owner.h"
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool fail(MarvelProductMissionInitOwner*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductMissionInitOwner*r)
{
 return r&&r->prepared&&!r->failed&&r->frontend&&r->frontend->prepared&&!r->frontend->failed&&
    r->frontend->kind==MARVEL_NY_NATIVE_MISSION_SELECT&&r->frontend->binding&&r->frontend->binding->bound&&!r->frontend->binding->main_only&&
    r->ops&&r->ops->owns_actual_owner(r->ops->ctx,r);
}
static bool init_phase(const MarvelProductMissionInitOwner*r)
{
 if(!live(r)||!r->ctor_prefix)return false;
 const MarvelProductPostbootFrontend*f=r->frontend;
 return f->phase==5&&f->info&&f->info->base_init==1&&!f->info->base_reset&&f->menu.initialized&&
    marvel_product_postboot_registry_owns_entering(&f->binding->registry,f->info)&&
    marvel_product_postboot_frontend_owns_menu_context((void*)f,&f->menu);
}
bool marvel_product_mission_init_prepare(MarvelProductMissionInitOwner*r,MarvelProductPostbootFrontend*f,MarvelProductMenuControlRuntime*c,const MarvelProductMissionInitOps*h)
{
 if(!r||r->prepared||!f||!c||!h||!h->ctx||!h->owns_actual_owner||!h->construct_actual_empty_node_dictionary||!h->owns_actual_node_dictionary||!h->read_actual_position||!h->read_actual_selection_zone||
    !h->construct_actual_arcade_panel||!h->owns_actual_arcade_panel||!h->render_step||!h->render_step->owns_actual_install||
    !h->render_step->owns_actual_render||!h->render_step->render_actual_lines)return false;
 *r=(MarvelProductMissionInitOwner){.ops=h,.frontend=f,.controls=c,.prepared=true};
 return live(r)||fail(r);
}
bool marvel_product_mission_init_owns_dictionary_ctor(const MarvelProductMissionInitOwner*r)
{
 if(!live(r)||!r->constructing_dictionary||r->ctor_prefix||r->node_dictionary)return false;
 const MarvelProductPostbootFrontend*f=r->frontend;
 return f->phase==1&&f->info&&!f->constructed&&!f->info->object&&
    marvel_product_postboot_registry_owns_info(&f->binding->registry,f->info,2);
}
bool marvel_product_mission_init_ctor_prefix(MarvelProductMissionInitOwner*r,MarvelProductPostbootFrontend*f)
{
 if(!live(r)||f!=r->frontend||r->ctor_prefix||f->phase!=1||!f->info||f->constructed||f->info->object||
    !marvel_product_postboot_registry_owns_info(&f->binding->registry,f->info,2))return fail(r);
 /* #1879 actual Color constructors, empty dictionary and arrays,
    transition start zero, leftMostNode MaxValue, before base ctor35. */
 r->path_complete=0xffffb219u;r->path_incomplete=0xff8c828cu;
 r->constructing_dictionary=true;
 const void*dict=NULL;
 bool ok=r->ops->construct_actual_empty_node_dictionary(r->ops->ctx,r,&dict);
 r->constructing_dictionary=false;
 if(!ok||!dict||!r->ops->owns_actual_node_dictionary(r->ops->ctx,r,dict,true))return fail(r);
 r->node_dictionary=dict;r->left_most_node=FLT_MAX;
 r->ctor_prefix=true;return true;
}
static bool tree(const MarvelProductMissionInitOwner*r)
{
 const MarvelProductPostbootFrontend*f=r->frontend;
 const MarvelNativeMenuTree*t=&f->tree;
 if(!t->live||t->failed||!t->source_initialized||t->typed!=&f->typed||t->count!=92||f->typed.field_count!=920||
    f->typed.roots!=5||!marvel_cooked_string_equals(f->typed.key,"Menu\\Project\\MissionSelect")||
    !f->menu.art||!f->menu.art->owns_control||!r->controls||!r->controls->prepared||r->controls->failed||
    r->controls->tree!=t||r->controls->capacity!=t->count)return false;
 for(size_t i=0;i<t->count;i++){
    const MarvelNativeMenuControl*n=t->node+i;
    const MarvelFrontendNode*s=f->typed.nodes+i;
    if(n->source!=s||n->typed!=t->typed||n->ordinal!=i||!n->id||!n->live||n->menu!=t->id||
       (s->parent!=SIZE_MAX&&s->parent>=i)||n->parent!=(s->parent==SIZE_MAX?0:t->node[s->parent].id)||
       marvel_cooked_string_equals(s->base.reader_name,T(SubMenuControl))||
       !f->menu.art->owns_control(f->menu.art->ctx,n))return false;
 }
 return true;
}
static MarvelNativeMenuControl*first(MarvelNativeMenuTree*t,uint64_t parent,const char*name)
{
 /* #14029 root ObjectList and #9560 GetChildObject: each real
    child self-name first, then descendants, before next sibling.
    Verified original Mission tree has no SubMenu override. */
 for(size_t i=0;i<t->count;i++){
    MarvelNativeMenuControl*n=t->node+i;
    if(n->parent!=parent)continue;
    if(marvel_cooked_string_equals(n->source->base.name,name))return n;
    MarvelNativeMenuControl*q=first(t,n->id,name);if(q)return q;
 }
 return NULL;
}
static MarvelNativeMenuControl*find(MarvelProductMissionInitOwner*r,const MarvelNativeMenuControl*parent,const char*name,const char*type,size_t expected)
{
 MarvelNativeMenuControl*n=first(&r->frontend->tree,parent?parent->id:0,name);
 /* Exact first original name match, then original class cast;
    expected ordinal independently confirms original typed census. */
 return n&&n->ordinal==expected&&marvel_cooked_string_equals(n->source->base.reader_name,type)?n:NULL;
}
static bool max_players(const MarvelProductMissionInitOwner*r,unsigned*out)
{
 if(!init_phase(r)||!out)return false;
 const MarvelStage01ProductGlobalData*g=r->frontend->menu.globals->data;
 if(!g||!g->settings_ready||g->engine.max_players!=4)return false;
 *out=(unsigned)g->engine.max_players;return true;
}
bool marvel_product_mission_init_owns_render_step_install(const MarvelProductMissionInitOwner*r,const MarvelNativeMenuControl*n)
{return init_phase(r)&&r->installing&&!r->init_tail_completed&&n&&n==r->render_lines&&n==r->frontend->tree.node+3;}
bool marvel_product_mission_init_tail(MarvelProductMissionInitOwner*r,MarvelProductPostbootFrontend*f)
{
 if(!init_phase(r)||f!=r->frontend||r->init_tail_completed||r->installing||!r->node_dictionary||!r->ops->owns_actual_node_dictionary(r->ops->ctx,r,r->node_dictionary,true)||!tree(r))return fail(r);
 MarvelProductMenuContext*m=&f->menu;
 /* #14625 SetLocID(2, new LocID("mnuChallenges")) uses bit1 and
    actual layoutDirty=true. This is a label binding, not earning. */
 m->button.loc[1]="mnuChallenges";m->button.layout_dirty=true;
#define GET(dst,parent,name,cls,ordinal) do{r->dst=find(r,parent,name,T(cls),ordinal);if(!r->dst)return fail(r);}while(0)
#define HIDE(dst) do{if(!marvel_product_menu_context_set_visible(m,r->dst,false))return fail(r);}while(0)
 GET(story,NULL,"StoryGroup",GroupControl,2);GET(arcade,NULL,"ArcadeGroup",GroupControl,42);
 GET(stages,NULL,"Stages",GroupControl,4);GET(cursor,NULL,"Cursor",GroupControl,23);HIDE(cursor);
 GET(bg,NULL,"BG",AnimatedObjectControl,0);GET(bg_fade,NULL,"BGFadeIn",AnimatedObjectControl,1);
 GET(stage_name,r->story,"StageName",MenuTextControl,26);GET(stage_info,r->story,"StageInfoPanel",AnimatedObjectControl,25);
 GET(location,r->story,"Location",DialogControl,27);GET(location_icon,r->story,"LocationIcon",AnimatedObjectControl,28);
 GET(arrow_left,NULL,"ArrowLeft",AnimatedObjectControl,21);GET(arrow_right,NULL,"ArrowRight",AnimatedObjectControl,22);
 GET(docked,NULL,"DockedMulti",AnimatedObjectControl,74);GET(active,NULL,"ActiveMulti",AnimatedObjectControl,79);
 if(!max_players(r,&r->player_ids_count)||!max_players(r,&r->player_details_count)||!max_players(r,&r->player_names_count))return fail(r);
 char key[24];
 for(unsigned i=0;i<r->player_ids_count;i++){
    snprintf(key,sizeof key,"P%u",i+1);
    GET(player_ids[i],r->docked,key,AnimatedObjectControl,75+i);
    GET(player_details[i],r->active,key,AnimatedObjectControl,81+2*i);
    snprintf(key,sizeof key,"OnlineName%u",i+1);GET(player_names[i],r->active,key,MenuTextControl,80+2*i);
 }
 GET(timer_shadow,NULL,"Timer",ColoredBoxControl,88);GET(timer_box,NULL,"TimerBox",ColoredBoxControl,89);
 GET(time_left,NULL,"TimeLeft",FloatTextControl,91);GET(time_left_text,NULL,"TimeLeftText",MenuTextControl,90);
 GET(challenges,NULL,"ChallengesPanel",AnimatedObjectControl,33);HIDE(challenges);
 for(unsigned i=0;i<3;i++){
    snprintf(key,sizeof key,"Challenge%u",i);
    GET(challenge_icons[i],NULL,key,AnimatedObjectControl,30+i);HIDE(challenge_icons[i]);
    GET(panel_icons[i],r->challenges,key,AnimatedObjectControl,34+2*i);HIDE(panel_icons[i]);
    snprintf(key,sizeof key,"ChallengeDesc%u",i);GET(panel_desc[i],r->challenges,key,DialogControl,35+2*i);HIDE(panel_desc[i]);
 }
 GET(cube,NULL,"CosmicCube",AnimatedObjectControl,29);HIDE(cube);
 float pos[3];int32_t zone[4];
 if(!r->ops->read_actual_position(r->ops->ctx,r->player_details[0],pos)||
    !isfinite(pos[0])||!r->ops->read_actual_selection_zone(r->ops->ctx,r->player_names[0],zone))return fail(r);
 r->name_to_id_offset_x=pos[0]-(float)zone[0];
 if(!isfinite(r->name_to_id_offset_x)||!max_players(r,&r->player_selection_count))return fail(r);
 for(unsigned i=0;i<2;i++){
    snprintf(key,sizeof key,"ArcadePanel%u",i);GET(arcade_base[i],r->arcade,key,AnimatedObjectControl,45+14*i);
    if(!r->ops->construct_actual_arcade_panel(r->ops->ctx,r,i,r->arcade_base[i],&r->arcade_panel[i])||
       !r->arcade_panel[i]||(i&&r->arcade_panel[i]==r->arcade_panel[0])||
       !r->ops->owns_actual_arcade_panel(r->ops->ctx,r,i,r->arcade_base[i],r->arcade_panel[i]))return fail(r);
 }
 GET(render_lines,NULL,"RenderLines",RenderStepControl,3);
 r->installing=true;
 bool ok=marvel_product_menu_controls_bind_mission_render_step(r->controls,r->render_lines,r->ops->render_step);
 r->installing=false;
#undef HIDE
#undef GET
 if(!ok)return fail(r);
 r->init_tail_completed=true;return true;
}
bool marvel_product_mission_init_owns_completed(const MarvelProductMissionInitOwner*r)
{
 if(!live(r)||!r->init_tail_completed||r->installing||!r->node_dictionary||
    !r->ops->owns_actual_node_dictionary(r->ops->ctx,r,r->node_dictionary,false)||!tree(r)||
    !marvel_product_postboot_frontend_owns_menu_context(r->frontend,&r->frontend->menu)||
    !r->render_lines||r->render_lines!=r->frontend->tree.node+3||
    r->controls->row[3].mission_render_step!=r->ops->render_step)return false;
 for(unsigned i=0;i<2;i++)if(!r->arcade_panel[i]||!r->ops->owns_actual_arcade_panel(r->ops->ctx,r,i,r->arcade_base[i],r->arcade_panel[i]))return false;
 return true;
}
