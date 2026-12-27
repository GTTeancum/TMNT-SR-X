#include "marvel_product_prologue_dialog_notice.h"
#include <math.h>
#include <string.h>
static bool bytes(MarvelPrologueDialogString a){return !a.size||a.data;}
static bool equal(MarvelPrologueDialogString a,MarvelPrologueDialogString b){
 /* Source String.op_Equality retains null vs empty distinction. */
 return bytes(a)&&bytes(b)&&(!!a.data==!!b.data)&&a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));
}
static bool contains(MarvelPrologueDialogString a,const char *z){
 size_t n=strlen(z);for(size_t i=0;i<=a.size&&n<=a.size-i;i++)if(!memcmp(a.data+i,z,n))return true;return false;
}
static bool live(const MarvelPrologueDialogNoticeOwner*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->ops->owns_binding(o->ops->ctx,&o->binding);
}
bool marvel_prologue_dialog_notice_prepare(MarvelPrologueDialogNoticeOwner*o,const MarvelPrologueDialogBinding*b,const MarvelPrologueDialogNoticeOps*p){
 if(!o||o->prepared||!b||!p||!b->registry||!b->source_info||!b->context||!b->menu||!b->dialog||
    !b->hud||!b->text||!b->portrait||b->hud==b->text||b->text==b->portrait||b->hud==b->portrait||
    !b->context_id||!b->ticket||!b->generation||
    !p->owns_binding||!p->owns_dispatch||!p->base_menu_process||!p->set_speaker||!p->set_sound||!p->set_marker||
    !p->read_sound||!p->read_old_text_nonnull||!p->read_should_show||!p->set_should_show||!p->set_fade_timer||
    !p->read_text||!p->set_old_text||!p->read_subtitles_enabled||!p->set_hud_visible||!p->set_text||
    !p->set_clear_on_done||!p->read_lines_count||!p->set_auto_advance_per_block||
    !p->portrait_has_animation||!p->portrait_select_animation||!p->portrait_set_visible||
    !p->find_actual_sfx_index||!p->reset_actual_sfx_parameters||!p->read_actual_speaker_active||!p->set_actual_sfx_parameter||
    !p->owns_binding(p->ctx,b))return false;
 *o=(MarvelPrologueDialogNoticeOwner){.binding=*b,.ops=p,.prepared=true};return true;
}
#define P(x) o->ops->x
#define U o->ops->ctx
static bool refresh(MarvelPrologueDialogNoticeOwner*o,MarvelPrologueDialogString sound,MarvelPrologueDialogString speaker){
 if(!sound.size||!speaker.size)return true;
 int32_t index=-1;bool active=false;
 return P(find_actual_sfx_index)(U,sound,&index)&&(index<0||
   (P(reset_actual_sfx_parameters)(U,index)&&P(read_actual_speaker_active)(U,speaker,&active)&&
    P(set_actual_sfx_parameter)(U,index,"CharActive",active?1.f:0.f)));
}
static bool notice29(MarvelPrologueDialogNoticeOwner*o,const MarvelPrologueDialogNotice*n){
 if(!n->actual_payload||!bytes(n->speaker)||!bytes(n->sound)||!bytes(n->loc)||!n->sound.size||!n->loc.size||
    !isfinite(n->duration)||n->duration<0.f||n->speaker.size>127)return false;
 bool old=false,show=false,subtitles=false,found=false;size_t lines=0;const void*old_text=NULL;
 /* Original #19842: exact managed conditional getter order, not a
  * parallel copy of the actual UI state. */
 if(!P(set_speaker)(U,n->speaker)||!P(set_sound)(U,n->sound)||!P(read_old_text_nonnull)(U,&old)||
    (old&&!P(read_should_show)(U,&show)))return false;
 if((!old||!show)&&(!P(set_should_show)(U,true)||!P(set_fade_timer)(U,0.f)))return false;
 if(!P(read_text)(U,&old_text)||!P(set_old_text)(U,old_text)||!P(read_subtitles_enabled)(U,&subtitles)||
    !P(set_hud_visible)(U,subtitles)||!P(set_text)(U,n->loc)||!P(set_clear_on_done)(U,false)||
    !P(read_lines_count)(U,&lines)||(lines>1&&!P(set_auto_advance_per_block)(U,n->duration)))return false;
 uint8_t name[8+127];memcpy(name,"Portrait",8);if(n->speaker.size)memcpy(name+8,n->speaker.data,n->speaker.size);
 MarvelPrologueDialogString portrait={name,8+n->speaker.size};
 return P(portrait_has_animation)(U,portrait,&found)&&(!found||P(portrait_select_animation)(U,portrait))&&
    P(portrait_set_visible)(U,found)&&refresh(o,n->sound,n->speaker);
}
static bool notice26(MarvelPrologueDialogNoticeOwner*o,const MarvelPrologueDialogNotice*n){
 if(!n->actual_payload||!bytes(n->sound))return false;
 MarvelPrologueDialogString current={0},empty={(const uint8_t*)"",0};const void*old_text=NULL;
 if(!P(read_sound)(U,&current)||!bytes(current))return false;
 /* Original #19846 only for matching actual source sound; no inferred
  * waveform completion, no early hide or fabricated source stop. */
 return !equal(n->sound,current)||(P(set_sound)(U,empty)&&P(set_marker)(U,empty)&&
    P(read_text)(U,&old_text)&&P(set_old_text)(U,old_text)&&P(set_should_show)(U,false)&&P(set_fade_timer)(U,0.f));
}
bool marvel_prologue_dialog_notice_dispatch(MarvelPrologueDialogNoticeOwner*o,const MarvelPrologueDialogNotice*n){
 if(!live(o)||o->in_dispatch||!n||!n->actual_message||
    (n->id!=0&&n->id!=9&&n->id!=14&&n->id!=25&&n->id!=26&&n->id!=29)||
    !P(owns_dispatch)(U,&o->binding,n))return false;
 o->in_dispatch=true;
 /* #19700 original actual inherited menu then same dialog virtual.
  * ID0/9/14 is actual default-return branch of #19847. ID25 named
  * Prologue sound names do not contain source VOBubble_ marker; reject
  * unsupported marker route instead of fabricating an empty handler. */
 bool ok=P(base_menu_process)(U,&o->binding,n)&&live(o)&&P(owns_dispatch)(U,&o->binding,n);
 if(ok)switch(n->id){
   case 25:ok=n->actual_payload&&bytes(n->sound)&&n->sound.size&&!contains(n->sound,"VOBubble_");break;
   case 26:ok=notice26(o,n);break;
   case 29:ok=notice29(o,n);break;
   default:break;
 }
 o->in_dispatch=false;if(!ok)o->failed=true;return ok;
}
#undef P
#undef U
