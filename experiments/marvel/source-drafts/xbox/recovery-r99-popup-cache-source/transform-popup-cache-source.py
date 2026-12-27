#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:80])
 return s.replace(a,b,1)
a=p/'marvel_product_process_ctor.h';s=a.read_text()
s=one(s,'} MarvelSourceSavingCache;', '''} MarvelSourceSavingCache;
struct MarvelProductMenuTextureContent;
typedef struct MarvelSourcePopupWarningCache {
 const struct MarvelRecursiveMenuReader*recursive;const struct MarvelRecursiveMenuRow*row;
 struct MarvelProductMenuTextureContent*owner;
 MarvelCookedBytes key,raw,decoded;const void*object;
 MarvelSourceObjectCacheItem*item;uint64_t content,identity;
 MarvelSourceGraphicsResourceLink link;unsigned phase;bool nested_locked,failed;
} MarvelSourcePopupWarningCache;''')
s=one(s,'bool (*owns_actual_saving_object)(void*,const MarvelProductProcessCtor*,unsigned,const void*,uint64_t,bool);','bool (*owns_actual_saving_object)(void*,const MarvelProductProcessCtor*,unsigned,const void*,uint64_t,bool);\n bool (*owns_actual_warning_texture)(void*,const MarvelProductProcessCtor*,const void*,uint64_t,bool);')
s=one(s,'MarvelSourceSavingCache saving_cache;','''MarvelSourceSavingCache saving_cache;
 MarvelSourceObjectCacheItem*popup_menu_item;MarvelCookedBytes popup_menu_source;uint64_t popup_menu_content;
 unsigned popup_menu_phase;bool popup_menu_failed;
 MarvelSourcePopupWarningCache warning_cache;''')
s=one(s,'bool marvel_product_process_saving_abort(MarvelProductProcessCtor*);','''bool marvel_product_process_saving_abort(MarvelProductProcessCtor*);
bool marvel_product_process_popup_menu_begin(MarvelProductProcessCtor*,MarvelSourceObjectCacheItem**);
bool marvel_product_process_popup_menu_owns_raw(const MarvelProductProcessCtor*);
bool marvel_product_process_popup_menu_binary(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_process_popup_menu_owns_read(const MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_process_popup_menu_end(MarvelProductProcessCtor*,bool);
bool marvel_product_process_warning_texture_begin(MarvelProductProcessCtor*,const struct MarvelRecursiveMenuReader*,const struct MarvelRecursiveMenuRow*,struct MarvelProductMenuTextureContent*,MarvelCookedBytes,MarvelSourceObjectCacheItem**);
bool marvel_product_process_warning_texture_read(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,struct MarvelProductMenuTextureContent*,MarvelCookedBytes*,MarvelCookedBytes*,uint64_t*);
bool marvel_product_process_warning_texture_register(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,const void*,uint64_t);
bool marvel_product_process_warning_texture_publish(MarvelProductProcessCtor*,const MarvelSourceObjectCacheItem*,const void*,uint64_t);
bool marvel_product_process_warning_owns_texture(const MarvelProductProcessCtor*,const void*,uint64_t);
bool marvel_product_process_warning_abort(MarvelProductProcessCtor*);''')
a.write_text(s)
a=p/'marvel_product_process_ctor.c';s=a.read_text()
s=one(s,'#include "marvel_saving_source_texture.h"','#include "marvel_saving_source_texture.h"\n#include "marvel_warning_source_texture.h"\n#include "marvel_product_frontend_content_owner.h"')
s=one(s,'static bool sc_manifest(const MarvelProductProcessCtor*,uint64_t,const char*);','static bool sc_manifest(const MarvelProductProcessCtor*,uint64_t,const char*);\nstatic bool popup_source_scope(const MarvelProductProcessCtor*);\nstatic bool warning_manifest(const MarvelProductProcessCtor*,uint64_t,const char*);')
s=one(s,'if(p->saving_cache.nested_locked)return m->initialized&&sc_manifest(p,manager,path);','''if(p->saving_cache.nested_locked)return m->initialized&&sc_manifest(p,manager,path);
 if(p->warning_cache.nested_locked)return m->initialized&&warning_manifest(p,manager,path);
 if(p->popup_menu_phase==1)return manager==p->typed_global.manager&&m->initialized&&popup_source_scope(p)&&!strcmp(path,"D:/Content/Menu/Project/Popup.zpbn");''')
for sig,args in [
 ('bool marvel_product_process_early_menu_begin(MarvelProductProcessCtor*p,unsigned k,MarvelSourceObjectCacheItem**out){','marvel_product_process_popup_menu_begin(p,out)'),
 ('bool marvel_product_process_early_menu_owns_raw(const MarvelProductProcessCtor*p,unsigned k){','marvel_product_process_popup_menu_owns_raw(p)'),
 ('bool marvel_product_process_early_menu_binary(MarvelProductProcessCtor*p,unsigned k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){','marvel_product_process_popup_menu_binary(p,item,b,content)'),
 ('bool marvel_product_process_early_menu_owns_read(const MarvelProductProcessCtor*p,unsigned k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes b,uint64_t content){','marvel_product_process_popup_menu_owns_read(p,item,b,content)'),
 ('bool marvel_product_process_early_menu_end(MarvelProductProcessCtor*p,unsigned k,bool read_ok){','marvel_product_process_popup_menu_end(p,read_ok)')]:
 s=one(s,sig,sig+'\n#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE\n if(k==1)return '+args+';\n#endif')
anchor='\n#endif\n\nbool marvel_product_process_button_manifest_probe'
s=one(s,anchor,'\n'+(d/'popup-cache-source.c.inc').read_text()+anchor)
a.write_text(s)
a=q/'build.py';s=a.read_text()
s=one(s,"'marvel_source_context_targets','marvel_saving_source_owner')","'marvel_source_context_targets','marvel_saving_source_owner','marvel_warning_nine_source_owner','marvel_popup_warning_prefix_owner')")
a.write_text(s)
