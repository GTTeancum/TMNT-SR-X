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
(' bool (*complete_actual_menu_create_or_load)(void*,const MarvelProductProcessCtor*,uint64_t);',''' bool (*complete_actual_menu_create_or_load)(void*,const MarvelProductProcessCtor*,uint64_t);
 bool (*owns_actual_early_menu_route)(void*,const MarvelProductProcessCtor*,unsigned,bool);
 bool (*owns_actual_early_menu_return)(void*,const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);'''),
(' MarvelSourceObjectCacheItem *shader_item[5];',''' MarvelSourceObjectCacheItem *early_menu_item;
 MarvelCookedBytes early_menu_source;
 uint64_t early_menu_content;
 unsigned early_menu_phase;
 MarvelSourceObjectCacheItem *shader_item[5];'''),
('bool marvel_product_process_action_load(MarvelProductProcessCtor*);','''bool marvel_product_process_early_menu_begin(MarvelProductProcessCtor*,unsigned,MarvelSourceObjectCacheItem**);
bool marvel_product_process_early_menu_owns_raw(const MarvelProductProcessCtor*,unsigned);
bool marvel_product_process_early_menu_binary(MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_process_early_menu_owns_read(const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_process_early_menu_end(MarvelProductProcessCtor*,unsigned,bool);
bool marvel_product_process_early_menu_owns_completed(const MarvelProductProcessCtor*,unsigned,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_process_action_load(MarvelProductProcessCtor*);''')])
edit(s/'marvel_product_process_ctor.c',[
('static bool manifest_visit(void*u,','static bool saving_source_scope(const MarvelProductProcessCtor*);\nstatic bool manifest_visit(void*u,'),
(' if(manifest_game_scope(p))return manager==',''' if(p->early_menu_phase==1)return manager==p->typed_global.manager&&m->initialized&&saving_source_scope(p)&&
   !strcmp(path,"D:/Content/Menu/Project/SavingHUD.zpbn");
 if(manifest_game_scope(p))return manager=='''),
('bool marvel_product_process_button_manifest_probe(', (d/'early-menu-process.c.inc').read_text()+'\nbool marvel_product_process_button_manifest_probe(')])
edit(s/'marvel_product_frontend_disc_provider.c',[
(' uint64_t id=0;if(!source_id(p,&id)||!marvel_product_frontend_disc_lock(p))return false;\n bool ok=false;MarvelCookedBytes actual={0};','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(p->globals->binary_process&&kind<=MARVEL_EARLY_MENU_POPUP&&
    !marvel_product_process_early_menu_owns_raw(p->process,kind))return false;
#endif
 uint64_t id=0;if(!source_id(p,&id)||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;MarvelCookedBytes actual={0};''')])
