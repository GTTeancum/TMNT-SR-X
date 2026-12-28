from pathlib import Path
import sys
r=Path(sys.argv[1]);p=r/'egr-stage/experiments/marvel';f=p/'marvel_product_native_context_main.c';s=f.read_text()
def sub(a,b):
 global s
 assert s.count(a)==1,(a[:100],s.count(a));s=s.replace(a,b)
sub('#include "marvel_original_binary_readers.h"','#include "marvel_original_binary_readers.h"\n#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX\n#include "marvel_character_info_source_read.h"\n#endif')
sub(' /* Helper source owner inserted by the exact independently reviewed constructor patch. */', ''' MarvelCharacterInfoSourceRead character_typed;
 MarvelCharacterInfoSourceOps character_typed_ops;
 unsigned character_attack_getters,character_editor_getters;''')
sub('static bool character_typed_return(void*u,const MarvelProductProcessCtor*p,const void*object,uint64_t id);\nstatic bool character_typed_load(NativeApp*a,const char*name,const char*key,size_t extent);','''static bool character_helper_scope(void*u,const MarvelCharacterInfoSourceRead*r){
 NativeApp*a=u;MarvelProductProcessCtor*p=a?&a->process:NULL;
 const MarvelRecursiveMenuReader*rr=a?a->source_early_menu.recursive[1]:NULL;
 return root(a)&&r==&a->character_typed&&r->ops==&a->character_typed_ops&&r->process==p&&
  a->character_load_live&&a->character_prefix_captured&&SDL_ThreadID()==p->thread&&
  p->character_cache.phase==3&&p->character_cache.nested_locked&&!p->character_cache.failed&&p->paris_object_scope==2&&
  p->popup_menu_phase==3&&p->typed_global.loaded.count==278&&p->typed_global.stack.count==281&&p->typed_global.stack.rows[280]==r->item&&
  p->character_cache.item==r->item&&r->item->parent==p->info_cache.item&&p->character_cache.source.data==r->source.data&&
  p->character_cache.source.size==r->source.size&&p->character_cache.content==r->content&&r->generation==a->generation&&
  r->binary==&a->binary_readers&&r->binary==p->globals->binary_readers&&p->character_cache.reader&&
  marvel_original_binary_readers_owns_registered(r->binary,p->character_cache.reader)&&
  r->out==a->data.character&&r->storage==a->data.character_fields&&
  rr&&rr->running&&!rr->failed&&rr->current==rr->rows+3&&marvel_recursive_menu_owns_dialog_visit(rr,rr->current,2)&&
  a->singletons.character&&a->singletons.character==a->data.character_manager&&!a->globals.character_singleton&&
  a->player_saves.initializing&&!a->player_saves.registered&&!a->data.character_count&&!a->data.inventory_complete&&
  marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT);
}
static bool character_helper_attack(void*u,const MarvelCharacterInfoSourceRead*r,unsigned field,uint64_t*out){
 NativeApp*a=u;static const unsigned expected[]={1660,1666,1668,1669,1672};
 if(!out||!character_helper_scope(a,r)||!r->reading||r->current!=1||r->ctor_field!=field||
    a->character_attack_getters>=5||r->attack_reads!=a->character_attack_getters||field!=expected[a->character_attack_getters]||
    a->provider.attack!=&a->attack||a->globals.attack_load||a->attack.singleton||SDL_AtomicGet(&a->attack.published)||
    a->globals.receipt[MARVEL_GLOBAL_ATTACK_LIST]||marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_ATTACK_LIST))return false;
 /* Actual original AttackList.Singleton backing has not been published. */
 *out=a->attack.singleton;++a->character_attack_getters;return true;
}
static bool character_helper_editor(void*u,const MarvelCharacterInfoSourceRead*r,bool*out){
 NativeApp*a=u;MarvelProductContextSnapshot state={0};bool editor=true;
 if(!out||!character_helper_scope(a,r)||!r->reading||!r->editor_visit||r->editor_read||a->character_editor_getters||
    !r->count||strcmp(r->rows[r->count-1].name,"AnimationSetPath")||strcmp(r->rows[r->count-1].owner,"CharacterInfo")||
    !marvel_product_context_state_read(&a->process.source_context_state,&state)||state.manager!=a->process.context||
    !marvel_product_native_core_read_editor(&a->core,&editor)||editor!=state.editor||editor)return false;
 *out=state.editor;++a->character_editor_getters;return true;
}
static bool character_typed_return(void*u,const MarvelProductProcessCtor*p,const void*object,uint64_t id){
 NativeApp*a=u;const MarvelCharacterInfoSourceRead*r=&a->character_typed;
 return p==&a->process&&character_helper_scope(a,r)&&object==a->data.character&&id==a->data.character[0].character_info&&
  a->character_attack_getters==5&&a->character_editor_getters==1&&marvel_character_info_source_owns(r,a->data.character)&&
  r->objects[0].reader==p->character_cache.reader;
}
static bool character_typed_load(NativeApp*a,const char*name,const char*key,size_t extent){
 if(!root(a)||a->character_load_live||a->character_typed_returned||a->character_typed.prepared||a->data.character_source[0].data)return false;
 a->character_load_live=true;MarvelProductProcessCtor*p=&a->process;
 if(!marvel_product_process_character_begin(p,name,key,extent)||!marvel_product_process_character_read(p))goto fail;
 MarvelSourceCharacterFirstCache*s=&p->character_cache;
 a->character_typed_ops=(MarvelCharacterInfoSourceOps){a,character_helper_scope,character_helper_attack,character_helper_editor};
 if(!marvel_character_info_source_read_prepare(&a->character_typed,&a->character_typed_ops,&a->binary_readers,s->item,s->source,s->content,
      a->data.character,a->data.character_fields)||
    !marvel_character_info_source_read(&a->character_typed)||
    !marvel_product_process_character_publish(p,a->data.character,a->data.character[0].character_info))goto fail;
 a->data.character_source[0]=s->source;
 a->character_load_live=false;a->character_typed_returned=true;return true;
fail:
 if(p->character_cache.nested_locked)(void)marvel_product_process_character_abort(p);
 a->character_load_live=false;return false;
}''')
sub(' /* The exact independently reviewed helper fills w28..63 with its actual source receipts. */', ''' const MarvelCharacterInfoSourceRead*r=&a->character_typed;
 if(!marvel_character_info_source_owns(r,object)||!r->binary->speed_reader||r->objects[0].reader!=s->reader)return false;
 w[28]=r->ctor_count;w[29]=r->object_count;w[30]=r->loc_count;w[31]=r->attack_reads;w[32]=r->speed_reads;w[33]=r->editor_read;
 w[34]=r->objects[0].reader==s->reader;w[35]=r->binary->speed_reader->identity;w[36]=r->binary->count;w[37]=r->binary->linked_count;w[38]=r->binary->speed_visits;
 for(unsigned j=0;j<5;j++){w[39+j]=r->lists[j].identity;w[44+j]=r->lists[j].count;}
 w[49]=r->complete;w[50]=!r->reading;w[51]=!r->current;w[52]=r->rows==object->fields;w[53]=r->objects[0].identity==object->character_info;w[54]=1;
 w[55]=a->character_editor_getters;w[56]=a->character_attack_getters;w[57]=r->binary->speed_reader->reader_type.assembly;
 w[58]=r->binary->speed_reader->reader_type.type_def;w[59]=!r->binary->speed_reader->linked_type_cached;''')
f.write_text(s)
f=r/'build.py';s=f.read_text();a=" if p.original_characterinfo_typed_prefix:flags+=['-DTMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX']";assert s.count(a)==1;s=s.replace(a," if p.original_characterinfo_typed_prefix:flags+=['-DTMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX','-DTMNX_MARVEL_CHARACTERINFO_SOURCE_READ']")
a=' if p.future_prologue_binary_readers_row7_compile_only:\n  own=(\'marvel_original_binary_readers\',)'
assert s.count(a)==1
s=s.replace(a," if p.original_characterinfo_typed_prefix:\n  own=('marvel_character_info_source_read',)\n  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('actual first CharacterInfo source reader required')\n  extra_names.update(own)\n"+a)
f.write_text(s)
