#include "marvel_recursive_menu_reader.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include "marvel_stage01_product_boot_renderer.h"
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool eq(MarvelCookedBytes s,const char*x){return marvel_cooked_string_equals(s,x);}
MarvelRecursiveMenuType marvel_recursive_menu_type(MarvelCookedBytes t){
 return eq(t,T(GroupControl))?MRM_GROUP:eq(t,T(ColoredBoxControl))?MRM_BOX:eq(t,T(NinePatchControl))?MRM_NINE:eq(t,T(AnimatedObjectControl))?MRM_ANIM:eq(t,T(DialogControl))?MRM_DIALOG:eq(t,T(GameSelectionMenuControl))?MRM_SELECTION:0;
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
 case MARVEL_FRONTEND_ANIMATION:case MARVEL_FRONTEND_ANIMATION_TEXTURE:case MARVEL_FRONTEND_FONT:case MARVEL_FRONTEND_SOUND:
  return v->identity&&v->reader&&v->reader->source&&eq(v->tag,v->reader->source->name)&&eq(v->tag,f->kind==MARVEL_FRONTEND_ANIMATION?T(AnimationID):f->kind==MARVEL_FRONTEND_ANIMATION_TEXTURE?T(AnimationTextureID):f->kind==MARVEL_FRONTEND_FONT?T(FontID):T(SoundID))&&str(w,lit(v->reader->source->name))&&str(w,v->id);
 default:return false;
 }
}
/* Critical setter-backed fields are read back from their live source
   backing after real recursive construction, not copied from raw bytes.
   The remaining scalar property fields are themselves retained in the
   actual typed source row. An independent host snapshot uses fields. */
static bool write_retained_field(Writer*w,const MarvelRecursiveMenuRow*q,size_t i){
 MarvelFrontendField f=q->fields[i];
 if(q->constructed&&q->type==MRM_DIALOG){
  if(!q->dialog_inner_initialized||!q->dialog_cleared||!q->dialog_text_loc)return false;
  switch(i){
  case 2:f.value.f[0]=q->dialog_pad_y;break;
  case 3:f.value.f[0]=q->dialog_pad_size;break;
  case 4:memcpy(f.value.f,q->dialog_box,8);break;
  case 6:f.value.i[0]=q->dialog_case;break;
  case 9:memcpy(f.value.color.rgba,q->dialog_shade,4);break;
  case 12:f.value.flag=q->dialog_interactive;break;
  case 13:memcpy(f.value.f,q->dialog_line,8);break;
  case 18:memcpy(f.value.color.rgba,q->dialog_outline,4);break;
  case 20:f.value.flag=q->dialog_resize;break;
  case 21:f.value.text=q->dialog_loc_id;break;
  case 22:memcpy(f.value.color.rgba,q->dialog_text_color,4);break;
  case 24:memcpy(f.value.f,q->dialog_offset,8);break;
  case 27:f.value.f[0]=q->dialog_text_speed;break;
  default:break;
  }
 }else if(q->constructed&&q->type==MRM_SELECTION){
  if(!q->selection_default_loaded||!q->selection_authored_loaded||!q->select_source_data[1])return false;
  switch(i){
  case 2:memcpy(f.value.f,q->select_arrow_offset,8);break;
  case 3:f.value.flag=q->select_loop;break;
  case 6:f.value.text=q->select_source_path[1];break;
  case 8:memcpy(f.value.color.rgba,q->select_cursor_color,4);break;
  case 9:f.value.flag=q->select_draw_over;break;
  case 11:memcpy(f.value.f,q->select_cursor_offset,8);break;
  case 17:memcpy(f.value.color.rgba,q->select_off_color,4);break;
  case 18:memcpy(f.value.f,q->select_off_offset,8);break;
  case 19:memcpy(f.value.f,q->select_offset,8);break;
  case 20:f.value.flag=q->select_play_confirm;break;
  case 28:f.value.flag=q->select_show;break;
  case 30:case 31:case 32:case 33:f.value.i[0]=q->select_padding[i-30];break;
  default:break;
  }
 }
 return write_value(w,&f,q->values+i);
}
static bool write_object(Writer*w,const MarvelRecursiveMenuRow*r,bool tag,unsigned depth){
 if(!r||!r->typed||!r->reader||!r->reader->source||!eq(r->typed->base.reader_name,r->reader->source->name)||!r->base_read||!r->read_complete||!r->priority.identity||!r->prop_count||depth>32||r->child_count!=r->typed->child_count||
    r->field_count!=r->typed->field_count||r->field_count>34)return false;
 /* #10516 Write(false) suppresses only this outer type string; #9725
    BeginWrite always writes a length placeholder, #9726 EndWrite
    backpatches the exact length. Child Save writes tag then its body. */
 if(tag&&!str(w,lit(r->reader->source->name)))return false;size_t start=w->at;
 if(!wr_u32(w,0)||!write_properties(w,r)||!wr_u32(w,(uint32_t)r->child_count))return false;
 for(size_t i=0;i<r->child_count;i++)if(!r->children[i]||!r->children[i]->end_read||!write_object(w,r->children[i],true,depth+1))return false;
 if(!guid(w,r->id)||!str(w,r->name)||!f32(w,r->position[0])||!f32(w,r->position[1])||!f32(w,r->position[2])||
    !r->priority.reader||!r->priority.reader->source||!eq(r->priority.tag,r->priority.reader->source->name)||!str(w,lit(r->priority.reader->source->name))||!str(w,r->priority.id)||!flag(w,r->start_active))return false;
 for(size_t k=0;k<r->field_count;k++)if(!write_retained_field(w,r,k))return false;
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
  const MarvelRecursiveMenuValue*v=e->field==SIZE_MAX?&q->priority:(e->field>=q->typed->first_field&&e->field-q->typed->first_field<34?q->values+e->field-q->typed->first_field:NULL);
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
/* Original early Dialogs have empty Text; actual Main row34 LegalLines
   uses real LocID/FontID and the ordinary source Dialog.Play branch.
   No private source string or font is synthesized. */
static bool dialog_width(MarvelRecursiveMenuRow*q,MarvelProductMenuDialogOwner*d){
 float w=q->dialog_box[0]-q->dialog_offset[0]*2.f;
 float h=q->dialog_box[1]-q->dialog_offset[1]*2.f,dy=q->dialog_line[1];
 if(!isfinite(w)||!isfinite(h)||!isfinite(dy))return false;
 d->text_width=w;d->lines_per_box=1.f;
 if(dy>0.f){float n=h/dy;if(!isfinite(n)||(double)n>INT_MAX||(double)n<INT_MIN)return false;d->lines_per_box=(float)(int)n;}
 /* Original #18167 tail updates CurrentLine before the following
    DialogControl.ResetText if actual prior Play is waiting. */
 if(!d->done&&d->wait_for_next){int rows=(int)d->lines_per_box;d->current_line=(rows<(int)d->plan.count?rows:(int)d->plan.count)-1;}
 return true;
}
static bool bytes_same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool legal_source(const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q){
 if(!r||!q||!r->tree||!r->tree->typed)return false;
 return eq(r->tree->typed->key,"Menu\\Project\\MainMenu")&&q->control&&q->control->ordinal==34&&
  eq(q->name,"LegalLines")&&eq(q->dialog_loc_id,"mnuTitleLegal")&&q->dialog_text_loc;
}
static bool read_loc(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelRecursiveDialogVisit v,const MarvelOriginalLocOwner**out){
 MarvelProductFrontendContentOwner*f=r->controls->globals->frontend;
 if(!f||!out||*out||!r->ops->read_dialog_loc_singleton)return false;
 q->dialog_source_visit=v;
 if(!marvel_recursive_menu_owns_dialog_source_visit(r,q,v)||!r->ops->read_dialog_loc_singleton(r->ops->ctx,r,q,v,out)||
    *out!=&f->loc||!marvel_product_frontend_loc_owns(f,f->loc_receipt))return false;
 q->dialog_source_visit=0;return true;
}
static bool legal_text(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes*out){
 /* #11576 LocID caches a source global ordinal, not the selected text.
    First lookup calls original Loc.Singleton, GetStringIndex, stores
    cached index. Every actual GetString(int) separately gets same Loc
    singleton and reads the current genuine selected language row. */
 const MarvelOriginalLocOwner*loc=NULL;
 if(q->dialog_loc_index==-1){
  if(!read_loc(r,q,MRDV_LOC_INDEX,&loc))return false;
  q->dialog_loc_index=marvel_original_loc_index(loc,q->dialog_loc_id);
  ++q->dialog_loc_lookups;
 }
 /* Actual authored id has a genuine row in all original tables. A
    missing id is outside this named source leaf; no invented text. */
 if(q->dialog_loc_index<0)return false;
 loc=NULL;
 if(!read_loc(r,q,MRDV_LOC_VALUE,&loc)||loc->selected<0||loc->selected>=MARVEL_ORIGINAL_LANGUAGE_COUNT)return false;
 const MarvelOriginalLocLanguage*t=loc->languages+loc->selected;
 if((size_t)q->dialog_loc_index>=t->count||!bytes_same(t->rows[q->dialog_loc_index].id,q->dialog_loc_id))return false;
 *out=t->rows[q->dialog_loc_index].value;q->dialog_loc_selection_serial=loc->selection_serial;++q->dialog_loc_reads;
 return out->data&&out->size;
}
static bool read_renderer(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelRecursiveDialogVisit v){
 MarvelProductGlobalServices*g=r->controls->globals;MarvelProductFrontendContentOwner*f=g->frontend;
 const MarvelProductBootRenderer*renderer=NULL;const MarvelNativeFontManager*fonts=NULL;
 if(!f||!r->ops->read_dialog_renderer_singleton)return false;
 q->dialog_source_visit=v;
 if(!marvel_recursive_menu_owns_dialog_source_visit(r,q,v)||
    !r->ops->read_dialog_renderer_singleton(r->ops->ctx,r,q,v,&renderer,&fonts)||
    !renderer||renderer!=r->root->disc->process->source_pixel_renderer||renderer->services!=g||
    !renderer->prepared||!renderer->prefix_ready||!renderer->tail_ready||renderer->failed||
    fonts!=&f->fonts.manager||!marvel_product_frontend_fonts_owns(f,f->font_receipt)||
    (q->dialog_renderer&&(q->dialog_renderer!=renderer||q->dialog_fonts!=fonts)))return false;
 q->dialog_renderer=renderer;q->dialog_fonts=fonts;++q->dialog_renderer_reads;
 q->dialog_source_visit=0;return true;
}
static bool legal_font(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelNativePagedFont**out){
 /* #16194 empty FontID returns index0 without caching or Renderer
    singleton calls. New nonempty ID caches exactly once after its two
    genuine Renderer.Singleton reads. Do not repeat lookup from raw key
    at every character: original ID object owns the cached ordinal. */
 if(!out||!q->dialog_fonts||!q->dialog_font_current_identity)return false;
 int32_t index=0;
 if(q->dialog_font_name.size){
  if(q->dialog_font_index==-1){
   if(!read_renderer(r,q,MRDV_RENDER_FONT_EXISTS)||!read_renderer(r,q,MRDV_RENDER_FONT_GET))return false;
   size_t found=marvel_native_font_manager_index(q->dialog_fonts,q->dialog_font_name);
   if(found>INT32_MAX)return false;
   q->dialog_font_index=(int32_t)found;++q->dialog_font_lookups;
  }
  index=q->dialog_font_index;
 }
 if(index<0||(size_t)index>=q->dialog_fonts->prepared_count||!q->dialog_fonts->fonts)return false;
 *out=q->dialog_fonts->fonts+index;
 return marvel_native_paged_font_live(*out)&&(*out)->font_index==(size_t)index;
}
static bool legal_measure(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelNativeDialogOrdinary*plan,MarvelCookedBytes b,bool baseline,MarvelNativeFontLineMeasure*out){
 /* #15596 gets the actual ButtonRender.CurrentController per source
    MeasureString, even empty string. FontManager #16153 returns zero
    for empty after those actual source getter visits. */
 MarvelNativePagedFont*font=NULL;uint64_t ctl=0;
 if(!legal_font(r,q,&font)||(plan->font&&plan->font!=font)||!r->ops->read_dialog_button_controller)return false;
 q->dialog_lines.count=plan->count;
 while(q->dialog_lines.capacity<plan->count)q->dialog_lines.capacity=q->dialog_lines.capacity?q->dialog_lines.capacity*2:4;
 q->dialog_source_visit=MRDV_BUTTON_MEASURE;
 const MarvelProductMenuDialogOwner*d=r->controls->row[q->control->ordinal].dialog;
 if(!d||!marvel_recursive_menu_owns_dialog_source_visit(r,q,MRDV_BUTTON_MEASURE)||
    !r->ops->read_dialog_button_controller(r->ops->ctx,r,q,q->dialog_renderer,&ctl)||ctl!=d->actual_controller||ctl!=q->dialog_play_controller||!ctl)return false;
 plan->font=font;++q->dialog_source_measures;q->dialog_source_visit=0;
 if(!b.size){*out=(MarvelNativeFontLineMeasure){0};return true;}
 return marvel_native_font_measure_line(font,b,false,baseline,out);
}
static bool source_measure(void*ctx,MarvelNativeDialogOrdinary*plan,MarvelCookedBytes b,MarvelNativeFontLineMeasure*out){
 MarvelRecursiveMenuReader*r=ctx;return r&&r->current&&legal_measure(r,r->current,plan,b,false,out);
}
static bool source_line(const MarvelNativeDialogOrdinary*p,size_t i,MarvelCookedBytes*out){
 if(!p||!p->ready||i>=p->count||!out)return false;
 const MarvelNativeDialogLine*l=p->lines+i;
 if(!p->text||l->offset>p->used||l->size>p->used-l->offset)return false;
 *out=(MarvelCookedBytes){p->text+l->offset,l->size};return true;
}
static bool legal_positions(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelProductMenuDialogOwner*d,MarvelRecursiveDialogVisit v){
 /* Actual #18179 source StartPosition/EndPosition with source
    Renderer.Singleton and each actual FontID/MeasureString baseline
    query. Use retained source line count, no dataset-size guess. */
 if(!read_renderer(r,q,v)||!d->plan.ready||!isfinite(d->lines_per_box)||
    d->lines_per_box<1.f||(double)d->lines_per_box>INT32_MAX||d->current_block!=0)return false;
 MarvelNativeDialogOrdinary*p=&d->plan;const int rows=(int)d->lines_per_box;
 for(unsigned j=0;j<2;j++)q->dialog_render_start[j]=q->dialog_position[j]+q->dialog_global_offset[j]+q->dialog_offset[j];
 if(q->dialog_center_vertical){
  int visible=p->count<(size_t)rows?(int)p->count:rows;
  float adjust=q->dialog_box[1]*.5f-q->dialog_line[1]*visible*.5f;
  if(!isfinite(adjust)||(double)adjust>INT32_MAX||(double)adjust<INT32_MIN)return false;
  q->dialog_render_start[1]+=(float)(int)adjust;
  if(p->count){
   MarvelCookedBytes b={0};MarvelNativeFontLineMeasure m;
   if(!source_line(p,0,&b)||!legal_measure(r,q,p,b,true,&m))return false;
   q->dialog_render_start[1]-=m.height;
  }
 }
 q->dialog_render_end[0]=q->dialog_render_start[0]+q->dialog_box[0];q->dialog_render_end[1]=q->dialog_render_start[1];
 for(size_t i=0;i<p->count;i++){
  MarvelCookedBytes b={0};MarvelNativeFontLineMeasure m;
  if(!source_line(p,i,&b)||!legal_measure(r,q,p,b,true,&m))return false;
  if(i+1==p->count)q->dialog_render_end[1]+=m.height;
  else{
   float dy=q->dialog_line[1],pad=m.height+2.f;
   if(q->dialog_auto_pad&&pad>=dy)dy+=pad;
   q->dialog_render_end[0]+=q->dialog_line[0];q->dialog_render_end[1]+=dy;
  }
 }
 ++q->dialog_render_updates;return true;
}
static bool legal_play(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelProductMenuDialogOwner*d){
 MarvelCookedBytes text={0};
 if(!legal_source(r,q)||!legal_text(r,q,&text)||!d->clear_on_done||!q->dialog_inner_initialized)return false;
 /* #18169 Play first resets timer, cursor, done/choice/callback/current
    block/letter/line/controller and wait flags, then ParseText. */
 q->dialog_wait_duration=0;q->dialog_auto_advance=NULL;q->dialog_cursor_position[0]=q->dialog_cursor_position[1]=0;
 q->dialog_choice_list=q->dialog_callback=NULL;
 q->dialog_delay_letter=q->dialog_text_speed;q->dialog_will_have_more=false;
 d->played=true;d->done=false;d->wait_for_next=false;d->early_empty=false;
 d->current_line=d->current_letter=d->current_block=0;q->dialog_play_controller=d->actual_controller;
 if(!read_renderer(r,q,MRDV_RENDER_PARSE)||!q->dialog_fonts->prepared_count||!d->ops->set_actual_button_render_controller)return false;
 /* Actual legal Main is after the complete global original FontManager
    8+Debug. Never pretend FontCount zero to skip ParseText. */
 q->dialog_source_visit=MRDV_BUTTON_SET;
 if(!marvel_recursive_menu_owns_dialog_source_visit(r,q,MRDV_BUTTON_SET)||!d->ops->set_actual_button_render_controller(d->ops->ctx,d->actual_controller))return false;
 q->dialog_source_visit=0;
 /* Source #18171 clears its existing ordered List and end-line color
    dictionary only after actual FontCount and controller setter. */
 marvel_native_dialog_ordinary_release(&d->plan);
 q->dialog_lines.rows=d->plan.lines;q->dialog_lines.count=0;q->dialog_end_colors.count=0;
 if(!marvel_native_dialog_ordinary_parse_bound(&d->plan,text,d->text_width,(unsigned)q->dialog_case,r,source_measure)||!d->plan.ready||!d->plan.count)return false;
 q->dialog_lines.count=d->plan.count;
 while(q->dialog_lines.capacity<d->plan.count)q->dialog_lines.capacity=q->dialog_lines.capacity?q->dialog_lines.capacity*2:4;
 /* Actual ordinary source legal lines have no special color markup.
    EndLineColor returns null (propagate previous null) into the same
    retained dictionary. No invented tint or line. */
 if(q->dialog_end_colors.capacity<d->plan.count){
  size_t cap=d->plan.count;void*colors=realloc(q->dialog_end_colors.rows,cap*sizeof(MarvelRecursiveDialogLineColor));if(!colors)return false;
  q->dialog_end_colors.rows=colors;q->dialog_end_colors.capacity=cap;
 }
 MarvelRecursiveDialogLineColor*colors=q->dialog_end_colors.rows;
 for(size_t i=0;i<d->plan.count;i++)colors[i]=(MarvelRecursiveDialogLineColor){.key=i};
 q->dialog_end_colors.count=d->plan.count;
 free(d->text);d->text=malloc(text.size+1);if(!d->text)return false;
 memcpy(d->text,text.data,text.size);d->text[text.size]=0;d->text_size=text.size;
 if(!legal_positions(r,q,d,MRDV_RENDER_PLAY_POS))return false;
 /* #18176 GoToEndOfBlock: clearOnDone true still waits for the next
    action, never marks a user accepted/completed. Actual MoreArrow
    has no AnimationData, source CurrentAnimationID=0 setter returns
    without native animation; still store actual arrow position. */
 int rows=(int)d->lines_per_box,visible=d->plan.count<(size_t)rows?(int)d->plan.count:rows;
 d->current_line=visible-1;d->wait_for_next=true;
 q->dialog_arrow_position[0]=q->dialog_arrow_pos[0]+q->dialog_global_offset[0];
 q->dialog_arrow_position[1]=q->dialog_arrow_pos[1]+q->dialog_global_offset[1];
 if(q->dialog_more_arrow.set||!legal_positions(r,q,d,MRDV_RENDER_END_POS))return false;
 ++q->dialog_source_plays;return true;
}
static bool dialog_reset(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelProductMenuDialogOwner*d){
 /* #14726 exact EditorMode getter, then DefaultController, actual
    PlayerManager getter(s), then Dlg.Stop #18172 or actual Play, then UpdateParentSize
    #14728. Empty branch does not query or parse font or play sound. */
 bool editor=true;r->visit=MRMV_DIALOG_RESET;q->dialog_reset_phase=1;
 if(!marvel_recursive_menu_owns_dialog_visit(r,q,1)||!r->ops->read_dialog_editor||!r->ops->read_dialog_editor(r->ops->ctx,r,q,&editor)||editor)return false;
 q->dialog_reset_phase=2;uint64_t ctl=0;
 if(!d->controller||!d->globals||!d->ops||!marvel_product_menu_default_get(d->controller,d->globals,&ctl)||!ctl||
    !marvel_product_global_services_player_singleton(d->globals))return false;
 MarvelSourcePlayerManager*m=&d->globals->data->players;
 if(m->count){
  if(!marvel_product_global_services_player_singleton(d->globals)||!m->rows[0].live)return false;
  if(m->rows[0].controller){
   ctl=m->rows[0].controller;
   if(!d->ops->read_actual_button_family||!d->ops->read_actual_button_family(d->ops->ctx,ctl,&d->controller_type,&d->button_family,&d->dual_stick))return false;
  }
 }
 d->actual_controller=ctl;
 if(q->dialog_loc_id.size){
  if(!legal_play(r,q,d))return false;
 }else{
  /* Actual ctor _dialog empty and callback null. Stop clears actual
     source list and stores done; no synthetic loaded text or Play. */
  if(!d->clear_on_done||d->plan.ready||d->text||d->text_size||d->played)return false;
  d->done=true;q->dialog_cleared=true;
 }
 if(q->dialog_resize){
  editor=true;q->dialog_reset_phase=3;
  if(!marvel_recursive_menu_owns_dialog_visit(r,q,3)||!r->ops->read_dialog_editor(r->ops->ctx,r,q,&editor)||editor)return false;
  q->dialog_reset_phase=4;
  if(!marvel_recursive_menu_owns_dialog_visit(r,q,4)||!r->ops->owns_dialog_parent_query||!r->ops->owns_dialog_parent_query(r->ops->ctx,r,q))return false;
 }
 ++d->constructor_reset_visits;q->dialog_reset_phase=0;r->visit=0;return true;
}
static bool dialog_before_base(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelProductMenuControlRuntimeRow*a){
 /* #14661 LocID then Dialog #18092, whose actual nested mutable
    objects are distinct. Native existing DialogOwner is the same one
    later used by normal MenuControl.Init, not a second shadow owner. */
 if(a->dialog||!r->controls->dialog_ops||!r->controls->default_controller||!r->controls->globals||r->controls->globals!=r->root->disc->globals||
    !next_id(r,&q->dialog_loc)||!next_id(r,&q->dialog_identity))return false;
 a->dialog=calloc(1,sizeof *a->dialog);if(!a->dialog)return false;
 MarvelProductMenuDialogOwner*d=a->dialog;
 *d=(MarvelProductMenuDialogOwner){.ops=r->controls->dialog_ops,.controller=r->controls->default_controller,.globals=r->controls->globals,.node=q->control,.controller_type=11,.clear_on_done=true,.done=true};
 if(!next_id(r,&q->dialog_arrow))return false;
 q->dialog_more_arrow=(Animator){.visible=true,.playSpeed=1.f,.marvelLoopingSound=-1};
 if(!next_id(r,&q->dialog_lines.identity)||!next_id(r,&q->dialog_end_colors.identity))return false;
 q->dialog_inner_initialized=true;
 if(!next_id(r,&q->dialog_choices.identity)||!next_id(r,&q->dialog_sound)||!next_id(r,&q->dialog_font))return false;
 q->dialog_font_current_identity=q->dialog_font;q->dialog_loc_index=q->dialog_font_index=-1;
 q->dialog_loc_id=lit("");q->dialog_font_name=lit("");q->dialog_pad_y=11.f;q->dialog_pad_size=24.f;q->dialog_text_speed=.015f;
 memset(q->dialog_text_color,255,4);q->dialog_shade[3]=255;
 q->dialog_line[1]=16.f;q->dialog_interactive=true;q->dialog_case=0;return true;
}
static bool selection_before_base(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelProductMenuControlRuntimeRow*a){
 /* Game.exe #2199 derived padding (16,16,6,6), then ParisEngine
    #15327 four actual Animator2d, lists and distinct ID objects. */
 if(a->selection||!r->controls->selection_ops||!r->controls->globals||r->controls->globals!=r->root->disc->globals||!r->controls->globals->frontend)return false;
 a->selection=calloc(1,sizeof *a->selection);if(!a->selection)return false;
 MarvelProductMenuSelectionOwner*d=a->selection;
 *d=(MarvelProductMenuSelectionOwner){.ops=r->controls->selection_ops,.content=r->controls->globals->frontend,.tree=r->tree,.control=q->control};
 q->select_padding[0]=q->select_padding[3]=6;q->select_padding[1]=q->select_padding[2]=16;
 for(unsigned j=0;j<4;j++){
  if(!next_id(r,q->select_animators+j))return false;
  d->anim[j].animator=(Animator){.visible=true,.playSpeed=1.f,.marvelLoopingSound=-1};d->anim[j].path=lit("");d->anim[j].id=lit("");
 }
 if(!next_id(r,&q->select_temp_items.identity)||!next_id(r,&q->select_items.identity))return false;
 q->select_offset_list=q->select_ready=true;
 if(!next_id(r,q->select_ids)||!next_id(r,q->select_ids+1))return false;
 q->select_draw_over=true;
 if(!next_id(r,q->select_ids+2)||!next_id(r,q->select_ids+3))return false;
 q->select_show=q->select_loop=true;
 memset(q->select_cursor_color,255,4);memset(q->select_off_color,255,4);
 q->select_offset[1]=16.f;q->select_cursor_offset[0]=q->select_off_offset[0]=-13.f;
 q->select_cursor_offset[1]=q->select_off_offset[1]=-8.f;q->select_arrow_offset[0]=70.f;q->select_arrow_offset[1]=-5.f;
 if(!next_id(r,&q->select_move)||!next_id(r,&q->select_confirm))return false;q->select_play_confirm=true;return true;
}
static bool selection_cursor_load(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelProductMenuSelectionOwner*d,MarvelCookedBytes key,unsigned visit){
 /* Original #16842 keeps same Animator, suspends audio, changes path,
    loads actual typed Animator2dData and plain textures, SetAnimationData,
    then restores audio. The former native view is released only after
    replacement. Actual typed cache object itself remains manager-owned. */
 if(visit>1||!key.data||!key.size||q->select_source_data[visit])return false;
 MarvelProductSelectionAnimator*a=d->anim;MarvelFrontendAnimLease lease={0};bool old_audio=a->animator.audioOff;
 a->animator.audioOff=true;a->path=key;q->select_source_path[visit]=key;
 r->visit=visit?MRMV_SELECTION_CURSOR:MRMV_SELECTION_DEFAULT;
 if(!r->ops->load_anim(r->ops->ctx,r,q,key,q->select_source_data+visit,q->select_source_identity+visit,&lease)||
    !q->select_source_data[visit]||!q->select_source_identity[visit]||!lease.view||
    !r->ops->owns_anim(r->ops->ctx,r,q,key,q->select_source_data[visit],q->select_source_identity[visit],&lease)||
    !marvel_product_frontend_anim_owns(d->content,key,&lease))return false;
 if(visit&&(!a->lease.view||q->select_source_data[0]==q->select_source_data[1]||q->select_source_identity[0]==q->select_source_identity[1]))return false;
 MarvelFrontendAnimLease previous=a->lease;
 if(!previous.view)animatorInit(&a->animator,lease.view);else a->animator.set=lease.view;
 const AnimMarvelMessageOps*m=d->ops->animator_messages?d->ops->animator_messages(d->ops->ctx,d->control,&lease,&a->animator):NULL;
 if(!m||!animatorBindMarvelMessages(&a->animator,m)||!animatorRequireMarvelClip(&a->animator,0))return false;
 a->animator.audioOff=true;animatorSetData(&a->animator,lease.view);a->animator.audioOff=old_audio;
 if(animatorMarvelMessageFault(&a->animator))return false;
 a->lease=lease;
 if(previous.view&&!marvel_product_frontend_anim_release(d->content,&previous))return false;
 if(visit)q->selection_authored_loaded=true;else q->selection_default_loaded=true;
 r->visit=0;return true;
}
static bool selection_default(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelProductMenuSelectionOwner*d){
 MarvelCookedBytes key={0},actual={0},raw={0};r->visit=MRMV_SELECTION_ENGINE;
 /* Distinct actual EngineSettings.Singleton getter before source #16842. */
 if(!marvel_recursive_menu_owns_default_cursor_getter(r,q)||!r->ops->read_default_cursor||!r->ops->read_default_cursor(r->ops->ctx,r,q,&key)||
    !marvel_cooked_boot_engine_cursor(r->controls->globals->engine,&actual,&raw)||!actual.size||
    key.size!=actual.size||!key.data||memcmp(key.data,actual.data,key.size)||
    !selection_cursor_load(r,q,d,key,0))return false;
 d->anim[0].align_screen=true;d->anim[0].animator.visible=false;d->anim[1].animator.visible=false;
 return true;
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
 if(q->type==MRM_DIALOG&&!dialog_before_base(r,q,native))return false;
 if(q->type==MRM_SELECTION&&!selection_before_base(r,q,native))return false;
 if(!base_ctor(r,q))return false;
 if(q->type==MRM_DIALOG){
  q->dialog_box[0]=208.f;q->dialog_box[1]=48.f;
  if(!dialog_width(q,native->dialog)||!dialog_reset(r,q,native->dialog))return false;
 }
 if(q->type==MRM_SELECTION&&!selection_default(r,q,native->selection))return false;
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
 if(q->type==MRM_DIALOG){q->dialog_position[0]=c->x;q->dialog_position[1]=c->y;}
 if(!value(r,n,SIZE_MAX,&q->priority,t->priority_reader,t->base.render_priority,289,2955))return false;
 q->start_active=t->base.starts_active;q->base_read=true;return true;
}
static bool derived_read(MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,size_t n){
 const MarvelFrontendNode*t=q->typed;const MarvelFrontendMenu*m=r->tree->typed;MarvelFrontendPresentedControl*p=r->presenter->presenter.nodes+n;
 MarvelProductMenuControlRuntimeRow*a=r->controls->row+n;
 const size_t expected=q->type==MRM_GROUP?0:q->type==MRM_BOX?3:q->type==MRM_NINE?7:q->type==MRM_ANIM?9:q->type==MRM_DIALOG?28:34;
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
  else if(q->type==MRM_DIALOG){
   MarvelProductMenuDialogOwner*d=a->dialog;bool reset=false;
   if(!d||d->source_constructed||!d->clear_on_done||d->constructor_reset_visits>7)return false;
   switch(j){
   case 1:q->dialog_auto_pad=f->value.flag;break;
   case 2:q->dialog_pad_y=f->value.f[0];break;
   case 3:q->dialog_pad_size=f->value.f[0];break;
   case 4: if(f->kind!=MARVEL_FRONTEND_F32||f->count!=2)return false;memcpy(q->dialog_box,f->value.f,8);if(!dialog_width(q,d))return false;reset=true;break;
   case 5:case 15:case 19: if(f->kind!=MARVEL_FRONTEND_STRING||f->value.text.size)return false;if(j==19)reset=true;break;
   case 6:q->dialog_case=f->value.i[0];break;
   case 8:q->dialog_center_vertical=f->value.flag;break;
   case 9:memcpy(q->dialog_shade,f->value.color.rgba,4);break;
   case 12:q->dialog_interactive=f->value.flag;break;
   case 13: if(f->kind!=MARVEL_FRONTEND_F32||f->count!=2)return false;memcpy(q->dialog_line,f->value.f,8);reset=true;break;
   case 16:memcpy(q->dialog_arrow_pos,f->value.f,8);break;
   case 17:memcpy(q->dialog_global_offset,f->value.f,8);break;
   case 18:memcpy(q->dialog_outline,f->value.color.rgba,4);break;
   case 20: if(f->kind!=MARVEL_FRONTEND_FLAG)return false;q->dialog_resize=f->value.flag;break;
   case 21: if(f->kind!=MARVEL_FRONTEND_STRING||!next_id(r,&q->dialog_text_loc))return false;
    q->dialog_loc_id=f->value.text;q->dialog_loc_index=-1;
    if(q->dialog_loc_id.size&&!legal_source(r,q))return false;reset=true;break;
   case 22:memcpy(q->dialog_text_color,f->value.color.rgba,4);break;
   case 23: if(f->kind!=MARVEL_FRONTEND_FONT||!value(r,n,t->first_field+j,q->values+j,f->source_reader[0],f->value.text,344,2763))return false;
    q->dialog_font_name=f->value.text;q->dialog_font_current_identity=q->values[j].identity;q->dialog_font_index=-1;reset=true;break;
   case 24: if(f->kind!=MARVEL_FRONTEND_F32||f->count!=2)return false;memcpy(q->dialog_offset,f->value.f,8);if(!dialog_width(q,d))return false;reset=true;break;
   case 25: if(f->kind!=MARVEL_FRONTEND_SOUND||f->value.text.size||!value(r,n,t->first_field+j,q->values+j,f->source_reader[0],f->value.text,212,3103))return false;break;
   case 27:q->dialog_text_speed=f->value.f[0];break;
   default: break; /* exact scalar property source field retained */
   }
   if(reset&&!dialog_reset(r,q,d))return false;
  }else if(q->type==MRM_SELECTION){
   MarvelProductMenuSelectionOwner*d=a->selection;
   if(!d||d->constructed||!q->selection_default_loaded||!q->base_read||q->child_count!=q->child_capacity)return false;
   switch(j){
   case 2:memcpy(q->select_arrow_offset,f->value.f,8);break;
   case 3:q->select_loop=f->value.flag;break;
   case 5:case 14:if(f->kind!=MARVEL_FRONTEND_SOUND||!value(r,n,t->first_field+j,q->values+j,f->source_reader[0],f->value.text,212,3103))return false;break;
   case 6:if(f->kind!=MARVEL_FRONTEND_STRING||!selection_cursor_load(r,q,d,f->value.text,1))return false;d->anim[0].animator.visible=true;break;
   case 7:case 16:case 24:case 27:{unsigned k=j==7?0:j==16?1:j==24?3:2;
    if(f->kind!=MARVEL_FRONTEND_ANIMATION||!value(r,n,t->first_field+j,q->values+j,f->source_reader[0],f->value.text,304,2836))return false;
    d->anim[k].id=f->value.text;break;}
   case 8:memcpy(q->select_cursor_color,f->value.color.rgba,4);break;
   case 9:q->select_draw_over=f->value.flag;break;
   case 11:memcpy(q->select_cursor_offset,f->value.f,8);break;
   case 15:case 22: /* #16842 empty path stores it but leaves old data.
        Here actual other animator data is null, no typed cache read. */
    if(f->kind!=MARVEL_FRONTEND_STRING||f->value.text.size)return false;
    if(j==15){if(d->anim[1].lease.view||d->anim[1].animator.set)return false;d->anim[1].path=f->value.text;d->anim[1].animator.visible=false;}
    else{for(unsigned k=2;k<4;k++){if(d->anim[k].lease.view||d->anim[k].animator.set)return false;d->anim[k].path=f->value.text;}}
    break;
   case 17:memcpy(q->select_off_color,f->value.color.rgba,4);break;
   case 18:memcpy(q->select_off_offset,f->value.f,8);break;
   case 19:memcpy(q->select_offset,f->value.f,8);break;
   case 20:q->select_play_confirm=f->value.flag;break;
   case 23:case 25:if(f->kind!=MARVEL_FRONTEND_STRING||f->value.text.size)return false;break;
   case 28:q->select_show=f->value.flag;break;
   case 30:case 31:case 32:case 33:q->select_padding[j-30]=f->value.i[0];break;
   default:break;
   }
  }
  ++q->field_count;r->visit=0;
 }
 if(q->type==MRM_DIALOG){
  if(a->dialog->constructor_reset_visits!=7)return false;
  if(q->dialog_loc_id.size&&(!q->dialog_source_plays||q->dialog_source_plays!=3||q->dialog_loc_lookups!=1||q->dialog_loc_reads!=3||q->dialog_font_lookups!=1||q->dialog_renderer_reads!=11||q->dialog_render_updates!=6))return false;
  a->dialog->source_constructed=true;
 }
 if(q->type==MRM_SELECTION){if(!q->selection_authored_loaded)return false;a->selection->constructed=true;}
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
 if(r->presenter->constructed[n])return false;
 r->controls->row[n].constructed=true;r->presenter->constructed[n]=true;
 ++r->presenter->presenter.source_controls_constructed;++r->tree->source_constructed;++r->completed;
 return true;
}
bool marvel_recursive_menu_prepare(MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuOps*o,MarvelOriginalMainGameMenu*m,MarvelProductMenuControlRuntime*c,MarvelProductMenuPresenterOwner*p){
 if(!r||r->prepared||!o||!m||!c||!p||!c->prepared||!p->prepared||c->presenter!=p||c->tree!=m->menu_object||p->tree!=m->menu_object||
    !o->owns_root||!o->new_guid||!o->unlink||!o->load_nine||!o->owns_nine||!o->load_anim||!o->owns_anim||!o->init_anim_data||!o->owns_write_reader)return false;
 /* Large exact retained class rows belong to the caller-owned root.
    Avoid an extra whole-reader temporary on the native worker stack. */
 memset(r,0,sizeof *r);r->ops=o;r->root=m;r->controls=c;r->presenter=p;r->tree=m->menu_object;
 r->blocked_ordinal=SIZE_MAX;r->prepared=true;return live(r);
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
bool marvel_recursive_menu_owns_dialog_visit(const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,unsigned phase){
 if(!live(r)||!r->running||!q||r->current!=q||r->visit!=MRMV_DIALOG_RESET||q->type!=MRM_DIALOG||
    phase!=q->dialog_reset_phase||phase<1||phase>4||q->read_complete||!q->control||q->control->ordinal>=r->tree->count||
    q!=r->rows+q->control->ordinal||q->control!=r->tree->node+q->control->ordinal||
    !q->dialog_identity||r->controls->globals!=r->root->disc->globals)return false;
 const MarvelProductMenuDialogOwner*d=r->controls->row[q->control->ordinal].dialog;
 if(!d||d->source_constructed||d->node!=q->control||!d->clear_on_done||(phase>2&&!q->dialog_resize))return false;
 static const unsigned fields[7]={0,4,13,19,21,23,24};
 const unsigned n=d->constructor_reset_visits;
 return n<7&&q->field_count==fields[n]&&(n==0?!q->constructed&&!q->base_read:q->constructed&&q->base_read&&q->child_count==q->child_capacity);
}
bool marvel_recursive_menu_owns_dialog_source_visit(const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveDialogVisit v){
 if(!marvel_recursive_menu_owns_dialog_visit(r,q,2)||!legal_source(r,q)||q->dialog_source_visit!=v||
    (q->field_count!=21&&q->field_count!=23&&q->field_count!=24))return false;
 switch(v){
 case MRDV_LOC_INDEX:return q->dialog_loc_index==-1;
 case MRDV_LOC_VALUE:return q->dialog_loc_index>=0;
 case MRDV_RENDER_PARSE:return true;
 case MRDV_RENDER_FONT_EXISTS:case MRDV_RENDER_FONT_GET:return q->dialog_renderer&&q->dialog_fonts&&q->dialog_font_name.size&&q->dialog_font_index==-1;
 case MRDV_BUTTON_SET:case MRDV_BUTTON_MEASURE:case MRDV_RENDER_PLAY_POS:case MRDV_RENDER_END_POS:return q->dialog_renderer&&q->dialog_fonts;
 default:return false;
 }
}
bool marvel_recursive_menu_owns_default_cursor_getter(const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q){
 return live(r)&&r->running&&q&&r->current==q&&r->visit==MRMV_SELECTION_ENGINE&&q->type==MRM_SELECTION&&
  q->control&&q->control->ordinal<r->tree->count&&q==r->rows+q->control->ordinal&&q->control==r->tree->node+q->control->ordinal&&
  r->controls->globals==r->root->disc->globals&&r->controls->row[q->control->ordinal].selection&&q->select_animators[0]&&
  q->select_items.identity&&q->select_temp_items.identity&&!q->constructed&&!q->base_read&&!q->child_count&&!q->field_count&&!q->selection_default_loaded;
}
bool marvel_recursive_menu_owns_asset_visit(const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveMenuVisit v,MarvelCookedBytes key){
 if(!live(r)||!r->running||!q||r->current!=q||r->visit!=v||q->read_complete||
    !q->control||q->control->ordinal>=r->tree->count||q!=r->rows+q->control->ordinal||q->control!=r->tree->node+q->control->ordinal||
    !key.data||!key.size)return false;
 if(v==MRMV_SELECTION_DEFAULT)return q->type==MRM_SELECTION&&!q->constructed&&!q->base_read&&!q->child_count&&!q->field_count&&
    !q->selection_default_loaded&&q->select_source_path[0].data==key.data&&q->select_source_path[0].size==key.size;
 if(v==MRMV_SELECTION_CURSOR)return q->type==MRM_SELECTION&&q->constructed&&q->base_read&&q->child_count==q->child_capacity&&q->field_count==6&&
    q->selection_default_loaded&&!q->selection_authored_loaded&&q->select_source_path[1].data==key.data&&q->select_source_path[1].size==key.size;
 if(!q->base_read)return false;
 if(v==MRMV_NINE_TEXTURE)return q->type==MRM_NINE&&q->field_count==6&&q->texture_path.data==key.data&&q->texture_path.size==key.size;
 if(v==MRMV_ANIMATION_PATH||v==MRMV_ANIMATOR_INIT)return q->type==MRM_ANIM&&q->field_count==0&&q->animation_path.data==key.data&&q->animation_path.size==key.size;
 return false;
}
bool marvel_recursive_menu_owns_completed(const MarvelRecursiveMenuReader*r,const MarvelOriginalMainGameMenu*m,const MarvelNativeMenuTree*t){
 return live(r)&&m==r->root&&t==r->tree&&!r->running&&t->live&&!t->constructing_source&&!t->source_initialized&&r->completed==t->count&&r->constructed==t->count&&
  r->root->completed==r->root->plan.count&&r->presenter->presenter.source_controls_constructed==t->count;
}
#endif
