#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:120])
 return s.replace(a,b,1)
h=p/'marvel_product_process_ctor.h';s=h.read_text()
s=one(s,'bool (*owns_actual_warning_texture)(void*,const MarvelProductProcessCtor*,const void*,uint64_t,bool);','bool (*owns_actual_warning_texture)(void*,const MarvelProductProcessCtor*,const void*,uint64_t,bool);\n bool (*owns_actual_info_texture)(void*,const MarvelProductProcessCtor*,const void*,uint64_t,bool);')
s=one(s,'MarvelSourcePopupWarningCache warning_cache;','MarvelSourcePopupWarningCache warning_cache;\n MarvelSourcePopupWarningCache info_cache;')
start=s.index('bool marvel_product_process_warning_texture_begin(');end=s.index('bool marvel_product_process_warning_abort(MarvelProductProcessCtor*);',start)+len('bool marvel_product_process_warning_abort(MarvelProductProcessCtor*);')
s=s[:end]+'\n'+s[start:end].replace('warning','info')+s[end:]
h.write_text(s)
a=p/'marvel_product_process_ctor.c';s=a.read_text()
s=one(s,'#include "marvel_warning_source_texture.h"','#include "marvel_warning_source_texture.h"\n#include "marvel_info_source_texture.h"')
s=one(s,'static bool warning_manifest(const MarvelProductProcessCtor*,uint64_t,const char*);','static bool warning_manifest(const MarvelProductProcessCtor*,uint64_t,const char*);\nstatic bool info_manifest(const MarvelProductProcessCtor*,uint64_t,const char*);')
s=one(s,'if(p->warning_cache.nested_locked)return m->initialized&&warning_manifest(p,manager,path);','if(p->warning_cache.nested_locked)return m->initialized&&warning_manifest(p,manager,path);\n if(p->info_cache.nested_locked)return m->initialized&&info_manifest(p,manager,path);')
start=s.index('static const char warning_key[]');end=s.index('static bool popup_source_scope',start)
paths=s[start:end].replace('warning','info').replace('CountdownNinePatch','DarkNinePatch').replace('countdownninepatch','darkninepatch')
start=s.index('static bool warning_base');end=s.index('bool marvel_product_process_popup_menu_end',start)
b=s[start:end].replace('warning','info').replace('CountdownNinePatch','DarkNinePatch').replace('countdownninepatch','darkninepatch').replace('"Warning"','"Info"')
# Exact next source row after retained Warning, same actual Monitor/Popup.
b=one(b,'q==r->rows+1&&q->control==r->tree->node+1','q==r->rows+2&&q->control==r->tree->node+2')
b=one(b,'r->completed==1&&r->constructed==2&&r->root->root_count==1','r->completed==2&&r->constructed==3&&r->root->root_count==2')
b=one(b,'return s&&!s->failed&&popup_source_scope(p)&&','return s&&!s->failed&&p->source->owns_actual_info_texture&&popup_source_scope(p)&&\n  p->warning_cache.phase==6&&!p->warning_cache.nested_locked&&!p->warning_cache.failed&&\n  marvel_product_process_warning_owns_texture(p,p->warning_cache.object,p->warning_cache.identity)&&')
b=one(b,'p->typed_global.loaded.count!=276||p->typed_global.stack.count!=278||p->typed_global.stack.rows[277]!=p->popup_menu_item','p->typed_global.loaded.count!=277||p->typed_global.stack.count!=279||p->typed_global.stack.rows[278]!=p->warning_cache.item')
b=one(b,'p->fna_global.loaded_count!=268||p->fna_global.disposable_count!=268','p->fna_global.loaded_count!=269||p->fna_global.disposable_count!=269')
b=one(b,'&s->item)||s->item->parent!=p->popup_menu_item','&s->item)||s->item->parent!=p->warning_cache.item')
b=one(b,'count!=276||','count!=277||')
b=one(b,'s->item->parent==p->popup_menu_item&&\n  p->typed_global.stack.count>=279&&p->typed_global.stack.rows[278]==s->item','s->item->parent==p->warning_cache.item&&\n  p->typed_global.stack.count>=280&&p->typed_global.stack.rows[279]==s->item')
b=one(b,'s->raw.size==111','s->raw.size==146')
b=one(b,'count!=277||!marvel_source_graphics_resources_owns','count!=278||!marvel_source_graphics_resources_owns')
b=one(b,'p->typed_global.loaded.count!=277||p->typed_global.stack.count!=279||p->fna_global.loaded_count!=269','p->typed_global.loaded.count!=278||p->typed_global.stack.count!=280||p->fna_global.loaded_count!=270')
s=s[:end]+paths+b+s[end:]
s=one(s,'if(p->warning_cache.nested_locked)(void)marvel_product_process_warning_abort(p);','if(p->warning_cache.nested_locked)(void)marvel_product_process_warning_abort(p);\n if(p->info_cache.nested_locked)(void)marvel_product_process_info_abort(p);')
a.write_text(s)
