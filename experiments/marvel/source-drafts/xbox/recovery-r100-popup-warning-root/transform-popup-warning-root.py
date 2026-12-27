#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'#include "marvel_saving_live_trace.h"','#include "marvel_saving_live_trace.h"\n#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION\n#include "marvel_popup_warning_prefix_owner.h"\n#endif')
s=one(s,'volatile uint32_t marvel_smoke_record[752];','''#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
volatile uint32_t marvel_smoke_record[816];
#else
volatile uint32_t marvel_smoke_record[752];
#endif''')
s=one(s,'bool saving_prefix_captured;','''bool saving_prefix_captured;
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 MarvelPopupWarningPrefixOwner popup_warning;
 MarvelPopupWarningProcessOps popup_warning_ops;
 bool popup_prefix_scope,popup_prefix_captured;
#endif''')
s=one(s,'if(!root(a)||p!=&a->process||k!=MARVEL_EARLY_MENU_SAVING||','''if(!root(a)||p!=&a->process||
   (k!=MARVEL_EARLY_MENU_SAVING
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
    &&!(k==MARVEL_EARLY_MENU_POPUP&&a->popup_prefix_scope&&a->saving_prefix_captured&&a->popup_warning.getter_complete&&
         a->source_early_menu.popup.getter_complete&&a->overlays.rows[0].initialized&&a->overlays.rows[0].reset_visits==1)
#endif
   )||''')
s=one(s,'NativeApp*a=u;return actual_early_menu_route(u,p,k,false)&&','NativeApp*a=u;return k==MARVEL_EARLY_MENU_SAVING&&actual_early_menu_route(u,p,k,false)&&')
s=one(s,'static bool saving_root_object(void*u,const MarvelProductProcessCtor*p,unsigned k,const void*object,uint64_t id,bool native){',(d/'popup-warning-root.c.inc').read_text()+'\nstatic bool saving_root_object(void*u,const MarvelProductProcessCtor*p,unsigned k,const void*object,uint64_t id,bool native){')
s=one(s,'NativeApp*a=u;return root(a)&&r&&r==a->source_early_menu.recursive[0]&&r->root&&r->root->early_kind==MARVEL_EARLY_MENU_SAVING&&','''NativeApp*a=u;
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 if(popup_reader(a,r))return marvel_popup_warning_prefix_owns_recursive(&a->popup_warning,r);
#endif
 return root(a)&&r&&r==a->source_early_menu.recursive[0]&&r->root&&r->root->early_kind==MARVEL_EARLY_MENU_SAVING&&''')
for old,new in [
 ('NativeApp*a=u;if(!out||!saving_recursive_current(a,r,q,MRMV_CTOR)', 'NativeApp*a=u;\n#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION\n if(popup_reader(a,r))return marvel_popup_warning_prefix_new_guid(&a->popup_warning,r,q,out);\n#endif\n if(!out||!saving_recursive_current(a,r,q,MRMV_CTOR)'),
 ('NativeApp*a=u;return saving_recursive_current(a,r,q,MRMV_UNLINK)&&','NativeApp*a=u;\n#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION\n if(popup_reader(a,r))return marvel_popup_warning_prefix_unlink(&a->popup_warning,r,q);\n#endif\n return saving_recursive_current(a,r,q,MRMV_UNLINK)&&'),
 ('NativeApp*a=u;return saving_recursive_current(a,r,q,MRMV_END_WRITE)&&','NativeApp*a=u;\n#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION\n if(popup_reader(a,r))return marvel_popup_warning_prefix_write_reader(&a->popup_warning,r,q,x);\n#endif\n return saving_recursive_current(a,r,q,MRMV_END_WRITE)&&')]:
 s=one(s,old,new)
s=one(s,'SVTRACE(745,1);saving_prefix_capture(u,b,p);SVTRACE(745,2);','''SVTRACE(745,1);saving_prefix_capture(u,b,p);SVTRACE(745,2);
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 NativeApp*a=u;
 if(a&&a==actual&&a->popup_prefix_scope&&a->saving_prefix_captured&&p&&p->getter_live)
  return marvel_popup_warning_prefix_getter(&a->popup_warning,b,p);
#endif''')
s=one(s,'static bool no_saving_nine_load(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**o,uint64_t*i,const MarvelNativeControllerTexture**t,MarvelProductMenuTextureContent**c){(void)u;(void)r;(void)q;(void)k;(void)o;(void)i;(void)t;(void)c;return false;}','''static bool no_saving_nine_load(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**o,uint64_t*i,const MarvelNativeControllerTexture**t,MarvelProductMenuTextureContent**c){
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 NativeApp*a=u;if(popup_reader(a,r)){
  bool ok=marvel_popup_warning_prefix_load_nine(&a->popup_warning,r,q,k,o,i,t,c);
  if(!ok&&a->popup_warning.blocked_info)capture_popup_warning_prefix(a,r,q);
  return ok;
 }
#endif
 (void)u;(void)r;(void)q;(void)k;(void)o;(void)i;(void)t;(void)c;return false;}''')
s=one(s,'static bool no_saving_nine_owns(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*o,uint64_t i,const MarvelNativeControllerTexture*t,const MarvelProductMenuTextureContent*c){(void)u;(void)r;(void)q;(void)k;(void)o;(void)i;(void)t;(void)c;return false;}','''static bool no_saving_nine_owns(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*o,uint64_t i,const MarvelNativeControllerTexture*t,const MarvelProductMenuTextureContent*c){
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 NativeApp*a=u;if(popup_reader(a,r))return marvel_popup_warning_prefix_owns_nine(&a->popup_warning,r,q,k,o,i,t,c);
#endif
 (void)u;(void)r;(void)q;(void)k;(void)o;(void)i;(void)t;(void)c;return false;}''')
s=one(s,'return marvel_product_native_overlay_boot_bind_early_game_menus(&a->overlay_root,&a->source_early_menu,&a->binary_readers,&a->source_early_menu_ops,&a->saving_recursive_ops);','''if(!marvel_product_native_overlay_boot_bind_early_game_menus(&a->overlay_root,&a->source_early_menu,&a->binary_readers,&a->source_early_menu_ops,&a->saving_recursive_ops))return false;
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 if(a->popup_prefix_scope){
  a->popup_warning_ops=(MarvelPopupWarningProcessOps){a,popup_warning_begin,popup_warning_read,popup_warning_register,popup_warning_publish,popup_warning_abort};
  return marvel_popup_warning_prefix_prepare(&a->popup_warning,&a->overlay_root,&a->saving_source,&a->prologue_scene,&a->messages,&a->popup_warning_ops);
 }
#endif
 return true;''')
s=one(s,'a->process_ops.owns_actual_saving_object=saving_root_object;','''a->process_ops.owns_actual_saving_object=saving_root_object;
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 a->process_ops.owns_actual_warning_texture=popup_root_object;
#endif''')
s=one(s,'marvel_smoke_record[2]=0x53565031u; /* SVP1 */','''#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
 marvel_smoke_record[2]=0x50575031u; /* PWP1 actual Warning before Info */
#else
 marvel_smoke_record[2]=0x53565031u; /* SVP1 */
#endif''')
s=one(s,'a->retained=true;a->generation=++a->serial;a->storage=++a->serial;a->saving_prefix_scope=true;','''a->retained=true;a->generation=++a->serial;a->storage=++a->serial;a->saving_prefix_scope=true;
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
  a->popup_prefix_scope=true;
#endif''')
s=one(s,'''reached=!complete&&a->saving_prefix_captured&&marvel_smoke_record[608]==100&&
      !a->source_early_menu.popup.getter_complete&&!a->disc.early_menu[1].identity&&
      !a->globals.initialize_context_prefix_complete&&!a->boot.prepared;''','''#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
    reached=!complete&&a->saving_prefix_captured&&marvel_smoke_record[608]==100&&a->popup_prefix_captured&&marvel_smoke_record[752]==100&&
      a->source_early_menu.popup.getter_complete&&a->disc.early_menu[1].identity&&a->process.popup_menu_failed&&a->process.failed&&
      a->source_early_menu.ended[1]&&!a->source_early_menu.active[1]&&!a->source_early_menu.completed[1]&&
      !a->source_early_menu.popup.menu&&!a->source_early_menu.popup.tail&&!a->process.warning_cache.nested_locked&&
      a->process.paris_object_scope==1&&!a->globals.initialize_context_prefix_complete&&!a->boot.prepared;
#else
    reached=!complete&&a->saving_prefix_captured&&marvel_smoke_record[608]==100&&
      !a->source_early_menu.popup.getter_complete&&!a->disc.early_menu[1].identity&&
      !a->globals.initialize_context_prefix_complete&&!a->boot.prepared;
#endif''')
s=one(s,'marvel_smoke_record[715]=a->audio.cold.constructed?marvel_original_product_audio_cold_owns_class(&a->audio,a->audio.event_class_identity):0;','''marvel_smoke_record[715]=a->audio.cold.constructed?marvel_original_product_audio_cold_owns_class(&a->audio,a->audio.event_class_identity):0;
#ifdef TMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION
  marvel_smoke_record[800]=a->popup_prefix_captured;
  marvel_smoke_record[801]=a->popup_warning.getter_complete;
  marvel_smoke_record[802]=a->source_early_menu.popup.getter_complete;
  marvel_smoke_record[803]=(uint32_t)a->disc.early_menu[1].identity;
  marvel_smoke_record[804]=a->process.popup_menu_failed;
  marvel_smoke_record[805]=a->process.failed;
  marvel_smoke_record[806]=a->process.paris_object_scope;
  marvel_smoke_record[807]=a->source_early_menu.active[1];
  marvel_smoke_record[808]=a->source_early_menu.ended[1];
  marvel_smoke_record[809]=a->source_early_menu.completed[1];
  marvel_smoke_record[810]=a->overlays.rows[1].initialized;
  marvel_smoke_record[811]=a->source_early_menu.popup.tail;
  marvel_smoke_record[812]=!!a->source_early_menu.popup.menu;
  marvel_smoke_record[813]=a->globals.initialize_context_prefix_complete;
  marvel_smoke_record[814]=a->process.warning_cache.nested_locked;
  marvel_smoke_record[815]=a->popup_warning.blocked_info;
#endif''')
a.write_text(s)
a=q/'build.py';s=a.read_text()
s=one(s,"a.add_argument('--original-saving-source-prefix-regression',action='store_true',help='real source constructor/Renderer/Saving through unsupported Popup, no input/write')","a.add_argument('--original-saving-source-prefix-regression',action='store_true',help='real source constructor/Renderer/Saving through unsupported Popup, no input/write')\n a.add_argument('--original-popup-warning-prefix-regression',action='store_true',help='distinct true Popup Warning through unsupported Info source only, no input/write')")
s=one(s,'if p.original_saving_source_prefix_regression:\n  if p.future_original_physical_title_source_compile_only','if p.original_popup_warning_prefix_regression and not p.original_saving_source_prefix_regression:a.error("Popup prefix requires actual prior Saving source path")\n if p.original_saving_source_prefix_regression:\n  if p.future_original_physical_title_source_compile_only')
s=one(s,"if p.original_saving_source_prefix_regression:flags+=['-DTMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE']","if p.original_saving_source_prefix_regression:flags+=['-DTMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE']\n if p.original_popup_warning_prefix_regression:flags+=['-DTMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION']")
s=one(s,"def compile(item):\n",'''if p.original_popup_warning_prefix_regression:
  k='marvel_popup_warning_prefix_owner'
  f,extra=work[k];work[k]=(f,[*extra,'-DTMNX_MARVEL_PROLOGUE_PROCESS_SCENE_STATIC'])
 def compile(item):
''')
a.write_text(s)
