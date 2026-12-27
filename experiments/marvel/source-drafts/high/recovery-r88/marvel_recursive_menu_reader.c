#include "marvel_recursive_menu_reader.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool eq(MarvelCookedBytes s,const char*x){return marvel_cooked_string_equals(s,x);}
MarvelRecursiveMenuType marvel_recursive_menu_type(MarvelCookedBytes t){
 return eq(t,T(GroupControl))?MRM_GROUP:eq(t,T(ColoredBoxControl))?MRM_BOX:eq(t,T(NinePatchControl))?MRM_NINE:eq(t,T(AnimatedObjectControl))?MRM_ANIM:0;
}
bool marvel_recursive_menu_split_properties(MarvelRecursiveMenuRow*r,MarvelCookedBytes b){
 if(!r||r->prop_count||!b.data)return false;
 size_t start=0;
 for(size_t i=0;i<=b.size;i++)if(i==b.size||b.data[i]==','){
  if(r->prop_count>=64)return false;
  r->properties[r->prop_count++]=(MarvelCookedBytes){b.data+start,i-start};start=i+1;
 }
 return true;
}
typedef struct Writer {uint8_t*b;size_t cap,at;} Writer;
static bool put(Writer*w,const void*p,size_t n){if(!w||(!p&&n)||w->at>w->cap||n>w->cap-w->at)return false;if(n)memcpy(w->b+w->at,p,n);w->at+=n;return true;}
static bool wr_u32(Writer*w,uint32_t v){uint8_t a[4]={v,v>>8,v>>16,v>>24};return put(w,a,4);}
static bool flag(Writer*w,bool v){uint8_t b=v?1:0;return put(w,&b,1);}
static bool length(Writer*w,size_t n){if(n>INT32_MAX)return false;do{uint8_t b=(uint8_t)(n&127u);n>>=7;if(n)b|=128;if(!put(w,&b,1))return false;}while(n);return true;}
static bool str(Writer*w,MarvelCookedBytes s){return (!s.size||s.data)&&length(w,s.size)&&put(w,s.data,s.size);}
static MarvelCookedBytes lit(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool f32(Writer*w,float f){uint32_t i;memcpy(&i,&f,4);return wr_u32(w,i);}
static bool guid(Writer*w,MarvelCookedGuid g){
 static const char hex[]="0123456789abcdef";uint8_t b[36];size_t j=0;
 for(size_t i=0;i<16;i++){if(i==4||i==6||i==8||i==10)b[j++]='-';b[j++]=hex[g.identity[i]>>4];b[j++]=hex[g.identity[i]&15];}
 return j==36&&str(w,(MarvelCookedBytes){b,j});
}
static bool write_properties(Writer*w,const MarvelRecursiveMenuRow*r){
 /* #9695 getter appends comma iff the currently accumulated string
    has positive length. Preserve Split empty elements exactly. */
 size_t n=0;for(size_t i=0;i<r->prop_count;i++){if(n&&n==SIZE_MAX)return false;if(n)++n;if(r->properties[i].size>SIZE_MAX-n)return false;n+=r->properties[i].size;}
 if(!length(w,n))return false;size_t emitted=0;static const uint8_t comma=',';
 for(size_t i=0;i<r->prop_count;i++){MarvelCookedBytes q=r->properties[i];if(emitted){if(!put(w,&comma,1))return false;++emitted;}if(!put(w,q.data,q.size))return false;emitted+=q.size;}
 return emitted==n;
}
static bool write_value(Writer*w,const MarvelFrontendField*f,const MarvelRecursiveMenuValue*v){
 switch(f->kind){
 case MARVEL_FRONTEND_STRING:return str(w,f->value.text);
 case MARVEL_FRONTEND_FLAG:return flag(w,f->value.flag);
 case MARVEL_FRONTEND_RGBA:return put(w,f->value.color.rgba,4);
 case MARVEL_FRONTEND_I32:for(unsigned j=0;j<f->count;j++)if(!wr_u32(w,(uint32_t)f->value.i[j]))return false;return true;
 case MARVEL_FRONTEND_U32:return wr_u32(w,f->value.u);
 case MARVEL_FRONTEND_F32:for(unsigned j=0;j<f->count;j++)if(!f32(w,f->value.f[j]))return false;return true;
 case MARVEL_FRONTEND_ANIMATION:case MARVEL_FRONTEND_ANIMATION_TEXTURE:
  return v->identity&&v->reader&&v->reader->source&&eq(v->tag,v->reader->source->name)&&eq(v->tag,f->kind==MARVEL_FRONTEND_ANIMATION?T(AnimationID):T(AnimationTextureID))&&str(w,lit(v->reader->source->name))&&str(w,v->id);
 default:return false;
 }
}
static bool write_object(Writer*w,const MarvelRecursiveMenuRow*r,bool tag,unsigned depth){
 if(!r||!r->typed||!r->reader||!r->reader->source||!eq(r->typed->base.reader_name,r->reader->source->name)||!r->base_read||!r->read_complete||!r->priority.identity||!r->prop_count||depth>32||r->child_count!=r->typed->child_count||
    r->field_count!=r->typed->field_count||r->field_count>9)return false;
 /* #10516 Write(false) suppresses only this outer type string; #9725
    BeginWrite always writes a length placeholder, #9726 EndWrite
    backpatches the exact length. Child Save writes tag then its body. */
 if(tag&&!str(w,lit(r->reader->source->name)))return false;size_t start=w->at;
 if(!wr_u32(w,0)||!write_properties(w,r)||!wr_u32(w,(uint32_t)r->child_count))return false;
 for(size_t i=0;i<r->child_count;i++)if(!r->children[i]||!r->children[i]->end_read||!write_object(w,r->children[i],true,depth+1))return false;
 if(!guid(w,r->id)||!str(w,r->name)||!f32(w,r->position[0])||!f32(w,r->position[1])||!f32(w,r->position[2])||
    !r->priority.reader||!r->priority.reader->source||!eq(r->priority.tag,r->priority.reader->source->name)||!str(w,lit(r->priority.reader->source->name))||!str(w,r->priority.id)||!flag(w,r->start_active))return false;
 for(size_t k=0;k<r->field_count;k++)if(!write_value(w,r->fields+k,r->values+k))return false;
 size_t n=w->at-start;if(n>UINT32_MAX)return false;uint32_t v=(uint32_t)n;
 for(unsigned j=0;j<4;j++)w->b[start+j]=(uint8_t)(v>>(8*j));return true;
}
bool marvel_recursive_menu_serialize(MarvelRecursiveMenuRow*r){
 if(!r||!r->typed||r->serialized||r->written||r->data_size<4||r->data_size!=r->typed->source_data_size||!r->read_complete||r->end_read)return false;
 /* Actual #9724 array is zero allocated to the source dataSize;
    live Write(false) uses the bounded array, not original body bytes. */
 r->serialized=calloc(r->data_size,1);if(!r->serialized)return false;
 Writer w={r->serialized,r->data_size,0};if(!write_object(&w,r,false,0))return false;r->written=w.at;return true;
}
static bool live(const MarvelRecursiveMenuReader*r){
 return r&&r->prepared&&!r->failed&&r->ops&&r->root&&r->root->locked&&!r->root->failed&&r->root->phase==MMG_READ&&
  r->root->typed_bound&&r->root->menu_object==r->tree&&r->tree==r->controls->tree&&r->presenter->tree==r->tree&&
  r->root->disc->process->paris_object_scope==1&&r->ops->owns_root(r->ops->ctx,r);
}
static bool next_id(MarvelRecursiveMenuReader*r,uint64_t*out){
 if(!live(r)||!out||*out||!marvel_product_global_services_identity_begin(r->root->disc->globals))return false;
 bool ok=*r->root->disc->globals->serial<UINT64_MAX;if(ok)*out=++*r->root->disc->globals->serial;
 return marvel_product_global_services_identity_end(r->root->disc->globals)&&ok;
}
static bool event(MarvelRecursiveMenuReader*r,MarvelMainMenuReadKind kind,size_t n,size_t field,const void*object,const MarvelOriginalBinaryReader**out){
 if(!live(r)||!r->running||r->event||!object||!out||*out||r->root->completed>=r->root->plan.count)return false;
 const MarvelMainMenuReadEvent*e=r->root->plan.events+r->root->completed;
 if(e->kind!=kind||e->node!=n||e->field!=field)return false;
 r->event=e;r->subject=object;
 bool ok=marvel_original_main_gamemenu_visit(r->root,r->root->completed,object,out);
 r->event=NULL;r->subject=NULL;return ok;
}
bool marvel_recursive_menu_owns_event(const MarvelRecursiveMenuReader*r,const MarvelOriginalMainGameMenu*m,const MarvelMainMenuReadEvent*e,const void*subject,const MarvelOriginalBinaryReader*x){
 if(!live(r)||!r->running||m!=r->root||e!=r->event||subject!=r->subject||e!=m->plan.events+m->completed||e->node>=r->tree->count)return false;
 const MarvelRecursiveMenuRow*q=r->rows+e->node;
 switch(e->kind){
 case MMRC_CONTROL_BEGIN:return subject==r->tree->node+e->node&&!q->constructed&&x&&q->typed==m->plan.typed->nodes+e->node;
 case MMRC_CONTROL_END:return subject==q->control&&q->read_complete&&q->end_read&&q->serialized&&q->reader==x;
 case MMRC_CHILD_ADD:return !x&&subject==q->control&&q->end_read&&e->parent<r->tree->count&&r->rows[e->parent].constructed&&!r->rows[e->parent].base_read&&
    r->rows[e->parent].child_count&&r->rows[e->parent].children[r->rows[e->parent].child_count-1]==q;
 case MMRC_ROOT_ADD:return !x&&subject==q->control&&q->end_read&&q->typed->parent==SIZE_MAX;
 case MMRC_VALUE_BEGIN:case MMRC_VALUE_END:{
  const MarvelRecursiveMenuValue*v=e->field==SIZE_MAX?&q->priority:(e->field>=q->typed->first_field&&e->field-q->typed->first_field<9?q->values+e->field-q->typed->first_field:NULL);
  return v&&subject==v&&x&&q->constructed&&(e->kind==MMRC_VALUE_BEGIN?!v->identity:(v->identity&&v->reader==x));
 }
 default:return false;
 }
}
static bool value(MarvelRecursiveMenuReader*r,size_t n,size_t f,MarvelRecursiveMenuValue*v,MarvelCookedBytes tag,MarvelCookedBytes id,unsigned type,unsigned linked){
 const MarvelOriginalBinaryReader*x=NULL;if(!event(r,MMRC_VALUE_BEGIN,n,f,v,&x)||!x||x->source->type_def!=type||x->linked_type.assembly!=2||x->linked_type.type_def!=linked||!next_id(r,&v->identity))return false;
 v->reader=x;v->tag=tag;v->id=id;const MarvelOriginalBinaryReader*y=NULL;
 return event(r,MMRC_VALUE_END,n,f,v,&y)&&y==x;
}
static bool base_ctor(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q){
 /* #14049 MenuObject Dependencies before original GameObject2d
    #9330 active/startActive true, hits, GUID and time, two priority
    objects, #9685 ParisObject properties, Children, Disposed true. */
 q->visible=true;if(!next_id(r,&q->dependencies.identity))return false;
 q->active=q->start_active=true;
 if(!next_id(r,&q->hits.identity)||!r->ops->new_guid(r->ops->ctx,r,q,&q->ctor_guid)||!marvel_source_local_datetime_ticks(NULL,&q->ctor_time)||
    !next_id(r,&q->ctor_priority.identity)||!next_id(r,&q->override_priority.identity))return false;
 q->focus=true;
 if(!next_id(r,&q->ctor_properties.identity)||!next_id(r,&q->children_identity))return false;
 if((q->ctor_guid.identity[6]>>4)!=4||(q->ctor_guid.identity[8]&0xc0)!=0x80)return false;
 for(size_t i=0;i<r->tree->count;i++)if(r->rows+i!=q&&r->rows[i].constructed&&
    (!memcmp(r->rows[i].ctor_guid.identity,q->ctor_guid.identity,16)||!memcmp(r->rows[i].id.identity,q->ctor_guid.identity,16)))return false;
 q->ctor_priority.id=q->override_priority.id=lit("");
 q->id=q->ctor_guid;q->name=lit("");
 q->disposed=true;r->visit=MRMV_UNLINK;
 if(!r->ops->unlink(r->ops->ctx,r,q))return false;
 r->visit=MRMV_CTOR;q->scene=NULL;q->creator=NULL;
 return marvel_source_local_datetime_ticks(NULL,&q->disposed_time);
}
static bool class_ctor(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,size_t n){
 const MarvelFrontendNode*t=q->typed;MarvelNativeMenuControl*c=r->tree->node+n;
 if(c->id||c->live||q->constructed)return false;
 q->control=c;r->current=q;r->visit=MRMV_CTOR;
 if(!next_id(r,&c->id))return false;
 c->menu=r->tree->id;c->ordinal=n;c->typed=r->tree->typed;c->source=t;c->parent=t->parent==SIZE_MAX?0:r->tree->node[t->parent].id;c->live=true;c->visible=true;
 MarvelFrontendPresentedControl*p=r->presenter->presenter.nodes+n;MarvelProductMenuControlRuntimeRow*native=r->controls->row+n;
 if(p->node||native->node)return false;p->node=c;native->node=c;native->tint=0xffffffff;native->max_lines=INT32_MAX;native->button_cache_empty=true;
 /* Actual derived field initializers precede MenuObject base. */
 if(q->type==MRM_BOX){memset(q->box_color,255,4);q->box_dimensions[2]=20;q->box_dimensions[3]=10;}
 if(q->type==MRM_NINE){q->texture_path=lit("");q->stretch_middle=true;memset(q->nine_tint,255,4);}
 if(q->type==MRM_ANIM){
  memset(q->anim_color,255,4);
  if(!next_id(r,&q->animator_identity))return false;
  /* #16808 actual native Animator source backing on real presenter
     before subsequent AnimationID/AnimationTextureID allocations. */
  p->animator=(Animator){.visible=true,.playSpeed=1.f,.marvelLoopingSound=-1};
  q->animation_path=lit("");
  if(!next_id(r,&q->ctor_start_anim.identity)||!next_id(r,&q->ctor_animation_texture.identity))return false;
  q->ctor_start_anim.id=q->ctor_animation_texture.id=lit("");
  q->anim_messages=q->anim_screen_visible=q->anim_audible=true;q->anim_scale=1.f;
  memset(q->anim_color,255,4);memset(q->blink_color,255,4);
 }
 if(!base_ctor(r,q))return false;
 if(q->type==MRM_ANIM){p->scale=1.f;p->color=0xffffffff;}
 q->constructed=true;++r->constructed;
 /* #9723 source BeginRead saves actual game-menu Scope1 and dataSize.
    #2285 reads InstanceProperties setter before #1961 child count. */
 q->saved_scope=1;q->data_size=t->source_data_size;
 if(q->data_size<4||q->data_size!=t->source_body.size+4||!next_id(r,&q->properties_identity)||!marvel_recursive_menu_split_properties(q,t->base.instance_properties))return false;
 q->child_capacity=t->child_count;
 if(q->child_capacity){q->children=calloc(q->child_capacity,sizeof *q->children);if(!q->children)return false;}
 return true;
}
static bool base_read(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,size_t n){
 const MarvelFrontendNode*t=q->typed;MarvelNativeMenuControl*c=q->control;
 if(q->child_count!=q->child_capacity||q->base_read||!q->disposed||q->scene||q->creator)return false;
 /* #9345 Unregister/Register with null actual Scene, authored ID;
    #14066 Position before Initialized: no movement of children.
    #15122 override also stores actual Animator position. */
 q->id=t->base.id;q->name=t->base.name;
 q->position[0]=c->x=t->base.x;q->position[1]=c->y=t->base.y;q->position[2]=c->z=t->base.z;
 memcpy(q->initial,q->position,sizeof q->initial);q->dirty=c->x!=0||c->y!=0||c->z!=0;
 if(q->type==MRM_ANIM){q->anim_position[0]=c->x;q->anim_position[1]=c->y;}
 if(!value(r,n,SIZE_MAX,&q->priority,t->priority_reader,t->base.render_priority,289,2955))return false;
 q->start_active=t->base.starts_active;q->base_read=true;return true;
}
static bool derived_read(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,size_t n){
 const MarvelFrontendNode*t=q->typed;const MarvelFrontendMenu*m=r->tree->typed;MarvelFrontendPresentedControl*p=r->presenter->presenter.nodes+n;
 MarvelProductMenuControlRuntimeRow*a=r->controls->row+n;
 const size_t expected=q->type==MRM_GROUP?0:q->type==MRM_BOX?3:q->type==MRM_NINE?7:9;
 if(t->field_count!=expected)return false;
 for(size_t j=0;j<expected;j++){
  const MarvelFrontendField*f=m->fields+t->first_field+j;
  /* Original source scalar/setter order, then real nested type Read for
     source class IDs. Parent derived setters occur after all children. */
  q->fields[j]=*f;
  if(q->type==MRM_BOX){
   if(j==0&&f->kind==MARVEL_FRONTEND_RGBA)memcpy(q->box_color,f->value.color.rgba,4);
   else if(j==1&&f->kind==MARVEL_FRONTEND_I32&&f->count==4)memcpy(q->box_dimensions,f->value.i,16);
   else if(j==2&&f->kind==MARVEL_FRONTEND_RGBA)memcpy(q->outline,f->value.color.rgba,4);
   else return false;
  }else if(q->type==MRM_NINE&&j<6){
   if(j<4&&f->kind==MARVEL_FRONTEND_U32){
    if(j==0)a->nine_source.bottom=f->value.u;
    if(j==1)a->nine_source.left=f->value.u;
    if(j==2)a->nine_source.right=f->value.u;
    if(j==3)a->nine_source.top=f->value.u;
   }else if(j==4&&f->kind==MARVEL_FRONTEND_I32&&f->count==4)memcpy(a->nine_source.size,f->value.i,16);
   else if(j==5&&f->kind==MARVEL_FRONTEND_FLAG)q->stretch_middle=a->nine_source.stretch_middle=f->value.flag;
   else return false;
  }else if(q->type==MRM_NINE&&j==6){
   if(f->kind!=MARVEL_FRONTEND_STRING||strcmp(f->name,"TexturePath")||!f->value.text.size)return false;
   q->texture_path=f->value.text;r->visit=MRMV_NINE_TEXTURE;
   if(!r->ops->load_nine(r->ops->ctx,r,q,f->value.text,&q->source_texture,&q->texture_identity,&a->nine,&a->nine_owner)||
      !q->source_texture||!q->texture_identity||!a->nine||!a->nine_owner||
      !r->ops->owns_nine(r->ops->ctx,r,q,f->value.text,q->source_texture,q->texture_identity,a->nine,a->nine_owner))return false;
   a->nine_source=(MarvelNinePatchSource){.bottom=q->fields[0].value.u,.left=q->fields[1].value.u,.right=q->fields[2].value.u,.top=q->fields[3].value.u,.stretch_middle=q->fields[5].value.flag};
   memcpy(a->nine_source.size,q->fields[4].value.i,sizeof a->nine_source.size);
  }else if(q->type==MRM_ANIM&&j==0){
   /* #15130 actual AnimationPath -> Animator.AnimationSetPath/Init then
      original ctor StartAnim.Source. Later serialized StartAnim
      replaces that constructor ID object, not the order reversed. */
   if(f->kind!=MARVEL_FRONTEND_STRING||strcmp(f->name,"AnimationPath")||!f->value.text.size)return false;
   q->animation_path=f->value.text;r->visit=MRMV_ANIMATION_PATH;
   const bool old_audio_off=p->animator.audioOff;p->animator.audioOff=true;
   if(!r->ops->load_anim(r->ops->ctx,r,q,f->value.text,&q->source_animation,&q->animation_identity,&p->animation)||!q->source_animation||!q->animation_identity||
      !p->animation.view||!r->ops->owns_anim(r->ops->ctx,r,q,f->value.text,q->source_animation,q->animation_identity,&p->animation))return false;
   p->animated=true;p->source_anim=f->value.text;
   animatorInit(&p->animator,p->animation.view);
   if(!r->presenter->presenter.ops->bind_animator(r->presenter->presenter.ops->ctx,&p->animation,&p->animator)||!animatorRequireMarvelClip(&p->animator,0))return false;
   p->animator.audioOff=true;animatorSetData(&p->animator,p->animation.view);p->animator.audioOff=old_audio_off;
   if(animatorMarvelMessageFault(&p->animator))return false;
   /* #16842 setter returns restoring old audio, then #15130 calls
      #16898 Init (visible, blink defaults, reversed false, audio true)
      and actual same Animator2dData.Init dictionary #16988. */
   r->visit=MRMV_ANIMATOR_INIT;p->animator.visible=true;p->animator.reversed=false;p->animator.audioOff=false;
   q->blink_type=q->blink_texture=0;q->blink_time=.1f;memset(q->blink_color,255,4);
   if(!r->ops->init_anim_data(r->ops->ctx,r,q,q->source_animation,q->animation_identity,&p->animation))return false;
   q->anim_data_initialized=true;q->ctor_start_anim.source=&p->animator;
  }else if(q->type==MRM_ANIM&&(j==1||j==5)){
   if(!value(r,n,t->first_field+j,q->values+j,f->source_reader[0],f->value.text,j==1?304:337,j==1?2836:2848))return false;
   if(j==1&&f->value.text.size)return false; /* actual supported default texture */
  }else if(q->type==MRM_ANIM&&j==3){p->scale=f->value.f[0];}
  else if(q->type==MRM_ANIM&&j==4){if(f->value.i[0])return false;}
  else if(q->type==MRM_ANIM&&j==6){memcpy(q->anim_color,f->value.color.rgba,4);memcpy(&p->color,q->anim_color,4);}
  else if(q->type==MRM_ANIM&&j==8){q->anim_hflip=p->flip=f->value.flag;}
  ++q->field_count;r->visit=0;
 }
 q->read_complete=true;return true;
}
static bool read_control(MarvelRecursiveMenuReader*r,size_t n){
 if(!live(r)||n>=r->tree->count||r->rows[n].typed)return false;
 MarvelRecursiveMenuRow*q=r->rows+n;q->typed=r->tree->typed->nodes+n;q->type=marvel_recursive_menu_type(q->typed->base.reader_name);
 /* Original ReadTypeReader is reached before concrete constructor.
    Refuse unsupported actual class at that constructor, not earlier
    type lookup or fabricated generic native class. */
 if(!event(r,MMRC_CONTROL_BEGIN,n,SIZE_MAX,r->tree->node+n,&q->reader)||!q->reader)return false;
 if(!q->type){r->blocked_ordinal=n;return false;}
 if(!class_ctor(r,q,n))return false;
 for(size_t j=0;j<q->child_capacity;j++){
  if(r->root->completed>=r->root->plan.count)return false;
  const MarvelMainMenuReadEvent*e=r->root->plan.events+r->root->completed;size_t child=e->node;
  if(e->kind!=MMRC_CONTROL_BEGIN||child>=r->tree->count||r->tree->typed->nodes[child].parent!=n||!read_control(r,child))return false;
  /* Original #1961 Children.Add ONLY after actual child EndRead. */
  q->children[q->child_count++]=r->rows+child;const MarvelOriginalBinaryReader*x=NULL;
  if(!event(r,MMRC_CHILD_ADD,child,SIZE_MAX,r->rows[child].control,&x)||x)return false;
 }
 r->current=q;r->visit=0;
 if(!base_read(r,q,n)||!derived_read(r,q,n))return false;
 /* #9724 EndRead actual original FindReadWriterForClassType,
    Write(false)/EndWrite using same real source class and current Scope1. */
 r->visit=MRMV_END_WRITE;
 unsigned before=r->root->disc->process->paris_object_scope;
 r->root->disc->process->paris_object_scope=q->saved_scope;
 if(!r->ops->owns_write_reader(r->ops->ctx,r,q,q->reader)||!marvel_recursive_menu_serialize(q))return false;
 r->root->disc->process->paris_object_scope=before;
 q->end_read=true;r->visit=0;
 const MarvelOriginalBinaryReader*x=NULL;
 if(!event(r,MMRC_CONTROL_END,n,SIZE_MAX,q->control,&x)||x!=q->reader)return false;
 r->controls->row[n].constructed=true;
 ++r->presenter->presenter.source_controls_constructed;++r->tree->source_constructed;++r->completed;
 return true;
}
bool marvel_recursive_menu_prepare(MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuOps*o,MarvelOriginalMainGameMenu*m,MarvelProductMenuControlRuntime*c,MarvelProductMenuPresenterOwner*p){
 if(!r||r->prepared||!o||!m||!c||!p||!c->prepared||!p->prepared||c->presenter!=p||c->tree!=m->menu_object||p->tree!=m->menu_object||
    !o->owns_root||!o->new_guid||!o->unlink||!o->load_nine||!o->owns_nine||!o->load_anim||!o->owns_anim||!o->init_anim_data||!o->owns_write_reader)return false;
 *r=(MarvelRecursiveMenuReader){.ops=o,.root=m,.controls=c,.presenter=p,.tree=m->menu_object,.blocked_ordinal=SIZE_MAX,.prepared=true};return live(r);
}
bool marvel_recursive_menu_run(MarvelRecursiveMenuReader*r,MarvelOriginalMainGameMenu*m,const MarvelNativeMenuArtOps*a){
 if(!live(r)||m!=r->root||r->running||r->completed||a!=&r->presenter->art||!r->tree->constructing_source||r->tree->live||r->tree->source_constructed||
    !marvel_frontend_presenter_ordered_begin(&r->presenter->presenter,r->tree,&r->presenter->presenter_ops))return false;
 r->running=true;
 for(size_t j=0;j<m->root_capacity;j++){
  if(m->completed>=m->plan.count){r->failed=true;return false;}
  const MarvelMainMenuReadEvent*e=m->plan.events+m->completed;size_t n=e->node;const MarvelOriginalBinaryReader*x=NULL;
  if(e->kind!=MMRC_CONTROL_BEGIN||n>=r->tree->count||r->tree->typed->nodes[n].parent!=SIZE_MAX||!read_control(r,n)||
    !event(r,MMRC_ROOT_ADD,n,SIZE_MAX,r->rows[n].control,&x)||x){r->failed=true;return false;}
 }
 if(m->completed!=m->plan.count||r->completed!=r->tree->count){r->failed=true;return false;}
 r->tree->constructing_source=false;r->tree->live=true;r->running=false;return true;
}
bool marvel_recursive_menu_owns_asset_visit(const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveMenuVisit v,MarvelCookedBytes key){
 if(!live(r)||!r->running||!q||r->current!=q||r->visit!=v||!q->base_read||q->read_complete||
    !q->control||q->control->ordinal>=r->tree->count||q!=r->rows+q->control->ordinal||q->control!=r->tree->node+q->control->ordinal||
    !key.data||!key.size)return false;
 if(v==MRMV_NINE_TEXTURE)return q->type==MRM_NINE&&q->field_count==6&&q->texture_path.data==key.data&&q->texture_path.size==key.size;
 if(v==MRMV_ANIMATION_PATH||v==MRMV_ANIMATOR_INIT)return q->type==MRM_ANIM&&q->field_count==0&&q->animation_path.data==key.data&&q->animation_path.size==key.size;
 return false;
}
bool marvel_recursive_menu_owns_completed(const MarvelRecursiveMenuReader*r,const MarvelOriginalMainGameMenu*m,const MarvelNativeMenuTree*t){
 return live(r)&&m==r->root&&t==r->tree&&!r->running&&t->live&&!t->constructing_source&&!t->source_initialized&&r->completed==t->count&&r->constructed==t->count&&
  r->root->completed==r->root->plan.count&&r->presenter->presenter.source_controls_constructed==t->count;
}
#endif
