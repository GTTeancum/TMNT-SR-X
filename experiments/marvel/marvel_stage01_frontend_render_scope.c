#include "marvel_stage01_frontend_render_scope.h"
#include "marvel_stage01_mission_map_view.h"
#include <math.h>
#include <float.h>
#include <stdio.h>
#include <string.h>
static bool fail(MarvelFrontendRenderScope*s){if(s)s->failed=true;return false;}
static MarvelCookedBytes k(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static size_t child(MarvelFrontendRenderScope*s,size_t p,const char*n)
{return marvel_cooked_frontend_named_child(s->tree.typed,p,n);}
static bool valid(MarvelFrontendRenderScope*s,size_t i){return i<s->tree.count;}
static bool show(MarvelFrontendRenderScope*s,size_t i,bool b){if(!valid(s,i))return false;s->tree.node[i].visible=b;return true;}
static bool clip(MarvelFrontendRenderScope*s,size_t i,const char*c){
 if(!valid(s,i)||!marvel_cooked_string_equals(s->tree.node[i].source->base.reader_name,"ParisSerializer.AnimatedObjectControlReadWriter"))return false;
 s->clip[i]=k(c);return true;}
static bool loc(MarvelFrontendRenderScope*s,size_t i,MarvelCookedBytes l){
 if(!valid(s,i)||!l.size)return false;
 s->overrides[i]=(MarvelSourceFrontendVisualOverride){.control=s->tree.node[i].id,.loc_id=l,.has_loc=true};return true;}
static void shift(MarvelFrontendRenderScope*s,size_t i,float dx,float dy){
 MarvelNativeMenuControl*n=s->tree.node+i;n->x+=dx;n->y+=dy;
 for(size_t j=i+1;j<s->tree.count;++j)if(s->tree.node[j].parent==n->id)shift(s,j,dx,dy);
}
static bool pos(MarvelFrontendRenderScope*s,size_t i,float x,float y){
 if(!valid(s,i)||!isfinite(x)||!isfinite(y))return false;
 shift(s,i,x-s->tree.node[i].x,y-s->tree.node[i].y);return true;
}
bool marvel_frontend_render_scope_project(MarvelFrontendRenderScope*s,const MarvelFrontendMenu*m,uint64_t content,uint64_t*serial,const MarvelFrontendScopeOps*o)
{
 if(!s||s->tree.id||s->failed||!m||!m->source.data||!m->count||m->count>MARVEL_NATIVE_MENU_NODES||!content||!serial||
   *serial>UINT64_MAX-m->count-1||!o||!o->owns_source_menu||!o->owns_source_menu(o->ctx,m,content))return fail(s);
 *s=(MarvelFrontendRenderScope){.ops=o};
 s->tree=(MarvelNativeMenuTree){.id=++*serial,.content_owner=content,.typed=m,.count=m->count,.live=true};
 for(size_t i=0;i<m->count;++i){const MarvelFrontendNode*n=m->nodes+i;
  if(n->parent!=SIZE_MAX&&n->parent>=i)return fail(s);
  s->tree.node[i]=(MarvelNativeMenuControl){.id=++*serial,.menu=s->tree.id,.parent=n->parent==SIZE_MAX?0:s->tree.node[n->parent].id,
   .source=n,.typed=m,.ordinal=i,.x=n->base.x,.y=n->base.y,.z=n->base.z,.live=true,.visible=n->base.starts_active};
 }
 return true;
}
static bool owned_catalog(MarvelFrontendRenderScope*s,const MarvelStageDataCatalogOwner*c){
 return s&&s->tree.live&&!s->failed&&!s->ready&&c&&c->live&&c->count<=64&&s->ops->owns_source_catalog&&s->ops->owns_source_catalog(s->ops->ctx,c);}
static const MarvelStageDataObject *find_stage(const MarvelStageDataCatalogOwner*c,MarvelCookedBytes name){
 const MarvelStageDataObject*r=NULL;for(size_t i=0;i<c->count;++i){const MarvelStageDataObject*a=marvel_stage_data_catalog_at(c,i);
 if(!a)return NULL;
 if(eq(a->occurrence.row.name,name)){if(r)return NULL;r=a;}}return r;
}
static bool named_key(MarvelCookedBytes b,char*out,size_t n){if(!b.data||!b.size||b.size>=n||memchr(b.data,0,b.size))return false;memcpy(out,b.data,b.size);out[b.size]=0;return true;}
static bool format_stage_name(MarvelFrontendRenderScope*s,const MarvelStageDataObject*a){
 char name[100];if(!named_key(a->occurrence.row.name,name,sizeof name))return false;
 int z=snprintf(s->stage_title,sizeof s->stage_title,"lvl%s",name);return z>0&&(size_t)z<sizeof s->stage_title;
}
static bool format_bg(MarvelFrontendRenderScope*s,const MarvelStageDataObject*a){
 int i=a?a->occurrence.row.index:0;if(i<0)return false;
 int n=i?snprintf(s->bg,sizeof s->bg,"BGLevel%02d",i):snprintf(s->bg,sizeof s->bg,"BGLevelPrologue");return n>0&&(size_t)n<sizeof s->bg;
}
bool marvel_frontend_render_scope_mission(MarvelFrontendRenderScope*s,const MarvelStageDataCatalogOwner*c,MarvelSourceSaveOwner*save,MarvelCookedBytes first,float res)
{
 if(!owned_catalog(s,c)||!marvel_cooked_string_equals(s->tree.typed->key,"Menu\\Project\\MissionSelect")||
   !s->ops->frame_rect||!isfinite(res)||res<=0)return fail(s);
 /* No synthetic actual host. Optional visual projection only consumes a
  * genuine read-only fresh Save source object. No MarkUsed or request save. */
 if(save&&(!s->ops->owns_source_save||!s->ops->owns_source_save(s->ops->ctx,save)||!save->live||save->failed||
   save->save.stages!=c||!save->save.loaded||save->save.accepted_eula||save->save.used||!save->save.save_disabled||
   save->save.request_save||save->save.last_story_stage.size))return fail(s);
 s->stages=c;s->source_save=save;
 if(save){s->visual_stage=find_stage(c,first);if(!s->visual_stage)return fail(s);}
 size_t bg=child(s,SIZE_MAX,"BG"),story=child(s,SIZE_MAX,"StoryGroup"),arcade=child(s,SIZE_MAX,"ArcadeGroup"),
  group=child(s,story,"Stages"),cursor=child(s,story,"Cursor"),panel=child(s,story,"StageInfoPanel"),
  challenge=child(s,story,"ChallengesPanel"),left=child(s,story,"ArrowLeft"),right=child(s,story,"ArrowRight"),
  pi=child(s,SIZE_MAX,"PlayerInfoPanel"),dock=child(s,pi,"DockedMulti"),active=child(s,pi,"ActiveMulti");
 if(!show(s,story,true)||!show(s,arcade,false)||!show(s,child(s,bg,"BGFadeIn"),false)||!show(s,challenge,false)||
   !show(s,child(s,SIZE_MAX,"Timer"),false)||!show(s,dock,true)||!show(s,active,false))return fail(s);
 for(unsigned i=1;i<=4;++i){char p[8];snprintf(p,sizeof p,"P%u",i);if(!show(s,child(s,dock,p),false)||!show(s,child(s,active,p),false))return fail(s);
  char n[32];snprintf(n,sizeof n,"OnlineName%u",i);if(!show(s,child(s,active,n),false))return fail(s);}
 /* UpdateStageSetup: exact authored order and original pre-Setup
  * GetSelectionZone cached from Nodelocked. */
 float first_edge=FLT_MAX,last_edge=0;size_t selected=SIZE_MAX;
 for(size_t i=0;i<c->count;++i){const MarvelStageDataObject*a=marvel_stage_data_catalog_at(c,i);char name[100];
  if(!a||!named_key(a->occurrence.row.name,name,sizeof name))return fail(s);
  size_t j=child(s,group,name);if(j==SIZE_MAX)continue; /* exact Reset skip absent controls */
  MarvelFrontendScopeItem*r=s->items+s->item_count++;
  *r=(MarvelFrontendScopeItem){.stage=a,.control=s->tree.node[j].id,.initial_x=s->tree.node[j].x,.initial_y=s->tree.node[j].y,
   .completed=a->occurrence.row.index==0,.locked=a->occurrence.row.index!=0,.selected=s->visual_stage==a};
  if(!s->ops->frame_rect(s->ops->ctx,s->tree.node+j,"Nodelocked",r->rect)||r->rect[2]<=0||r->rect[3]<=0)return fail(s);
  if(save&&a->occurrence.row.index!=0){if(!marvel_source_save_stage_locked(save,save->save.id,a,&r->locked))return fail(s);
   if(i>=save->save.stage_count||save->save.stage[i].stage!=a||save->save.stage[i].completed)return fail(s);}
  if(r->selected){if(r->locked)return fail(s);selected=s->item_count-1;}
  if(!clip(s,j,r->selected?"Nodeactive":r->locked?"Nodelocked":"Nodeunlocked"))return fail(s);
  float f=r->initial_x+(float)(r->rect[0]+r->rect[2]),l=r->initial_x-(float)r->rect[0];
  if(f<first_edge)first_edge=f;
  if(l>last_edge)last_edge=l;
 }
 if(!s->item_count||!format_bg(s,s->visual_stage)||!clip(s,bg,s->bg)||!show(s,cursor,save!=NULL))return fail(s);
 if(save){
  if(selected==SIZE_MAX)return fail(s);
  MarvelFrontendScopeItem*r=s->items+selected;const MarvelCookedStageRow*a=&r->stage->occurrence.row;
  if(!loc(s,child(s,panel,"StageName"),a->location_name)||!format_stage_name(s,r->stage)||
    !loc(s,child(s,panel,"Location"),k(s->stage_title))||!clip(s,panel,a->challenge_count?"MissionPanel":"MissionPanelNoChallenges")||
    !show(s,child(s,panel,"CosmicCube"),false))return fail(s);
  int n=a->index?snprintf(s->icon,sizeof s->icon,"Level%02d",a->index):snprintf(s->icon,sizeof s->icon,"LevelPrologue");
  if(n<=0||(size_t)n>=sizeof s->icon||!clip(s,child(s,panel,"LocationIcon"),s->icon))return fail(s);
  for(unsigned i=0;i<3;++i){char ckey[24],dkey[32];snprintf(ckey,sizeof ckey,"Challenge%u",i);snprintf(dkey,sizeof dkey,"ChallengeDesc%u",i);
   if(!show(s,child(s,panel,ckey),false)||!show(s,child(s,challenge,ckey),false)||!show(s,child(s,challenge,dkey),i<a->challenge_count))return fail(s);}
  int32_t rect[4];if(!s->ops->frame_rect(s->ops->ctx,s->tree.node+bg,s->bg,rect)||rect[2]<=0)return fail(s);
  float x=(float)((int32_t)r->initial_x+r->rect[0]+r->rect[2]/2);
  if(!marvel_source_mission_map_offset(0.f,x,0.f,res,rect[2],&s->group_x)||
    !pos(s,group,s->group_x,0)||!pos(s,cursor,r->initial_x+s->group_x,r->initial_y))return fail(s);
 }
 if(!show(s,left,-s->group_x>first_edge)||!show(s,right,-s->group_x+res<last_edge))return fail(s);
 s->ready=true;return true;
}
bool marvel_frontend_render_scope_character(MarvelFrontendRenderScope*s,const MarvelStageDataCatalogOwner*c,MarvelCookedBytes first,unsigned max)
{
 if(!owned_catalog(s,c)||!marvel_cooked_string_equals(s->tree.typed->key,"Menu\\Project\\CharacterSelect")||max==0||max>4)return fail(s);
 s->stages=c;s->visual_stage=find_stage(c,first);if(!s->visual_stage||!format_bg(s,s->visual_stage))return fail(s);
 s->source_max_players=s->visual_stage->occurrence.row.index==0?1:max;
 size_t root=child(s,SIZE_MAX,"ColoredBoxControl"),bg=child(s,root,"MainBG"),opts=child(s,SIZE_MAX,"CustomArcadeSettings");
 if(!clip(s,bg,s->bg)||!show(s,child(s,SIZE_MAX,"EveryoneReady"),false)||!show(s,child(s,SIZE_MAX,"UnlockPopup"),false)||
    !show(s,child(s,SIZE_MAX,"PaletteButtonControl"),false)||!show(s,opts,false))return fail(s);
 /* No source PlayerInfo in this independent visual scope; all source
  * panel selection controls not reached until actual join/state1. */
 for(unsigned i=0;i<4;++i){char name[16];snprintf(name,sizeof name,"Panel%u",i);size_t p=child(s,SIZE_MAX,name);
   if(!valid(s,p)||!show(s,child(s,p,"Selection"),false))return fail(s);}
 s->ready=true;return true;
}
bool marvel_frontend_render_scope_panel(MarvelFrontendRenderScope*s,unsigned idx,unsigned max)
{
 if(!s||s->failed||s->ready||!s->tree.live||!marvel_cooked_string_equals(s->tree.typed->key,"Menu\\Project\\CharacterSelectPanel")||idx>=4||max==0||max>4)return fail(s);
 s->panel_index=idx;s->source_max_players=max;size_t p=child(s,SIZE_MAX,"PressToJoin");
 /* #1721/#1722 recursively append P2/P3/P4 to only exact source
  * PlayerCapsule path. #1752 keeps authored Frame when optional named
  * Panel background isn't present (the nested original has none). */
 if(idx>0){
  int n=snprintf(s->panel_path,sizeof s->panel_path,"Animations\\Menu\\CharacterSelect\\PlayerCapsule\\PlayerCapsuleP%u",idx+1);
  if(n<=0||(size_t)n>=sizeof s->panel_path)return fail(s);
 }
 if(!show(s,p,idx<max)||!show(s,child(s,SIZE_MAX,"CharacterSelectGroup"),false))return fail(s);
 s->ready=true;return true;
}
bool marvel_frontend_render_scope_apply(const MarvelFrontendRenderScope*s,MarvelFrontendPresenter*p)
{
 if(!s||!s->ready||s->failed||!p||!p->ready||p->failed||p->tree!=&s->tree)return false;
 for(size_t i=0;i<s->tree.count;++i){
  if(s->panel_path[0]){
   const MarvelFrontendField*a=marvel_cooked_frontend_field(s->tree.typed,i,"AnimationPath");
   if(a&&a->kind==MARVEL_FRONTEND_STRING&&marvel_cooked_string_equals(a->value.text,"Animations\\Menu\\CharacterSelect\\PlayerCapsule\\PlayerCapsule")){
    const MarvelFrontendField*t=marvel_cooked_frontend_field(s->tree.typed,i,"AnimationTexture"),
      *palette=marvel_cooked_frontend_field(s->tree.typed,i,"ShaderPaletteIndex"),
      *clip=marvel_cooked_frontend_field(s->tree.typed,i,"StartAnim");
    if(!t||t->kind!=MARVEL_FRONTEND_ANIMATION_TEXTURE||!palette||palette->kind!=MARVEL_FRONTEND_I32||
      !clip||clip->kind!=MARVEL_FRONTEND_ANIMATION||
      !marvel_frontend_presenter_change_animation(p,s->tree.node[i].id,k(s->panel_path),t->value.text,palette->value.i[0],clip->value.text))return false;
   }
  }
  if(s->clip[i].size&&!marvel_frontend_presenter_play(p,s->tree.node[i].id,s->clip[i]))return false;
 }
 return true;
}
const MarvelSourceFrontendVisualOverride*marvel_frontend_render_scope_override(const MarvelFrontendRenderScope*s,uint64_t control){
 if(!s||!s->ready||s->failed||!control)return NULL;
 for(size_t i=0;i<s->tree.count;++i)if(s->overrides[i].control==control)return s->overrides+i;
 return NULL;
}
bool marvel_frontend_render_scope_lines(const MarvelFrontendRenderScope*s,const MarvelNativeMenuControl*n,
 bool(*draw)(void*,float,float,float,float,unsigned,uint32_t,float),void*u)
{
 if(!s||!s->ready||s->failed||!n||n->typed!=s->tree.typed||n->ordinal>=s->tree.count||
  n!=s->tree.node+n->ordinal||!marvel_cooked_string_equals(n->source->base.name,"RenderLines")||!draw)return false;
 for(size_t i=0;i<s->item_count;++i){const MarvelFrontendScopeItem*a=s->items+i;MarvelCookedBytes names=a->stage->occurrence.row.next_stages;
  size_t start=0;for(size_t j=0;j<=names.size;++j)if(j==names.size||names.data[j]==','){
   MarvelCookedBytes key={names.data?names.data+start:NULL,j-start};start=j+1;if(!key.size)continue;
   for(size_t z=0;z<s->item_count;++z){const MarvelFrontendScopeItem*b=s->items+z;
    if(eq(b->stage->occurrence.row.name,key)){
     uint32_t rgba=a->completed?UINT32_C(0xffffb219):UINT32_C(0xff8c828c);
     if(!draw(u,a->initial_x+s->group_x,a->initial_y,b->initial_x+s->group_x,b->initial_y,2,rgba,0))return false;
     break;}
   }
  }
 }
 return true;
}
