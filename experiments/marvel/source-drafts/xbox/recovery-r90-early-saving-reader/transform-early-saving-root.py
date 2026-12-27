from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel/marvel_product_native_context_main.c';v=p.read_text()
a='static bool renderer_shader_route(void*u,'
b='#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE\n'+(d/'early-saving-root.c.inc').read_text()+'\n#endif\n'+a
assert v.count(a)==1;v=v.replace(a,b)
a=' a->process_ops.owns_actual_early_asset_route=early_asset_route;'
b=a+'''
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 a->process_ops.owns_actual_early_menu_route=actual_early_menu_route;
 a->process_ops.owns_actual_early_menu_return=actual_early_menu_return;
#endif'''
assert v.count(a)==1;p.write_text(v.replace(a,b))
