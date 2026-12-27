#!/usr/bin/env python3
from pathlib import Path
import re,sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('exact anchor '+a[:80])
 return s.replace(a,b,1)
def edit(name,fn):
 a=p/name;s=a.read_text();s='#include "marvel_saving_live_trace.h"\n'+s;s=fn(s);a.write_text(s)
(p/'marvel_saving_live_trace.h').write_bytes((d/'marvel_saving_live_trace.h').read_bytes())
def cold(s):
 begin=s.index('static bool cold_select_class(');end=s.index('bool marvel_original_product_audio_cold_owns_class(',begin)
 a=s[begin:end];a=re.sub(r'p->cold.phase=(?!=)([^;]+);',r'p->cold.phase=\1;SVTRACE(716,p->cold.phase);',a)
 a=one(a,'if(ok)p->identity=++*p->globals->serial;', 'if(ok){p->identity=++*p->globals->serial;SVTRACE(717,p->identity);}')
 a=one(a,'p->event_class_identity=++*p->globals->serial;', 'p->event_class_identity=++*p->globals->serial;SVTRACE(718,p->event_class_identity);')
 a=one(a,'if(ok){p->cold.constructed=cold_objects(p);ok=p->cold.constructed;}', 'if(ok){p->cold.constructed=cold_objects(p);ok=p->cold.constructed;SVTRACE(719,p->cold.engine_getters);}')
 return s[:begin]+a+s[end:]
edit('marvel_original_product_audio.c',cold)
def globals_(s):
 old='ok=s->overlays?s->ops->game_context_init_audio_event_class(s->ops->ctx,&s->context_audio_class)&&s->context_audio_class&&s->ops->context_manager_init_render_targets(s->ops->ctx,&s->context_targets)&&s->context_targets&&marvel_product_boot_overlays_context_init(s->overlays,&actual)&&s->ops->game_context_init_tail(s->ops->ctx,&s->context_tail)&&s->context_tail&&s->ops->owns_game_context_init(s->ops->ctx,s->context_audio_class,s->context_tail):s->ops->visit_external(s->ops->ctx,v,&actual);break;'
 new='SVTRACE(720,1);ok=s->overlays?s->ops->game_context_init_audio_event_class(s->ops->ctx,&s->context_audio_class)&&s->context_audio_class&&(SVTRACE(720,2),SVTRACE(721,s->context_audio_class),s->ops->context_manager_init_render_targets(s->ops->ctx,&s->context_targets))&&s->context_targets&&(SVTRACE(720,3),SVTRACE(722,s->context_targets),marvel_product_boot_overlays_context_init(s->overlays,&actual))&&(SVTRACE(720,4),s->ops->game_context_init_tail(s->ops->ctx,&s->context_tail))&&s->context_tail&&s->ops->owns_game_context_init(s->ops->ctx,s->context_audio_class,s->context_tail):s->ops->visit_external(s->ops->ctx,v,&actual);if(ok)SVTRACE(720,5);break;'
 return one(s,old,new)
edit('marvel_stage01_product_global_services.c',globals_)
def targets(s):
 s=re.sub(r's->phase=(?!=)([^;]+);',r's->phase=\1;SVTRACE(723,s->phase);',s)
 s=one(s,'t->identity=++*s->serial;', 't->identity=++*s->serial;SVTRACE(724+i,t->identity);')
 s=one(s,'s->viewport=(MarvelSourceViewport){0,0,w,h,0,1};','s->viewport=(MarvelSourceViewport){0,0,w,h,0,1};SVTRACE(726,w);SVTRACE(727,h);')
 s=one(s,'s->phase=12;SVTRACE(723,s->phase);s->constructing=false;', 's->phase=12;SVTRACE(723,s->phase);SVTRACE(728,1);s->constructing=false;')
 return s
edit('marvel_source_context_targets.c',targets)
def overlays(s):
 s=one(s,'b->loading_state=0;\n if(!menu(b,MARVEL_BOOT_OVERLAY_SAVE)||!reset_menu(b,MARVEL_BOOT_OVERLAY_SAVE))return fail(b);','b->loading_state=0;SVTRACE(729,1);\n if(!menu(b,MARVEL_BOOT_OVERLAY_SAVE)||(SVTRACE(729,2),!reset_menu(b,MARVEL_BOOT_OVERLAY_SAVE)))return fail(b);\n SVTRACE(729,3);')
 s=one(s,'b->loading_visible=false;b->loading_type=0;b->should_render_loading=false;','b->loading_visible=false;b->loading_type=0;b->should_render_loading=false;SVTRACE(729,4);')
 s=one(s,'r->source_game_menu=true;return true;','r->source_game_menu=true;SVTRACE(730,k+1);return true;')
 s=one(s,'r->initialized=true;return true;\n}\nstatic bool menu(', 'r->initialized=true;SVTRACE(731,k+1);return true;\n}\nstatic bool menu(')
 s=one(s,'if(!r->initialized||!b->ops->reset_original_menu(b->ops->ctx,k,&r->tree))return false;++r->reset_visits;return true;}','if(!r->initialized||!b->ops->reset_original_menu(b->ops->ctx,k,&r->tree))return false;++r->reset_visits;SVTRACE(732,k+1);return true;}')
 return s
edit('marvel_product_boot_overlays.c',overlays)
def process(s):
 b=s.index('bool marvel_product_process_early_menu_begin(');e=s.index('bool marvel_product_process_button_manifest_probe(',b)
 a=s[b:e]
 a=re.sub(r'p->early_menu_phase=(?!=)([^;]+);',r'p->early_menu_phase=\1;SVTRACE(733,p->early_menu_phase);',a)
 # Existing one-line if(ok) phase4 must preserve guard.
 a=one(a,'if(ok)p->early_menu_phase=4;SVTRACE(733,p->early_menu_phase);','if(ok){p->early_menu_phase=4;SVTRACE(733,p->early_menu_phase);}')
 a=re.sub(r's->phase=(?!=)([^;]+);',r's->phase=\1;SVTRACE(734,s->phase);',a)
 a=one(a,'p->early_menu_content=content;p->early_menu_source=b;', 'p->early_menu_content=content;p->early_menu_source=b;SVTRACE(735,b.size);')
 a=one(a,'s->phase=3;SVTRACE(734,s->phase);*out=s->anim_source;', 's->phase=3;SVTRACE(734,s->phase);SVTRACE(736,s->anim_source.size);*out=s->anim_source;')
 a=one(a,'s->texture_raw=r;s->texture_decoded=x;', 's->texture_raw=r;s->texture_decoded=x;SVTRACE(737,r.size);SVTRACE(738,x.size);')
 return s[:b]+a+s[e:]
edit('marvel_product_process_ctor.c',process)
def saving(s):
 return re.sub(r's->phase=(?!=)([^;]+);',r's->phase=\1;SVTRACE(739,s->phase);',s)
edit('marvel_saving_source_owner.c',saving)
def recursive(s):
 s=one(s,'r->event=e;r->subject=object;','r->event=e;r->subject=object;SVTRACE(740,r->root->completed+1);SVTRACE(741,kind);SVTRACE(742,n+1);')
 s=one(s,'r->event=NULL;r->subject=NULL;return ok;', 'r->event=NULL;r->subject=NULL;SVTRACE(743,r->root->completed);return ok;')
 s=one(s,'++r->presenter->presenter.source_controls_constructed;++r->tree->source_constructed;++r->completed;', '++r->presenter->presenter.source_controls_constructed;++r->tree->source_constructed;++r->completed;SVTRACE(744,r->completed);')
 return s
edit('marvel_recursive_menu_reader.c',recursive)
def native(s):
 s=one(s,'volatile uint32_t marvel_smoke_record[716];','volatile uint32_t marvel_smoke_record[752];')
 s=one(s,'saving_prefix_capture(u,b,p);','SVTRACE(745,1);saving_prefix_capture(u,b,p);SVTRACE(745,2);')
 return s
edit('marvel_product_native_context_main.c',native)
# Exact pre/post counters during source ContextManager.Init only, rate-limited to
# the first and every 32nd actual operation. No extra ownership call or byte read.
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'static bool alpha_prior_source_programs(NativeApp*a,bool constructing){','static bool alpha_prior_source_programs_impl(NativeApp*a,bool constructing){')
s=one(s,'static bool alpha_program_backend(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){','''static bool alpha_prior_source_programs(NativeApp*a,bool constructing){
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 static uint32_t started,finished;
 bool trace=marvel_smoke_record[3]==15;
 if(trace){++started;if(started==1||!(started&31))SVTRACE(746,started);}
#endif
 bool result=alpha_prior_source_programs_impl(a,constructing);
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 if(trace){++finished;if(finished==1||!(finished&31))SVTRACE(747,finished);}
#endif
 return result;
}
static bool alpha_program_backend(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){''')
a.write_text(s)
a=q/'xbox/render/render.c';s=a.read_text()
s=one(s,'bool tmnxOriginalSpriteIndexOwns(uint64_t device,uint64_t source,const void*object,const uint16_t*data,size_t count){','''#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
extern volatile uint32_t marvel_smoke_record[];
static bool tracing_sprite_index_compare(const void*a,const void*b,size_t n){
 static uint32_t started,finished;
 bool trace=marvel_smoke_record[3]==15;
 if(trace){++started;if(started==1||!(started&31)){marvel_smoke_record[748]=started;marvel_smoke_record[750]=(uint32_t)n;}}
 bool result=!memcmp(a,b,n);
 if(trace){++finished;if(finished==1||!(finished&31))marvel_smoke_record[749]=finished;}
 return result;
}
#else
#define tracing_sprite_index_compare(a,b,n) (!memcmp((a),(b),(n)))
#endif
bool tmnxOriginalSpriteIndexOwns(uint64_t device,uint64_t source,const void*object,const uint16_t*data,size_t count){''')
s=one(s,'!memcmp(originalSpriteBuffer[1]->bytes,data,originalSpriteBuffer[1]->extent);','tracing_sprite_index_compare(originalSpriteBuffer[1]->bytes,data,originalSpriteBuffer[1]->extent);')
a.write_text(s)
