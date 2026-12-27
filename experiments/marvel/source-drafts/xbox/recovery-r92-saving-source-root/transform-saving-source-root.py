from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel/marvel_product_native_context_main.c';v=p.read_text()
def edit(a,b):
 global v
 assert v.count(a)==1,(a[:80],v.count(a));v=v.replace(a,b)
edit('#include "marvel_product_process_ctor.h"','#include "marvel_product_process_ctor.h"\n#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE\n#include "marvel_saving_source_owner.h"\n#endif')
edit(' MarvelProductNativeOverlayBoot overlay_root;', ''' MarvelProductNativeOverlayBoot overlay_root;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 MarvelNativeEarlyMenuSource source_early_menu;
 MarvelNativeEarlyMenuSourceOps source_early_menu_ops;
 MarvelRecursiveMenuOps saving_recursive_ops;
 MarvelSavingSourceOwner saving_source;
 MarvelSourceNewGuidOwner saving_ctor_guid;
 MarvelCookedGuid saving_guid_value;
 MarvelCookedBytes saving_manifest;
 unsigned saving_guid_visits;
#endif''')
edit('static bool renderer_shader_route(void*u,',(d/'saving-root.c.inc').read_text()+'\nstatic bool renderer_shader_route(void*u,')
edit('  marvel_product_native_overlay_boot_early_source_return(&a->overlay_root,(MarvelProductEarlyMenuKind)k,item,b,content);',
     '  marvel_product_native_overlay_boot_early_source_return(&a->overlay_root,(MarvelProductEarlyMenuKind)k,item,b,content)&&\n  marvel_saving_source_owns_menu_return(&a->saving_source,item,b,content);')

edit(' a->process_ops.owns_actual_early_menu_return=actual_early_menu_return;', ' a->process_ops.owns_actual_early_menu_return=actual_early_menu_return;\n a->process_ops.owns_actual_saving_object=saving_root_object;')
a=' if(!marvel_product_native_overlay_boot_prepare(&a->overlay_root,&a->overlay_ops,&a->globals,&a->process,&a->core,&a->disc,&a->render,&a->overlays,&a->messages,&a->dash,a->menu_texture_manifest,mmtx))return false;'
edit(a,a+'''
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(a->globals.binary_process&&!prepare_saving_source_root(a))return false;
#endif''')
p.write_text(v)
