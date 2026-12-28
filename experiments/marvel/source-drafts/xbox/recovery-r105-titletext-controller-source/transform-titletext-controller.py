#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_recursive_menu_reader.h';s=a.read_text()
s=one(s,'\n} MarvelRecursiveMenuOps;','''\n /* Optional strictly reached #14726 next PlayerManager.Singleton source
    gate after real DefaultController return. A false result means the
    source getter was not supported; no PlayerManager call or return. */
 bool(*owns_dialog_player_getter)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,const MarvelProductMenuDefaultController*,uint64_t);
} MarvelRecursiveMenuOps;''')
a.write_text(s)
a=p/'marvel_recursive_menu_reader.c';s=a.read_text()
s=one(s,'''if(!d->controller||!d->globals||!d->ops||!marvel_product_menu_default_get(d->controller,d->globals,&ctl)||!ctl||
    !marvel_product_global_services_player_singleton(d->globals))return false;''','''if(!d->controller||!d->globals||!d->ops||!marvel_product_menu_default_get(d->controller,d->globals,&ctl)||!ctl)return false;
 if(r->ops->owns_dialog_player_getter&&!r->ops->owns_dialog_player_getter(r->ops->ctx,r,q,d->controller,ctl))return false;
 if(!marvel_product_global_services_player_singleton(d->globals))return false;''')
a.write_text(s)
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'volatile uint32_t marvel_smoke_record[896];','#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION\nvolatile uint32_t marvel_smoke_record[976];\n#else\nvolatile uint32_t marvel_smoke_record[896];\n#endif')
s=one(s,'MarvelPopupWarningProcessOps popup_info_ops;bool popup_info_captured;','MarvelPopupWarningProcessOps popup_info_ops;bool popup_info_captured;\n#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION\n bool title_editor_returned,title_player_captured;\n#endif')
s=one(s,'a->popup_info_captured||!a->popup_warning.blocked_titletext||!marvel_popup_warning_prefix_owns_titletext_gate','''a->popup_info_captured||
#ifndef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION
    !a->popup_warning.blocked_titletext||
#endif
    !marvel_popup_warning_prefix_owns_titletext_gate''')
s=one(s,'''bool ok=marvel_popup_warning_prefix_block_titletext(&a->popup_warning,r,q,out);
 if(!ok&&a->popup_warning.blocked_titletext)capture_popup_info_prefix(a,r,q);
 return ok;''','''#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION
 if(!out||a->title_editor_returned||!marvel_popup_warning_prefix_owns_titletext_gate(&a->popup_warning))return false;
 capture_popup_info_prefix(a,r,q);
 MarvelProductContextSnapshot state={0};bool editor=true;
 if(!a->popup_info_captured||a->core.process!=&a->process||a->core.globals!=&a->globals||
    !marvel_product_context_state_read(&a->process.source_context_state,&state)||state.manager!=a->process.context||
    state.generation!=a->process.generation||state.context||state.worker||state.worker_alive||state.handed_off||
    !marvel_product_native_core_read_editor(&a->core,&editor)||editor!=state.editor||editor)return false;
 *out=editor;a->title_editor_returned=true;return true;
#else
 bool ok=marvel_popup_warning_prefix_block_titletext(&a->popup_warning,r,q,out);
 if(!ok&&a->popup_warning.blocked_titletext)capture_popup_info_prefix(a,r,q);
 return ok;
#endif''')
s=one(s,'return ok;\n#endif\n}\n#endif\n\n#endif\n\nstatic bool saving_root_object','return ok;\n#endif\n}\n'+(d/'titletext-root-capture.c.inc').read_text()+'\n#endif\n\n#endif\n\nstatic bool saving_root_object')
s=one(s,',.read_dialog_editor=popup_titletext_editor',',.read_dialog_editor=popup_titletext_editor\n#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION\n  ,.owns_dialog_player_getter=popup_titletext_player_getter\n#endif')
s=one(s,'marvel_smoke_record[2]=0x50495031u; /* PIP1 actual Info before TitleText */','''#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION
 marvel_smoke_record[2]=0x50545031u; /* PTP1 actual TitleText controller before PlayerManager */
#else
 marvel_smoke_record[2]=0x50495031u; /* PIP1 actual Info before TitleText */
#endif''')
s=one(s,'&&a->popup_info_captured&&marvel_smoke_record[816]==100&&a->popup_warning.blocked_titletext&&','''&&a->popup_info_captured&&marvel_smoke_record[816]==100&&
#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION
      a->title_editor_returned&&a->title_player_captured&&marvel_smoke_record[896]==100&&!a->popup_warning.blocked_titletext&&
#else
      a->popup_warning.blocked_titletext&&
#endif''')
s=one(s,'marvel_smoke_record[888]=a->popup_warning.info.failed;','''marvel_smoke_record[888]=a->popup_warning.info.failed;
#ifdef TMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION
  marvel_smoke_record[960]=a->title_editor_returned;
  marvel_smoke_record[961]=a->title_player_captured;
  marvel_smoke_record[962]=a->overlay_root.default_controller.created;
  marvel_smoke_record[963]=(uint32_t)a->overlay_root.default_controller.identity;
  marvel_smoke_record[964]=a->singletons.prepared;
  marvel_smoke_record[965]=(uint32_t)a->singletons.player;
  marvel_smoke_record[966]=a->data.players_constructed;
  marvel_smoke_record[967]=a->data.characters_loaded;
  marvel_smoke_record[968]=a->player_saves.prepared;
  marvel_smoke_record[969]=a->player_saves.registered;
  marvel_smoke_record[970]=(uint32_t)a->singletons.character;
#endif''')
a.write_text(s)
a=q/'build.py';s=a.read_text()
s=one(s,"a.add_argument('--original-popup-info-prefix-regression',action='store_true',help='actual original Popup Info before unsupported TitleText source getter, no input/write')","a.add_argument('--original-popup-info-prefix-regression',action='store_true',help='actual original Popup Info before unsupported TitleText source getter, no input/write')\n a.add_argument('--original-titletext-controller-prefix-regression',action='store_true',help='actual original TitleText DefaultController before unsupported PlayerManager source getter, no input/write')")
s=one(s,'p=a.parse_args()','p=a.parse_args()\n if p.original_titletext_controller_prefix_regression and not p.original_popup_info_prefix_regression:a.error("TitleText controller prefix requires exact Info prefix")')
s=one(s,"if p.original_popup_info_prefix_regression:flags+=['-DTMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION']","if p.original_popup_info_prefix_regression:flags+=['-DTMNX_MARVEL_POPUP_INFO_PREFIX_REGRESSION']\n if p.original_titletext_controller_prefix_regression:flags+=['-DTMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION']")
a.write_text(s)
