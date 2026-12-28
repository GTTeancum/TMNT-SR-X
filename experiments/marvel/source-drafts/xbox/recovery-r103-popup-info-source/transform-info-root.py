#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'volatile uint32_t marvel_smoke_record[816];','#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION\nvolatile uint32_t marvel_smoke_record[896];\n#else\nvolatile uint32_t marvel_smoke_record[816];\n#endif')
s=one(s,'bool popup_prefix_scope,popup_prefix_captured;','bool popup_prefix_scope,popup_prefix_captured;\n#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION\n MarvelPopupWarningProcessOps popup_info_ops;bool popup_info_captured;\n#endif')
start=s.index('static bool popup_root_object(');end=s.index('static bool popup_reader(',start)
ops=s[start:end].replace('popup_root_object','popup_info_root_object').replace('popup_warning_','popup_info_').replace('warning_nine_source','info_nine_source').replace('process_warning_','process_info_').replace('o->warning','o->info').replace('warning_cache','info_cache')
# Keep actual root retained WarningPrefixOwner container, only nested Info distinct.
ops=ops.replace('a->popup_warning.warning','a->popup_warning.info')
s=s[:end]+'#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION\n'+ops+'#endif\n'+s[end:]
s=one(s,'!a->popup_warning.blocked_info||!marvel_popup_warning_prefix_owns_info_gate(&a->popup_warning)','''(
#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION
    !a->popup_warning.info_enabled&&
#endif
    !a->popup_warning.blocked_info)||!marvel_popup_warning_prefix_owns_info_gate(&a->popup_warning)''')
s=one(s,'a->popup_prefix_captured=true;w[0]=100;\n}\n#endif','a->popup_prefix_captured=true;w[0]=100;\n}\n'+(d/'popup-info-root-capture.c.inc').read_text()+'\n#endif')
s=one(s,'NativeApp*a=u;if(popup_reader(a,r)){\n  bool ok=marvel_popup_warning_prefix_load_nine','''NativeApp*a=u;if(popup_reader(a,r)){
#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION
  if(a->popup_warning.info_enabled&&q==r->rows+2){
   capture_popup_warning_prefix(a,r,q);
   if(!a->popup_prefix_captured)return false;
  }
#endif
  bool ok=marvel_popup_warning_prefix_load_nine''')
s=one(s,'.init_anim_data=saving_init_anim,.owns_write_reader=saving_write_reader};','.init_anim_data=saving_init_anim,.owns_write_reader=saving_write_reader\n#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION\n  ,.read_dialog_editor=popup_titletext_editor\n#endif\n };')
s=one(s,'return marvel_popup_warning_prefix_prepare(&a->popup_warning,&a->overlay_root,&a->saving_source,&a->prologue_scene,&a->messages,&a->popup_warning_ops);','''if(!marvel_popup_warning_prefix_prepare(&a->popup_warning,&a->overlay_root,&a->saving_source,&a->prologue_scene,&a->messages,&a->popup_warning_ops))return false;
#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION
  a->popup_info_ops=(MarvelPopupWarningProcessOps){a,popup_info_begin,popup_info_read,popup_info_register,popup_info_publish,popup_info_abort};
  return marvel_popup_warning_prefix_enable_info(&a->popup_warning,&a->popup_info_ops);
#else
  return true;
#endif''')
s=one(s,'a->process_ops.owns_actual_warning_texture=popup_root_object;','a->process_ops.owns_actual_warning_texture=popup_root_object;\n#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION\n a->process_ops.owns_actual_info_texture=popup_info_root_object;\n#endif')
s=one(s,'marvel_smoke_record[2]=0x50575031u; /* PWP1 actual Warning before Info */','''#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION
 marvel_smoke_record[2]=0x50495031u; /* PIP1 actual Info before TitleText */
#else
 marvel_smoke_record[2]=0x50575031u; /* PWP1 actual Warning before Info */
#endif''')
s=one(s,'a->process.paris_object_scope==1&&!a->globals.initialize_context_prefix_complete&&!a->boot.prepared;', '''a->process.paris_object_scope==1&&!a->globals.initialize_context_prefix_complete&&!a->boot.prepared
#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION
      &&a->popup_info_captured&&marvel_smoke_record[816]==100&&a->popup_warning.blocked_titletext&&
      !a->popup_warning.blocked_info&&!a->process.info_cache.nested_locked&&a->process.info_cache.phase==6
#endif
      ;''')
s=one(s,'marvel_smoke_record[815]=a->popup_warning.blocked_info;','''marvel_smoke_record[815]=a->popup_warning.blocked_info;
#ifdef TMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION
  marvel_smoke_record[880]=a->popup_info_captured;
  marvel_smoke_record[881]=a->popup_warning.info_enabled;
  marvel_smoke_record[882]=a->popup_warning.blocked_titletext;
  marvel_smoke_record[883]=a->process.info_cache.phase;
  marvel_smoke_record[884]=a->process.info_cache.nested_locked;
  marvel_smoke_record[885]=a->process.info_cache.failed;
  marvel_smoke_record[886]=a->popup_warning.info.phase;
  marvel_smoke_record[887]=a->popup_warning.info.bracket;
  marvel_smoke_record[888]=a->popup_warning.info.failed;
#endif''')
a.write_text(s)
a=q/'build.py';s=a.read_text()
s=one(s,"a.add_argument('--original-popup-warning-prefix-regression',action='store_true',help='distinct true Popup Warning through unsupported Info source only, no input/write')","a.add_argument('--original-popup-warning-prefix-regression',action='store_true',help='distinct true Popup Warning through unsupported Info source only, no input/write')\n a.add_argument('--original-popup-info-prefix-regression',action='store_true',help='actual original Popup Info before unsupported TitleText source getter, no input/write')")
s=one(s,'p=a.parse_args()','p=a.parse_args()\n if p.original_popup_info_prefix_regression and not p.original_popup_warning_prefix_regression:a.error("Info prefix requires actual Warning prefix predecessor")')
s=one(s,"if p.original_popup_warning_prefix_regression:flags+=['-DTMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION']","if p.original_popup_warning_prefix_regression:flags+=['-DTMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION']\n if p.original_popup_info_prefix_regression:flags+=['-DTMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION']")
s=one(s,"'marvel_warning_nine_source_owner','marvel_popup_warning_prefix_owner')","'marvel_warning_nine_source_owner','marvel_popup_warning_prefix_owner','marvel_info_nine_source_owner')")
a.write_text(s)
