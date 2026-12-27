from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;s=q/'egr-stage/experiments/marvel'
def edit(p,pairs):
 v=p.read_text()
 for a,b in pairs:
  assert v.count(a)==1,(str(p),a[:100],v.count(a))
  v=v.replace(a,b)
 p.write_text(v)
edit(s/'marvel_product_process_ctor.h',[
('struct MarvelNativeBootTexture;','struct MarvelNativeBootTexture;\n'+(d/'saving-cache-declarations.h.inc').read_text()),
(' bool (*owns_actual_early_menu_return)(void*,const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);',''' bool (*owns_actual_early_menu_return)(void*,const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 /* Independent actual typed Saving AnimatorData / plain Texture2D object
    construction and native lease. Never recursively calls process owns. */
 bool (*owns_actual_saving_object)(void*,const MarvelProductProcessCtor*,unsigned,const void*,uint64_t,bool);
#endif'''),
(' unsigned early_menu_phase;',''' unsigned early_menu_phase;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 MarvelSourceSavingCache saving_cache;
#endif'''),
('bool marvel_product_process_action_load(MarvelProductProcessCtor*);',(d/'saving-cache-apis.h.inc').read_text()+'\nbool marvel_product_process_action_load(MarvelProductProcessCtor*);')])
edit(s/'marvel_stage01_product_global_data.h',[
('bool marvel_stage01_product_global_content_read(void*,MarvelCookedBytes,size_t,MarvelCookedBytes*);','''bool marvel_stage01_product_global_content_read(void*,MarvelCookedBytes,size_t,MarvelCookedBytes*);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_stage01_product_global_content_read_exact_saving(MarvelStage01ProductGlobalContent*,MarvelCookedBytes*);
#endif''')])
edit(s/'marvel_stage01_product_global_data.c',[
('bool marvel_stage01_product_global_content_retire(', (d/'saving-exact-global.c.inc').read_text()+'\nbool marvel_stage01_product_global_content_retire(')])
edit(s/'marvel_product_process_ctor.c',[
('#include "marvel_product_button_texture_source.h"','''#include "marvel_product_button_texture_source.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
#include "marvel_recursive_menu_reader.h"
#include "marvel_saving_source_texture.h"
#endif'''),
('static bool saving_source_scope(const MarvelProductProcessCtor*);','''static bool saving_source_scope(const MarvelProductProcessCtor*);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
static bool sc_manifest(const MarvelProductProcessCtor*,uint64_t,const char*);
#endif'''),
(' if(p->early_menu_phase==1)return manager==','''#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(p->saving_cache.nested_locked)return m->initialized&&sc_manifest(p,manager,path);
#endif
 if(p->early_menu_phase==1)return manager=='''),
(' bool ok=read_ok&&p->paris_object_scope==2&&marvel_product_process_early_menu_owns_read','''#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 /* The original nested finally exits first on failed source read. */
 if(p->saving_cache.nested_locked){(void)marvel_product_process_saving_abort(p);read_ok=false;}
 if(read_ok&&p->saving_cache.phase!=10)read_ok=false;
#endif
 bool ok=read_ok&&p->paris_object_scope==2&&marvel_product_process_early_menu_owns_read'''),
('bool marvel_product_process_button_manifest_probe(', (d/'saving-nested-process.c.inc').read_text()+'\nbool marvel_product_process_button_manifest_probe(')])
edit(s/'marvel_product_native_context_main.c',[
(' if(a->disc.prepared&&(marvel_product_frontend_disc_owns_early_global_load','''#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(a->globals.binary_process&&key(k,"Animations/Menu/Saving/Saving"))
   return marvel_product_process_saving_anim_owns_raw(&a->process,k);
#endif
 if(a->disc.prepared&&(marvel_product_frontend_disc_owns_early_global_load''')])
