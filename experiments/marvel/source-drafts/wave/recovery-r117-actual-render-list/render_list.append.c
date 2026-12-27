
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
static bool list_source(const MarvelPrologueRenderList*r){
 return r&&r->prepared&&!r->failed&&r->ops&&r->camera&&r->playfield&&r->source_list&&r->monitor&&r->items&&r->capacity&&
 source(r->camera)&&r->camera->phase==MPCP_WORLD_OPEN&&r->camera->life->playfield==r->playfield&&
 r->camera->life->scene->playfield==r->playfield&&r->playfield->initialized&&!r->playfield->failed&&
 r->playfield->scene==r->camera->life->scene->scene&&r->playfield->stage_owner==r->camera->life->stage&&
 r->playfield->context==r->camera->life->scene->context&&r->playfield->ticket==r->camera->life->scene->ticket&&
 r->playfield->scene_id==r->camera->life->scene->scene_id&&r->playfield->layers[2]==r->camera->life->layer->gameobject_layer&&
 r->ops->owns_list(r->ops->ctx,r)&&r->ops->owns_render(r->ops->ctx,r);
}
bool marvel_prologue_render_list_prepare(MarvelPrologueRenderList*r,const MarvelPrologueRenderListOps*o,
 MarvelPrologueCameraPass*p,MarvelProloguePlayfieldRuntime*f,const void*list,SDL_mutex*monitor,
 MarvelPrologueRenderListEntry*items,size_t cap){
 if(!r||r->prepared||!o||!p||!f||!list||!monitor||!items||!cap||
 !o->owns_list||!o->owns_render||!o->playfield_prefix||!o->layer_hidden||!o->begin_layer||!o->layer_tint||!o->open_layer_enumerator||!o->end_layer||
 !o->actor_gate||!o->begin_children||!o->next_child||!o->end_children||!o->owns_sublayer||
 !o->tile_identity||!o->read_is3d||!o->read_can_flat||!o->read_priority||!o->read_shadow_priority||
 !o->read_render_editor||!o->read_shadow_state||!o->set_tint||!o->read_shadows||!o->render_entry||!o->collision_tint||!o->collision_render)return false;
 *r=(MarvelPrologueRenderList){.ops=o,.camera=p,.playfield=f,.source_list=list,.monitor=monitor,.items=items,.capacity=cap,.prepared=true};
 if(!o->owns_list(o->ctx,r)){r->failed=true;return false;}return true;
}
static bool append_entry(MarvelPrologueRenderList*r,MarvelPrologueRenderListEntry v){
 if(!list_source(r)||!r->locked||r->visit!=MPRL_COLLECT||r->used>=r->capacity||!isfinite(v.priority))return false;
 v.insertion=r->used;r->items[r->used++]=v;r->refresh=true;return true;
}
static bool add_sublayer(MarvelPrologueRenderList*r,const void*sub,uint64_t id,const MarvelPrologueLayerItem*row,
 const MarvelPrologueSceneObjectRef*ref,bool tinted,const uint8_t tint[4]){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;
 if(!sub||!id||!o->owns_sublayer(u,r,sub,id))return false;
 MarvelPrologueRenderListEntry v={.sublayer=sub,.incarnation=id,.has_forced_tint=tinted,.primary=row!=NULL};
 if(row){if(!ref||ref->object!=sub||ref->incarnation!=id)return false;v.row=*row;v.actor=*ref;}
 memcpy(v.forced_tint,tint,4);
 bool is3d,flat;
 /* Original #16372 Get_Is3D -> if true CanRenderFlat -> if true flat priority/Add,
    then normal priority/Add, preserving insertion order. */
 if(!o->read_is3d(u,r,&is3d))return false;
 if(is3d){if(!o->read_can_flat(u,r,sub,&flat))return false;
  if(flat){v.type=1;if(!o->read_priority(u,r,sub,true,&v.priority)||!append_entry(r,v))return false;}}
 v.type=0;
 return o->read_priority(u,r,sub,false,&v.priority)&&append_entry(r,v)&&o->owns_sublayer(u,r,sub,id);
}
static bool owns_go_list(const MarvelPrologueSceneOwner*s,const MarvelPrologueSceneList*a){
 return a&&a==s->collections+MPS_GO_LIST&&a->identity&&a->rows&&a->count<=a->capacity&&
 a->element_size==sizeof(MarvelPrologueLayerItem)&&s->ops->owns_collection(s->ops->ctx,s,MPS_GO_LIST,a,a->identity);
}
static bool registered_actor(const MarvelPrologueSceneOwner*s,const MarvelPrologueSceneObjectRef*a){
 const MarvelPrologueSceneList*l=s->collections+MPS_REGISTRY;
 if(!l->identity||!l->rows||l->count>l->capacity||l->element_size!=sizeof(MarvelPrologueSceneRegistryEntry)||
 !s->ops->owns_collection(s->ops->ctx,s,MPS_REGISTRY,l,l->identity))return false;
 const MarvelPrologueSceneRegistryEntry*q=l->rows;unsigned matches=0;
 for(size_t i=0;i<l->count;i++)if(q[i].object==a->object&&q[i].native==a->native&&q[i].incarnation==a->incarnation)++matches;
 return matches==1;
}
static bool actor_children(MarvelPrologueRenderList*r,const MarvelPrologueSceneObjectRef*a,bool tinted,const uint8_t tint[4]){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;const void*it=NULL;
 if(!o->begin_children(u,r,a,&it))return false;
 if(!it)return true; /* original actual null SubLayers getter */
 bool ok=true;
 for(;;){const void*item=NULL;uint64_t id=0;bool has=false;
  if(!o->next_child(u,r,it,&item,&id,&has)){ok=false;break;}
  if(!has){if(item||id)ok=false;break;}
  if(!add_sublayer(r,item,id,NULL,NULL,tinted,tint)){ok=false;break;}
 }
 return o->end_children(u,r,it)&&ok;
}
static bool collect_gameobjects(MarvelPrologueRenderList*r,bool tinted,const uint8_t tint[4]){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;const MarvelPrologueSceneOwner*s=r->camera->life->scene;
 const MarvelPrologueSceneList*a=s->collections+MPS_GO_LIST;
 if(!owns_go_list(s,a))return false;
 const size_t count=a->count;const void*rows=a->rows;const uint64_t generation=a->identity;
 for(size_t i=0;i<count;i++){
  if(!owns_go_list(s,a)||a->count!=count||a->rows!=rows||a->identity!=generation)return false;
  const MarvelPrologueLayerItem row=((const MarvelPrologueLayerItem*)rows)[i];
  MarvelPrologueSceneObjectRef ref={0};
  if(!row.data||!row.incarnation||!s->ops->read_item_source(s->ops->ctx,s,&row,&ref)||
   !ref.object||ref.incarnation!=row.incarnation||ref.native!=row.body||
   !s->ops->owns_source_object(s->ops->ctx,s,&ref))return false;
  bool active,initialized,allow;
  /* Actual #16458 order, short circuit before getter of next predicate. No Visible test. */
  if(!o->actor_gate(u,r,&row,&ref,0,&active)||(row.body&&active!=row.body->active))return false;
  if(!active)continue;
  if(!o->actor_gate(u,r,&row,&ref,1,&initialized)||(row.body&&initialized!=row.body->initialized))return false;
  if(!initialized)continue;
  if(!o->actor_gate(u,r,&row,&ref,2,&allow))return false;
  if(!allow)continue;
  const Scene*actual=NULL;
  if(!s->ops->read_source_scene(s->ops->ctx,&ref,&actual)||actual!=s->scene||!registered_actor(s,&ref)||
    !add_sublayer(r,ref.object,ref.incarnation,&row,&ref,tinted,tint)||
    !actor_children(r,&ref,tinted,tint))return false;
 }
 return owns_go_list(s,a)&&a->count==count&&a->rows==rows&&a->identity==generation;
}
static bool add_layer(MarvelPrologueRenderList*r,unsigned index){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;const void*l=r->playfield->layers[index];bool hidden,force;
 if(!l||!o->layer_hidden(u,r,l,false,&hidden))return false;
 if(hidden)return true;
 if(!o->layer_hidden(u,r,l,true,&force))return false;
 if(force)return true;
 const void*enumerable=NULL,*iter=NULL;bool tinted=false;uint8_t tint[4]={0};
 if(!o->begin_layer(u,r,l,&enumerable)||!enumerable||!o->layer_tint(u,r,l,&tinted,tint)||
 !o->open_layer_enumerator(u,r,enumerable,&iter)||!iter)return false;
 bool ok=true;
 if(ok&&index==1){uint64_t id=0;
  /* #16683 TileLayer.SubLayers yields this once and then ends. */
  ok=o->tile_identity(u,r,l,&id)&&add_sublayer(r,l,id,NULL,NULL,tinted,tint);
 }else if(ok&&index==2)ok=collect_gameobjects(r,tinted,tint);
 else if(ok)ok=false;
 return o->end_layer(u,r,iter)&&ok;
}
static bool precedes(const MarvelPrologueRenderListEntry*a,const MarvelPrologueRenderListEntry*b){
 return a->priority>b->priority||(a->priority==b->priority&&a->insertion<b->insertion);
}
static bool emit_item(MarvelPrologueRenderList*r,const MarvelPrologueRenderListEntry*i,MarvelPrologueRenderListVisit v){
 if(!list_source(r)||!r->locked||!r->rendering||!i||r->serial==UINT64_MAX)return false;
 if(i->type!=2&&(!i->sublayer||!r->ops->owns_sublayer(r->ops->ctx,r,i->sublayer,i->incarnation)))return false;
 r->current=i;r->visit=v;r->current_visit=++r->serial;
 bool ok;
 if(v==MPRL_NORMAL&&i->primary&&i->row.typed&&i->row.typed->is_texture){
  /* Exact actual source TextureGameObject.Render, not stock draw or source role alias. */
  MarvelProloguePhysicalTexture*t=(MarvelProloguePhysicalTexture*)i->row.body;
  ok=t&&marvel_product_prologue_texture_owns(t,&i->row)&&marvel_product_prologue_texture_render(t);
 }else ok=r->ops->render_entry(r->ops->ctx,r,i,v);
 return ok&&list_source(r)&&r->current==i&&r->visit==v;
}
static bool draw_list(MarvelPrologueRenderList*r){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;bool editor=false;
 const void*shadow=NULL;
 r->visit=MPRL_RENDER_PREFIX;
 if(!r->refresh||!o->read_render_editor(u,r,&editor)||editor)return false;
 /* Original #16375 list refresh, descending Single priority, tie ascending insertion Index.
    All admitted priorities finite. Deterministic insertion sort yields identical order. */
 for(size_t n=1;n<r->used;n++){MarvelPrologueRenderListEntry a=r->items[n];size_t j=n;
  while(j&&precedes(&a,&r->items[j-1])){r->items[j]=r->items[j-1];--j;}
  r->items[j]=a;
 }
 r->refresh=false;
 if(!o->read_shadow_state(u,r,&shadow)||shadow!=r->playfield->shadow)return false;
 r->rendering=true;
 for(size_t n=0;n<r->used;n++){
  const MarvelPrologueRenderListEntry*i=r->items+n;
  r->current=i;r->visit=MPRL_NONE;r->current_visit=0;
  if(!o->set_tint(u,r,i))return false;
  if(i->type==0){if(!emit_item(r,i,MPRL_NORMAL))return false;}
  else if(i->type==1){bool shadows;
   if(!o->read_shadows(u,r,&shadows)||
    (shadows&&!shadow&&!emit_item(r,i,MPRL_SHADOW_DRAW))||!emit_item(r,i,MPRL_FLAT))return false;
  }else if(i->type==2){bool shadows;
   if(!o->read_shadows(u,r,&shadows))return false;
   if(shadows&&shadow){
    r->marker=i;
    if(!emit_item(r,i,MPRL_SHADOW_BEGIN))return false;
    /* Actual sorted flat enumeration in shadow target, no extra ForcedTint setter. */
    for(size_t j=0;j<r->used;j++)if(r->items[j].type==1&&!emit_item(r,r->items+j,MPRL_SHADOW_DRAW))return false;
    if(!emit_item(r,i,MPRL_SHADOW_END)||!emit_item(r,i,MPRL_SHADOW_COMPOSITE))return false;
    r->marker=NULL;
   }
  }else return false;
 }
 r->current=NULL;r->current_visit=0;r->visit=MPRL_NONE;r->rendering=false;return true;
}
bool marvel_prologue_render_list_run(MarvelPrologueRenderList*r){
 if(!list_source(r)||r->locked||r->rendering||r->current||r->outer>=r->camera->outer||SDL_LockMutex(r->monitor))return false;
 r->locked=true;r->outer=r->camera->outer;r->visit=MPRL_PLAYFIELD_PREFIX;
 bool ok=list_source(r)&&r->ops->playfield_prefix(r->ops->ctx,r);
 if(ok){r->used=0;r->layer_visits=0;r->refresh=true;r->visit=MPRL_COLLECT;}
 for(unsigned i=1;i<3&&ok;i++){++r->layer_visits;ok=add_layer(r,i);}
 if(ok){MarvelPrologueRenderListEntry shadow={.type=2};
  ok=r->ops->read_shadow_priority(r->ops->ctx,r,&shadow.priority)&&append_entry(r,shadow);
 }
 if(ok)ok=draw_list(r);
 if(ok){const uint8_t tint[4]={192,192,192,192}; /* FNA Color.FromNonPremultiplied white/192 */
  r->visit=MPRL_COLLISION;
  ok=r->ops->collision_tint(r->ops->ctx,r,r->playfield->layers[0],tint)&&
     r->ops->collision_render(r->ops->ctx,r,r->playfield->layers[0])&&list_source(r);
 }
 r->current=r->marker=NULL;r->current_visit=0;r->rendering=false;r->visit=MPRL_NONE;r->locked=false;
 if(SDL_UnlockMutex(r->monitor))ok=false;
 if(!ok)r->failed=true;
 return ok;
}
bool marvel_prologue_render_list_read_static(void*u,const MarvelPrologueCameraPass*p,
 const MarvelProloguePhysicalTexture*t,MarvelPrologueRenderListItem*out){
 const MarvelPrologueRenderList*r=u;
 if(!out||!t||!r||r->camera!=p||!list_source(r)||!r->locked||!r->rendering||r->outer!=p->outer||
 r->visit!=MPRL_NORMAL||!r->current_visit||!r->current||r->current->type||!r->current->primary||
 !r->current->row.typed||!r->current->row.typed->is_texture||
 !marvel_product_prologue_texture_owns(t,&r->current->row)||
 !r->ops->owns_sublayer(r->ops->ctx,r,r->current->sublayer,r->current->incarnation))return false;
 *out=(MarvelPrologueRenderListItem){.actor=t,.visit=r->current_visit,.priority=r->current->priority,.normal=true,.has_forced_tint=r->current->has_forced_tint};
 memcpy(out->forced_tint,r->current->forced_tint,4);return true;
}
bool marvel_prologue_render_list_owns_static(void*u,const MarvelPrologueCameraPass*p,const MarvelPrologueRenderListItem*i){
 MarvelPrologueRenderListItem a={0};
 return i&&marvel_prologue_render_list_read_static(u,p,i->actor,&a)&&a.visit==i->visit&&a.priority==i->priority&&
 a.normal==i->normal&&a.has_forced_tint==i->has_forced_tint&&!memcmp(a.forced_tint,i->forced_tint,4);
}
#endif
