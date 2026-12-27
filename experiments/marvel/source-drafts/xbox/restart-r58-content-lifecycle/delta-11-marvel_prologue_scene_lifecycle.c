#include "marvel_prologue_scene_lifecycle.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
static bool fail(MarvelPrologueSceneLifecycle*l){if(l){l->failed=true;l->phase=0;}return false;}
static bool root(const MarvelPrologueSceneLifecycle*l){
 const MarvelProductPrologueStageSource*s=l?l->stage:NULL;
 return l&&l->prepared&&!l->failed&&l->ops&&s&&s->prepared&&s->constructed&&!s->failed&&!s->uninitialized&&s->info&&s->info->context&&s->info->ticket&&s->info->content_ready&&s->info->content_object&&
   s->registry&&s->registry->prepared&&s->request&&s->request->requested&&s->request->ticket==s->info->ticket&&s->info->kind==MARVEL_NY_NATIVE_PROLOGUE_STAGE&&
   (s->phase==MARVEL_PROLOGUE_STAGE_INIT||s->phase==MARVEL_PROLOGUE_STAGE_RESET)&&
   l->catalog&&l->source&&l->catalog->accepted_scene.data==l->decoded.data&&l->catalog->accepted_scene.size==l->decoded.size&&
   marvel_cooked_string_equals(l->key,"Level\\Scene2d\\LevelPrologue\\LevelPrologue");
}
static bool visit(const MarvelPrologueSceneLifecycle*l,MarvelPrologueSceneLifePhase p,unsigned round){return root(l)&&l->ops->owns_actual_visit(l->ops->ctx,l,p,round);}
static bool same_bytes(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool guid_equal(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool guid_empty(MarvelCookedGuid a){return guid_equal(a,(MarvelCookedGuid){0});}
static bool grow(MarvelPrologueSceneList*l,size_t n){
 if(!l||!l->element_size||n>SIZE_MAX/l->element_size)return false;
 if(n<=l->capacity)return true;size_t cap=l->capacity?l->capacity:4;
 while(cap<n){if(cap>SIZE_MAX/2)return false;cap*=2;}
 if(cap>SIZE_MAX/l->element_size)return false;void*p=realloc(l->rows,cap*l->element_size);if(!p)return false;l->rows=p;l->capacity=cap;return true;
}
static bool append(MarvelPrologueSceneList*l,const void*p){
 if(!p||l->count==SIZE_MAX||!grow(l,l->count+1))return false;
 memcpy((char*)l->rows+l->count*l->element_size,p,l->element_size);++l->count;return true;
}
static void remove_at(MarvelPrologueSceneList*l,size_t i){
 if(i<l->count){char*p=l->rows;memmove(p+i*l->element_size,p+(i+1)*l->element_size,(l->count-i-1)*l->element_size);--l->count;}
}
static MarvelPrologueSceneList*list(MarvelPrologueSceneLifecycle*l,MarvelPrologueSceneCollectionKind k){
 MarvelPrologueSceneOwner*o=l->scene;MarvelPrologueSceneList*a=o->collections+k;
 return root(l)&&o&&o->constructed&&!o->failed&&a->identity&&a->count<=a->capacity&&o->ops->owns_collection(o->ops->ctx,o,k,a,a->identity)?a:NULL;
}
static bool read_item_ref(MarvelPrologueSceneLifecycle*l,const MarvelPrologueLayerItem*i,MarvelPrologueSceneObjectRef*r){
 MarvelPrologueSceneOwner*o=l->scene;
 return i&&o->ops->read_item_source(o->ops->ctx,o,i,r)&&r->object&&r->incarnation==i->incarnation&&r->native==i->body&&o->ops->owns_source_object(o->ops->ctx,o,r);
}
static bool id_of(MarvelPrologueSceneLifecycle*l,const MarvelPrologueLayerItem*i,MarvelCookedGuid*out){
 MarvelPrologueSceneObjectRef r;return read_item_ref(l,i,&r)&&l->scene->ops->read_source_id(l->scene->ops->ctx,&r,out)&&!guid_empty(*out);
}
static bool group_live(const MarvelPrologueSceneLifecycle*l,const MarvelPrologueSourceGroup*g){
 return root(l)&&g&&g->typed&&g->identity&&g->members_identity&&g->count<=g->capacity&&l->ops->owns_group(l->ops->ctx,l,g);
}
static bool has_member(const MarvelPrologueSourceGroup*g,MarvelCookedGuid id){
 for(size_t i=0;i<g->count;i++)if(guid_equal(g->members[i]->guid,id))return true;return false;
}
bool marvel_prologue_scene_lifecycle_prepare(MarvelPrologueSceneLifecycle*l,const MarvelPrologueSceneLifecycleOps*o,MarvelProductPrologueStageSource*s,MarvelPrologueSceneOwner*scene,MarvelProductPrologueLayer*layer,const MarvelStage01TypedCatalog*c,const MarvelCookedSceneData*src,MarvelCookedBytes key,MarvelCookedBytes decoded,MarvelProloguePlayfieldRuntime*p,MarvelPrologueNativeMapOwner*m,MarvelCookedHeight*h,const MarvelPrologueCollisionManagerOps*co,const MarvelProloguePlayfieldRuntimeOps*po,const MarvelPrologueNativeMapOwnerOps*mo){
 if(!l||l->prepared||!o||!s||!scene||scene->prepared||!layer||layer->prepared||!c||!src||!p||p->prepared||!m||m->prepared||!h||!co||!po||!mo||
    !o->owns_actual_visit||!o->owns_reader_source||!o->read_base_begin||!o->read_raw_data_mode||!o->owns_loaded_scene||!o->retain_group||!o->retain_member||!o->owns_group||!o->retain_group_type_list||!o->owns_group_type_list||
    !o->load_playfield_source||!o->owns_playfield_source||!o->init_loaded_layers||!o->read_static_views||!o->read_max_players||!o->create_static_view_array||!o->read_view_target||!o->create_view_target||!o->owns_view_target||
    !o->base_init||!o->pool_manager_init||!o->read_hud_initialized||!o->clear_minimap_override||!o->add_graphics_reset||!o->owns_stage_room||!o->scene_info_visit||
    !o->player_reset_between_levels||!o->read_level_start_cutscene_disabled||!o->base_reset||!o->reset_source_pause_fields||!o->reset_source_alpha_fields||!o->set_animation_messages_disabled||!o->hud_reset||!o->read_should_reset||!o->actual_players_start_game||
    !o->damage_display_reset||!o->owns_damage_reset||!o->current_context_is_scene||!o->play_scene_music||!o->set_reset_tile_speed_modifiers||!o->main_shader_reset||!o->set_ambient_transparent||!o->set_music_dim||!o->gameinfo_scene_reset||!o->spawn_players||
    !o->read_difficulty||!o->read_game_mode_name||!o->remove_game_object||!o->owns_camera||!o->read_actual_camera_index||!o->read_screen_size||!o->camera_render_view||!o->camera_zoom||!o->camera_type||!o->camera_force_reset||!o->camera_update_position)return false;
 *l=(MarvelPrologueSceneLifecycle){.ops=o,.stage=s,.scene=scene,.layer=layer,.catalog=c,.source=src,.key=key,.decoded=decoded,.playfield=p,.native_map=m,.height_rows=h,.collision_ops=co,.playfield_ops=po,.map_ops=mo,.prepared=true,.retired_group_type_lists={.element_size=sizeof(MarvelPrologueSceneList*)}};
 return root(l)&&s->phase==MARVEL_PROLOGUE_STAGE_INIT&&src->row_count==c->object_count&&src->group_count==c->group_count&&c->object_count==67&&c->group_count==66&&c->member_count==58||fail(l);
}
bool marvel_prologue_scene_lifecycle_read(MarvelPrologueSceneLifecycle*l,const MarvelPrologueSceneOwnerOps*so,const MarvelProductPrologueLayerOps*lo,uint64_t sid,uint64_t gen,MarvelProductSceneOpenOwner*open,const MarvelSourceCollisionCacheOps*cache,size_t cap){
 if(!root(l)||l->phase||l->read_complete||l->stage->phase!=MARVEL_PROLOGUE_STAGE_INIT||!lo||!lo->begin_actual_registry_list||!lo->end_actual_registry_list)return false;
 l->phase=MPSL_READ;bool incoming=false,raw=true;
 if(!visit(l,MPSL_READ,0)||!l->ops->owns_reader_source(l->ops->ctx,l,l->key,l->decoded,&incoming)||!incoming||
    !marvel_prologue_scene_construct(l->scene,so,l->stage,l->stage->info->context,l->stage->info->ticket,sid,gen,l->key,open,cache,cap)||
    !l->ops->read_base_begin(l->ops->ctx,l))return fail(l);
 /* #2307 actual constructor before base BeginRead; BackgroundColor
    setter then BaseScene setter. Retail #9767 RawDataMode=false means
    consumed cooked BaseScene text does NOT store live path/load again. */
 memcpy(l->scene->background_color,l->source->rgba,4);
 if(!l->ops->read_raw_data_mode(l->ops->ctx,&raw)||raw||l->scene->base_name.size||l->source->camera_type<0||l->source->camera_type>UINT8_MAX)return fail(l);
 l->scene->camera_type=(uint8_t)l->source->camera_type;
 if(!marvel_product_prologue_layer_prepare(l->layer,lo,l->catalog,l->source,l->stage,marvel_prologue_scene_actual_go_list(l->scene),l->scene->scene,l->scene->context,l->scene->ticket,l->scene->scene_id)||
    !marvel_prologue_scene_bind_layer(l->scene,l->layer)||!marvel_product_prologue_layer_emit(l->layer)||
    l->groups_read!=l->catalog->group_count||l->members_read!=l->catalog->member_count||!l->loaded_playfield.object)return fail(l);
 l->read_complete=true;l->phase=0;return true; /* actual EndRead/cache publication outside this source method */
}
static bool group_read(MarvelPrologueSceneLifecycle*l){
 MarvelPrologueSceneList*gs=list(l,MPS_GROUPS);if(!gs||gs->count)return false;
 for(size_t k=0;k<l->catalog->group_count;k++){
  const MarvelStage01TypedGroup*t=l->catalog->groups+k;
  if(t->first_member>l->catalog->member_count||t->member_count>l->catalog->member_count-t->first_member)return false;
  /* #12964 constructor default difficulty1 then empty Members dictionary.
     #2307 source Difficulty setter precedes each distinct GroupMembership
     constructor, dictionary.Add(Guid,Membership), then Name/Type/Add. */
  MarvelPrologueSourceGroup*g=calloc(1,sizeof *g);if(!g)return false;g->typed=t;g->difficulty=1;g->capacity=t->member_count;
  if(!l->ops->retain_group(l->ops->ctx,l,g,&g->identity,&g->members_identity)||!g->identity||!g->members_identity||g->identity==g->members_identity)return false;
  g->difficulty=t->difficulty;
  if(g->capacity){g->members=calloc(g->capacity,sizeof *g->members);if(!g->members)return false;}
  for(size_t j=0;j<t->member_count;j++){
   MarvelCookedGuid id=l->catalog->members[t->first_member+j];
   if(has_member(g,id))return false; /* actual Dictionary.Add duplicate throws */
   MarvelPrologueSourceGroupMember*m=calloc(1,sizeof *m);if(!m)return false;
   if(!l->ops->retain_member(l->ops->ctx,l,g,m,&m->identity)||!m->identity)return false;
   m->guid=id;g->members[g->count++]=m;++l->members_read;
  }
  g->name=t->name;g->type=t->type;if(!group_live(l,g)||!append(gs,&g))return false;++l->groups_read;
 }
 return true;
}
static bool text_store(char*out,size_t cap,MarvelCookedBytes x){
 if(x.size>=cap||(x.size&&(!x.data||memchr(x.data,0,x.size))))return false;
 if(x.size)memcpy(out,x.data,x.size);out[x.size]=0;return true;
}
bool marvel_prologue_scene_lifecycle_read_tail(MarvelPrologueSceneLifecycle*l,MarvelProductPrologueLayer*layer){
 if(!root(l)||layer!=l->layer||l->phase!=MPSL_READ||layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT||layer->emitted!=l->catalog->object_count||l->loaded_playfield.object||!visit(l,MPSL_READ_TAIL,0))return false;
 l->phase=MPSL_READ_TAIL;MarvelPrologueSceneOwner*o=l->scene;const MarvelCookedSceneData*s=l->source;
 if(!group_read(l)||!marvel_prologue_scene_set_hud_type(o,s->hud)||!text_store(o->scene->music,sizeof o->scene->music,s->music)||!text_store(o->scene->musicIntro,sizeof o->scene->musicIntro,s->music_intro))return fail(l);
 o->offset_x=s->offset_x;o->offset_y=s->offset_y;
 /* #13036 setter changed path at reader tail => LoadPlayfield now,
    before #13169 collision Init. No default scene or second load later. */
 if(o->playfield_path.size||!marvel_cooked_string_equals(s->playfield,"Level\\Playfield\\LevelPrologue\\LevelPrologue"))return fail(l);
 o->playfield_path=s->playfield;
 if(!l->ops->load_playfield_source(l->ops->ctx,l,s->playfield,&l->loaded_playfield)||!l->loaded_playfield.object||!l->loaded_playfield.incarnation||!same_bytes(l->loaded_playfield.key,s->playfield)||
    l->loaded_playfield.decoded.size!=51833||!l->ops->owns_playfield_source(l->ops->ctx,l,&l->loaded_playfield))return fail(l);
 for(unsigned i=0;i<3;i++){if(!l->loaded_playfield.layers[i])return fail(l);for(unsigned j=0;j<i;j++)if(l->loaded_playfield.layers[i]==l->loaded_playfield.layers[j])return fail(l);}
 bool editor;
 if(!l->ops->init_loaded_layers(l->ops->ctx,l,&l->loaded_playfield)||!o->ops->read_editor(o->ops->ctx,&editor)||editor)return fail(l);
 o->scene->spawnerOff=!s->spawner_requested_enabled;l->phase=MPSL_READ;return true;
}
bool marvel_prologue_scene_lifecycle_loaded(MarvelPrologueSceneLifecycle*l){
 if(!root(l)||l->phase||!l->read_complete||l->loaded||l->stage->phase!=MARVEL_PROLOGUE_STAGE_INIT||
    !visit(l,MPSL_LOADED,0)||!l->ops->owns_loaded_scene(l->ops->ctx,l))return false;l->loaded=true;return true;
}
bool marvel_prologue_scene_lifecycle_group_by_name(MarvelPrologueSceneLifecycle*l,MarvelCookedBytes name,const MarvelPrologueSourceGroup**out){
 if(!out||!root(l)||!visit(l,MPSL_GROUP_QUERY,l->reset_round+(l->resetting?1:0)))return false;
 MarvelPrologueSceneList*gs=list(l,MPS_GROUPS);if(!gs)return false;MarvelPrologueSourceGroup**g=gs->rows;
 *out=NULL;for(size_t i=0;i<gs->count;i++){if(!group_live(l,g[i]))return false;if(same_bytes(g[i]->name,name)){*out=g[i];break;}}return true;
}
bool marvel_prologue_scene_lifecycle_group_member(const MarvelPrologueSceneLifecycle*l,const MarvelPrologueSourceGroup*g,size_t i,MarvelCookedGuid*out){
 if(!out||!group_live(l,g)||i>=g->count||!g->members[i]||!g->members[i]->identity||!visit(l,MPSL_GROUP_QUERY,l->reset_round+(l->resetting?1:0)))return false;
 MarvelPrologueSceneList*gs=list((MarvelPrologueSceneLifecycle*)l,MPS_GROUPS);if(!gs)return false;
 const MarvelPrologueSourceGroup*const*rows=gs->rows;bool found=false;
 for(size_t k=0;k<gs->count;k++)if(rows[k]==g){if(found)return false;found=true;}
 if(!found)return false;*out=g->members[i]->guid;return true;
}
static bool flatten(MarvelPrologueSceneLifecycle*l){
 MarvelPrologueSceneList*go=list(l,MPS_GO_LIST);if(!go)return false;
 /* #13221 actual reverse pairwise Id getters; cooked base is flattened.
    Real authored 67 GUIDs are unique, duplicate merge branch not guessed. */
 const MarvelPrologueLayerItem*rows=go->rows;
 for(size_t i=go->count;i>1;){--i;for(size_t j=i;j>0;){--j;MarvelCookedGuid a,b;if(!id_of(l,rows+i,&a)||!id_of(l,rows+j,&b)||guid_equal(a,b))return false;++l->flatten_comparisons;}}
 return true;
}
static bool static_views(MarvelPrologueSceneLifecycle*l){
 const MarvelPrologueSceneLifecycleOps*o=l->ops;void*u=o->ctx;MarvelPrologueSceneStaticViews hud={0},wipe={0};unsigned max;
 if(!o->read_static_views(u,MPSL_HUD_VIEWS,&hud))return false;
 if(!hud.array){
  if(!o->read_max_players(u,&max)||max==UINT_MAX||!o->create_static_view_array(u,MPSL_HUD_VIEWS,(size_t)max+1,&hud)||!hud.array||hud.count!=(size_t)max+1||
     !o->read_max_players(u,&max)||max==UINT_MAX||!o->create_static_view_array(u,MPSL_WIPE_VIEWS,(size_t)max+1,&wipe)||!wipe.array||wipe.count!=(size_t)max+1)return false;
 }else if(!o->read_static_views(u,MPSL_WIPE_VIEWS,&wipe))return false;
 if(!hud.array||!wipe.array||!hud.count||hud.count!=wipe.count)return false;
 for(size_t i=0;i<wipe.count;i++){
  const MarvelPrologueSceneStaticViews*arrays[]={&wipe,&hud};
  for(unsigned j=0;j<2;j++){const void*t=NULL;if(!o->read_view_target(u,arrays[j],i,&t))return false;if(!t&&!o->create_view_target(u,arrays[j],i,&t))return false;if(!t||!o->owns_view_target(u,arrays[j],i,t))return false;}
 }
 return true;
}
static bool cameras(MarvelPrologueSceneLifecycle*l,MarvelPrologueSceneList**out){return (*out=list(l,MPS_GAME_CAMERAS))!=NULL;}
bool marvel_prologue_scene_lifecycle_camera_contains(MarvelPrologueSceneLifecycle*l,const MarvelProloguePhysicalCamera*c,bool*out){
 MarvelPrologueSceneList*a;
 if(!c||!out||!visit(l,MPSL_CAMERA_LIST,l->reset_round+(l->resetting?1:0))||!cameras(l,&a)||!l->ops->owns_camera(l->ops->ctx,l,c))return false;
 MarvelProloguePhysicalCamera**rows=a->rows;*out=false;for(size_t i=0;i<a->count;i++)if(rows[i]==c){*out=true;break;}return true;
}
bool marvel_prologue_scene_lifecycle_camera_add(MarvelPrologueSceneLifecycle*l,MarvelProloguePhysicalCamera*c){
 bool has;MarvelPrologueSceneList*a;
 return marvel_prologue_scene_lifecycle_camera_contains(l,c,&has)&&!has&&cameras(l,&a)&&append(a,&c);
}
bool marvel_prologue_scene_lifecycle_camera_remove(MarvelPrologueSceneLifecycle*l,MarvelProloguePhysicalCamera*c){
 bool has;MarvelPrologueSceneList*a;if(!marvel_prologue_scene_lifecycle_camera_contains(l,c,&has)||!cameras(l,&a))return false;
 MarvelProloguePhysicalCamera**rows=a->rows;for(size_t i=0;i<a->count;i++)if(rows[i]==c){remove_at(a,i);break;}return true;
}
bool marvel_prologue_scene_lifecycle_current_camera(MarvelPrologueSceneLifecycle*l,MarvelProloguePhysicalCamera**out){
 MarvelPrologueSceneList*a;int index;if(!out||!visit(l,MPSL_CAMERA_LIST,l->reset_round+(l->resetting?1:0))||!cameras(l,&a)||!l->ops->read_actual_camera_index(l->ops->ctx,l,&index))return false;
 *out=NULL;if(index>=0&&(size_t)index<a->count){*out=((MarvelProloguePhysicalCamera**)a->rows)[index];if(!l->ops->owns_camera(l->ops->ctx,l,*out))return false;}
 l->scene->scene->camera=*out?&(*out)->motion_native:NULL;return true; /* mirror actual original getter only */
}
static bool update_cameras(MarvelPrologueSceneLifecycle*l){
 MarvelPrologueSceneList*a;if(!cameras(l,&a))return false;
 float w,h;if(!l->ops->read_screen_size(l->ops->ctx,&w,&h)||!isfinite(w)||!isfinite(h)||w<=0||h<=0||(double)w>=2147483648.0||(double)h>=2147483648.0)return false;
 float x=0,y=0,vw=w,vh=h,zoom=a->count>1?.5f:1.f;if(a->count>1){vw/=2;vh/=2;}
 for(size_t i=0;i<a->count;i++){
  MarvelProloguePhysicalCamera*c=((MarvelProloguePhysicalCamera**)a->rows)[i];bool editor;
  if(!l->ops->owns_camera(l->ops->ctx,l,c)||!l->ops->camera_render_view(l->ops->ctx,c,(int)x,(int)y,(int)vw,(int)vh)||
     !l->scene->ops->read_editor(l->scene->ops->ctx,&editor)||editor||!l->ops->camera_zoom(l->ops->ctx,c,zoom)||
     !marvel_product_prologue_camera_set_position(c,c->native.obj.pos))return false;
  x+=vw;if(x>=w){x=0;if(a->count==3&&i==1)x+=vw;y+=vh;}
  if(!l->ops->camera_type(l->ops->ctx,c,l->scene->camera_type))return false;
 }
 return true;
}
static bool repopulate_groups(MarvelPrologueSceneLifecycle*l){
 MarvelPrologueSceneList*go=list(l,MPS_GO_LIST),*gs=list(l,MPS_GROUPS),*u=list(l,MPS_UNTAGGED),*types=list(l,MPS_GROUPS_BY_TYPES);
 if(!go||!gs||!u||!types||types->element_size!=sizeof(MarvelPrologueGroupBucket))return false;
 u->count=0;MarvelPrologueSourceGroup**g=gs->rows;
 for(size_t i=0;i<go->count;i++){
  const MarvelPrologueLayerItem*item=(const MarvelPrologueLayerItem*)go->rows+i;bool tagged=false;
  for(size_t j=0;j<gs->count;j++){MarvelCookedGuid id;if(!group_live(l,g[j])||!id_of(l,item,&id))return false;if(has_member(g[j],id)){tagged=true;break;}}
  if(!tagged&&!append(u,&item->data))return false;
 }
 /* #13187 original clear dictionary then allocate new list for first
    group of each type. Old native backing retained for actual source GC
    lifetime/unwind; no reused list masquerading as original constructor. */
 MarvelPrologueGroupBucket*b=types->rows;
 for(size_t i=0;i<types->count;i++)if(!append(&l->retired_group_type_lists,&b[i].groups))return false;
 types->count=0;
 for(size_t i=0;i<gs->count;i++){
  if(!group_live(l,g[i]))return false;
  MarvelPrologueSceneList*t=NULL;b=types->rows;
  for(size_t j=0;j<types->count;j++)if(b[j].type==g[i]->type){t=b[j].groups;break;}
  if(!t){t=calloc(1,sizeof *t);if(!t)return false;t->element_size=sizeof(MarvelPrologueSourceGroup*);
   if(!l->ops->retain_group_type_list(l->ops->ctx,l,g[i]->type,t,&t->identity)||!t->identity)return false;
   MarvelPrologueGroupBucket row={g[i]->type,t};if(!append(types,&row))return false;}
  if(!l->ops->owns_group_type_list(l->ops->ctx,l,g[i]->type,t)||!append(t,&g[i]))return false;
 }
 return true;
}
static bool bucket(MarvelPrologueSceneLifecycle*l,int type,const MarvelPrologueSceneList**out){
 MarvelPrologueSceneList*a=list(l,MPS_GROUPS_BY_TYPES);if(!a||!out)return false;
 *out=NULL;MarvelPrologueGroupBucket*b=a->rows;for(size_t i=0;i<a->count;i++)if(b[i].type==type){
  if(!l->ops->owns_group_type_list(l->ops->ctx,l,type,b[i].groups))return false;*out=b[i].groups;return true;
 }
 return true; /* actual absent dictionary key */
}
static bool contains_bytes(MarvelCookedBytes s,MarvelCookedBytes part){
 if(!part.size)return true;if(!s.data||!part.data||part.size>s.size)return false;
 for(size_t i=0;i<=s.size-part.size;i++)if(!memcmp(s.data+i,part.data,part.size))return true;return false;
}
static bool filter_groups(MarvelPrologueSceneLifecycle*l){
 /* #13169 tail actual GetDifficultyGroups/#9584 and GameModeGroups/
    #9593 iterate real GroupsByTypes lists matching current source Id.
    Preserve original temporary candidate List (including duplicates). */
 MarvelPrologueSceneList*go=list(l,MPS_GO_LIST);if(!go||l->scene->open->common->active!=l->scene->scene)return false;
 const MarvelPrologueSceneList*diff=NULL,*mode=NULL;if(!bucket(l,2,&diff)||!bucket(l,4,&mode))return false;
 MarvelPrologueSceneList removals={.element_size=sizeof(MarvelPrologueLayerItem)};bool ok=false;
 for(size_t i=0;i<go->count;i++){
  MarvelPrologueLayerItem item=((MarvelPrologueLayerItem*)go->rows)[i];
  const MarvelPrologueSourceGroup*const*d=diff?diff->rows:NULL,*const*g=mode?mode->rows:NULL;
  for(size_t j=0;diff&&j<diff->count;j++){
   MarvelCookedGuid id;int32_t difficulty;
   if(!group_live(l,d[j])||!id_of(l,&item,&id))goto done;
   if(!has_member(d[j],id)||d[j]->type!=2)continue;
   if(!l->ops->read_difficulty(l->ops->ctx,&difficulty))goto done;
   if(d[j]->difficulty==difficulty){MarvelPrologueLayerItem*r=removals.rows;for(size_t k=0;k<removals.count;k++)if(r[k].data==item.data){remove_at(&removals,k);break;}break;}
   if(!append(&removals,&item))goto done;
  }
  for(size_t j=0;mode&&j<mode->count;j++){
   MarvelCookedGuid id;MarvelCookedBytes name;
   if(!group_live(l,g[j])||!id_of(l,&item,&id))goto done;
   if(!has_member(g[j],id)||g[j]->type!=4)continue;
   if(!l->ops->read_game_mode_name(l->ops->ctx,&name))goto done;
   if(!contains_bytes(g[j]->name,name)){if(!append(&removals,&item))goto done;break;}
  }
 }
 for(size_t k=0;k<removals.count;k++)if(!l->ops->remove_game_object(l->ops->ctx,l,(MarvelPrologueLayerItem*)removals.rows+k,true))goto done;
 ok=true;
done:free(removals.rows);return ok;
}
static bool same_room(MarvelPrologueSceneLifecycle*l,const MarvelPrologueStageScene*r){
 return root(l)&&l->loaded&&r&&r->scene_object==l->scene&&r->source_scene==l->scene->source_lifetime&&r->native_scene==l->scene->native_lifetime&&r->room&&r->room_object&&l->ops->owns_stage_room(l->ops->ctx,l,r);
}
static bool forward_register(MarvelPrologueSceneLifecycle*l){
 /* #13172 Registry.ClearAll before goList Monitor, then actual forward
    SetScene on all current non-null source GameObjectData entries,
    not just the immutable authored catalog. */
 MarvelPrologueSceneOwner*o=l->scene;
 if(!marvel_prologue_scene_clear_registry(o)||SDL_LockMutex(o->go_mutex))return false;
 MarvelPrologueSceneList*g=list(l,MPS_GO_LIST);bool ok=g!=NULL;
 for(size_t i=0;ok&&i<g->count;i++){
  MarvelPrologueLayerItem item=((MarvelPrologueLayerItem*)g->rows)[i];
  if(!marvel_prologue_scene_set_scene_item(o,&item)||!marvel_prologue_scene_owns_registered_item(o,&item))ok=false;
 }
 return !SDL_UnlockMutex(o->go_mutex)&&ok;
}
bool marvel_prologue_scene_lifecycle_register_begin(MarvelPrologueSceneLifecycle*l,MarvelProductPrologueLayer*layer){
 if(!root(l)||l->phase!=MPSL_INIT||!l->initializing||l->registry_list_locked||layer!=l->layer||layer->phase!=MARVEL_PROLOGUE_LAYER_REGISTER||
    !visit(l,MPSL_INIT,0)||SDL_LockMutex(l->scene->go_mutex))return false;
 l->registry_list_locked=true;return true;
}
bool marvel_prologue_scene_lifecycle_register_end(MarvelPrologueSceneLifecycle*l,MarvelProductPrologueLayer*layer){
 /* Always release same acquired real mutex even if source receiver fails;
    no guessed success of actual registration. */
 if(!l||!l->registry_list_locked||layer!=l->layer||!l->scene||!l->scene->go_mutex)return false;
 l->registry_list_locked=false;return !SDL_UnlockMutex(l->scene->go_mutex);
}
bool marvel_prologue_scene_lifecycle_collision_reset(MarvelPrologueSceneLifecycle*l,MarvelProloguePlayfieldRuntime*p,unsigned round){
 if(!root(l)||!l->resetting||l->phase!=MPSL_RESET||p!=l->playfield||round!=l->reset_round+1||
    !l->ops->owns_damage_reset(l->ops->ctx,l,round))return false;
 return marvel_prologue_collision_manager_reset(&l->scene->collision,round,&l->collision_receipt);
}
bool marvel_prologue_scene_lifecycle_owns_collision_reset(const MarvelPrologueSceneLifecycle*l,const MarvelProloguePlayfieldRuntime*p,unsigned round){
 return root(l)&&l->resetting&&l->phase==MPSL_RESET&&p==l->playfield&&round==l->reset_round+1&&
   l->collision_receipt.complete&&l->collision_receipt.round==round&&l->scene->collision.last.complete&&l->scene->collision.last.round==round&&l->collision_receipt.body_updates==l->scene->collision.last.body_updates;
}
bool marvel_prologue_scene_lifecycle_reset(MarvelPrologueSceneLifecycle*l,const MarvelPrologueStageScene*r){
 if(!same_room(l,r)||l->resetting||l->reset_round>=2||
    (!(l->initializing&&l->phase==MPSL_INIT&&!l->reset_round&&!l->initialized&&l->stage->phase==MARVEL_PROLOGUE_STAGE_INIT)&&
     !(l->initialized&&!l->initializing&&!l->phase&&l->reset_round==1&&l->stage->phase==MARVEL_PROLOGUE_STAGE_RESET)))return false;
 MarvelPrologueSceneLifePhase prior=l->phase;unsigned round=l->reset_round+1;l->phase=MPSL_RESET;l->resetting=true;
 const MarvelPrologueSceneLifecycleOps*h=l->ops;void*u=h->ctx;MarvelPrologueSceneOwner*o=l->scene;Scene*s=o->scene;
 if(!visit(l,MPSL_RESET,round))return fail(l);
 /* #13172 initial source stores and actual cache Reset then real
    PlayerManager.Players.ResetInBetweenLevels, independent original
    player lifecycle; not fake initial/selected player. */
 l->request_spawner_check=false;
 if(!h->set_animation_messages_disabled(u,l,false))return fail(l);l->animation_messages_disabled=false;s->started=false;
 if(!marvel_prologue_scene_reset_type_cache(o)||!h->player_reset_between_levels(u,l))return fail(l);
 s->spawnerOff=s->spawnerOffOnStart;MarvelPrologueSceneList*d=list(l,MPS_SPAWN_DISABLERS);if(!d)return fail(l);d->count=0;s->spawnDisablerCount=0;
 bool disabled=false;if(!h->read_level_start_cutscene_disabled(u,&disabled))return fail(l);if(disabled)s->spawnerOff=false;
 if(!h->base_reset(u,l))return fail(l);
 s->attemptedToSpawnPlayersOnce=false;MarvelPrologueSceneList*players=list(l,MPS_PLAYERS);if(!players)return fail(l);
 /* Source dictionary.Clear; native players list mirror same source
    dictionary, no fabricated hero or physical Unspawn here. Root
    actual R87 reverse Unspawn/Uninit removes transient bodies later. */
 players->count=0; /* native physical players remain until actual Unspawn */
 l->paused=l->pause_disabled=false;
 /* Original volatile Active store after actual pause setters, before
    sustain/join/alpha-mask fields. Same retained process source backing. */
 if(!h->reset_source_pause_fields(u,l))return fail(l);
 o->open->common->active=s;++l->active_stores;
 l->sustain_looped_sounds=l->joining_network_game=false;
 if(!h->reset_source_alpha_fields(u,l))return fail(l);
 if(!forward_register(l)||!repopulate_groups(l))return fail(l);
 if(o->hud&&!h->hud_reset(u,l,false))return fail(l);
 l->hide_hud=false;s->allowSpawningOverPits=false;
 bool should=false;if(!h->read_should_reset(u,&should)||(should&&!h->actual_players_start_game(u,l)))return fail(l);
 /* Exact source Playfield.Reset forward layer order, real DamageDisplay
    Reset then original CollisionManager.Reset same actual native map. */
 if(!marvel_prologue_playfield_runtime_reset(l->playfield,round)||!h->damage_display_reset(u,l,round)||
    !marvel_prologue_playfield_runtime_collision_reset(l->playfield,round)||!marvel_prologue_scene_lifecycle_owns_collision_reset(l,l->playfield,round))return fail(l);
 bool is_scene=false;if(!h->current_context_is_scene(u,&is_scene)||(is_scene&&!h->play_scene_music(u,l,false)))return fail(l);
 o->speed_ratio=1.f;s->freezeFrameDuration=0;s->disableCameraShake=false;
 /* R73 Playfield.Reset already performs its own freeze false; #13172
    source separate Scene setter calls actual source flag provider. */
 if(!l->playfield_ops->set_freeze_tile_animations(l->playfield_ops->ctx,l->playfield,false)||!h->set_reset_tile_speed_modifiers(u,l,false))return fail(l);
 bool editor;if(!o->ops->read_editor(o->ops->ctx,&editor)||editor||!h->main_shader_reset(u,l)||!h->set_ambient_transparent(u,l,false)||!h->set_ambient_transparent(u,l,true)||
    !h->set_music_dim(u,1.f)||!h->scene_info_visit(u,l,false,round)||!h->gameinfo_scene_reset(u,l,round)||!h->spawn_players(u,l,true,(Vec3){0},false))return fail(l);
 MarvelPrologueSceneList*a;if(!cameras(l,&a))return fail(l);
 for(size_t i=0;i<a->count;i++){MarvelProloguePhysicalCamera*c=((MarvelProloguePhysicalCamera**)a->rows)[i];if(!h->owns_camera(u,l,c)||!h->camera_force_reset(u,c)||!h->camera_update_position(u,c,0.f))return fail(l);}
 if(!update_cameras(l))return fail(l);s->started=true;
 if(o->hud&&!h->hud_reset(u,l,true))return fail(l);
 l->editor_has_changes=false;++l->reset_round;l->resetting=false;l->phase=prior;return true;
}
bool marvel_prologue_scene_lifecycle_init(MarvelPrologueSceneLifecycle*l,const MarvelPrologueStageScene*r){
 if(!same_room(l,r)||l->phase||l->initialized||l->initializing||l->stage->phase!=MARVEL_PROLOGUE_STAGE_INIT||!l->read_complete)return false;
 l->phase=MPSL_INIT;l->initializing=true;const MarvelPrologueSceneLifecycleOps*h=l->ops;void*u=h->ctx;MarvelPrologueSceneOwner*o=l->scene;Scene*s=o->scene;
 if(!visit(l,MPSL_INIT,0))return fail(l);
 /* #13169 Started=false and actual SpawnerEnabled getter: source
    _spawnerEnabled && no disablers && delay<=0, retain onStart. */
 MarvelPrologueSceneList*d=list(l,MPS_SPAWN_DISABLERS);if(!d)return fail(l);
 s->started=false;s->spawnerOffOnStart=s->spawnerOff||d->count||!(s->delayEnableSpawn<=0.f);
 if(!marvel_product_scene_open_init_list(o->open,&o->open_ref)||!marvel_product_scene_open_contains(o->open,&o->open_ref))return fail(l);
 /* Source Monitor.Exit before separate volatile Active store. */
 o->open->common->active=s;++l->active_stores;
 if(!flatten(l)||!static_views(l)||!h->base_init(u,l)||!marvel_prologue_scene_bind_collision(o,l->collision_ops)||!h->pool_manager_init(u,l))return fail(l);
 /* Named Playfield was already loaded by #13036 at reader tail, no
    second LoadContent. Actual forward Registry.ClearAll/SetScene. */
 if(!l->loaded_playfield.object||!h->owns_playfield_source(u,l,&l->loaded_playfield)||
    !marvel_product_prologue_layer_bind_gameobject_layer(l->layer,l->loaded_playfield.layers[2])||
    !marvel_product_prologue_layer_register(l->layer))return fail(l);
 if(!marvel_prologue_playfield_runtime_prepare(l->playfield,l->playfield_ops,l->stage,l->loaded_playfield.object,o->collections+MPS_REGISTRY,s,o->context,o->ticket,o->scene_id,l->loaded_playfield.incarnation,l->loaded_playfield.layers,l->loaded_playfield.key,l->loaded_playfield.decoded,l->height_rows,357u*36u)||
    !marvel_prologue_native_map_prepare(l->native_map,l->map_ops,l->playfield)||!marvel_prologue_scene_bind_map(o,l->playfield,l->native_map)||
    !marvel_prologue_playfield_runtime_init(l->playfield))return fail(l);
 bool editor;if(!o->ops->read_editor(o->ops->ctx,&editor)||editor)return fail(l);
 /* Original normal noneditor does not synthesize camera when empty. */
 if(o->hud){bool initialized=false;if(!h->read_hud_initialized(u,o->hud,&initialized)||(!initialized&&!marvel_prologue_scene_init_hud(o)))return fail(l);}
 if(!h->clear_minimap_override(u,l)||!h->add_graphics_reset(u,l)||!marvel_prologue_scene_lifecycle_reset(l,r))return fail(l);
 /* _initialized=true only AFTER complete actual virtual first Reset.
    Actual SceneInfo always attached StageRoom on this source path. */
 l->initialized=true;
 if(!update_cameras(l)||!h->scene_info_visit(u,l,true,0)||!o->ops->read_editor(o->ops->ctx,&editor)||editor||!filter_groups(l))return fail(l);
 l->initializing=false;l->phase=0;return true;
}
#endif
