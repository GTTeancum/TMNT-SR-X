#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def edit(name,seq):
 a=p/name;s=a.read_text()
 for old,new in seq:
  if s.count(old)!=1:raise ValueError(name+' nonunique '+old[:70])
  s=s.replace(old,new,1)
 a.write_text(s)
edit('marvel_original_product_audio.h',[
 ('typedef struct MarvelOriginalProductAudio {','''typedef struct MarvelOriginalProductAudio {
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 struct {
  MarvelOriginalColdAudioSlot*slots[10];
  const void*singleton,*engine;
  const char*current_music_name;
  uint64_t engine_id;
  uint32_t default_type,event_type,phase,engine_getters;
  bool bound,constructed,editor;
 } cold;
#endif'''),
 ('typedef struct {uint8_t sha[7][32],sound_settings_sha[32];} MarvelOriginalProductAudioConfig;', '''typedef struct {uint8_t sha[7][32],sound_settings_sha[32];} MarvelOriginalProductAudioConfig;
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
typedef struct {uint64_t identity; unsigned kind,count;int parameter_index;const char*name;} MarvelOriginalColdAudioSlot;
#endif'''),
 ('bool marvel_original_product_audio_current_config(','''#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
bool marvel_original_product_audio_cold_bound(const MarvelOriginalProductAudio*);
bool marvel_original_product_audio_bind_cold_prefix(MarvelOriginalProductAudio*,MarvelProductGlobalServices*,MarvelSourcePreloadOwner*,const MarvelOriginalProductAudioConfig*,MarvelOriginalProductAudioOps);
bool marvel_original_product_audio_cold_owns_class(const MarvelOriginalProductAudio*,uint64_t);
#endif
bool marvel_original_product_audio_current_config(''')])
edit('marvel_original_product_audio.c',[
 ('#include <string.h>','#include <string.h>\n#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE\n#include "marvel_product_process_ctor.h"\n#include <math.h>\n#endif'),
 ('bool marvel_original_product_audio_select_class(void*u,uint64_t*out){\n MarvelOriginalProductAudio*p=u;', (d/'cold-audio-source.c.inc').read_text()+'''\nbool marvel_original_product_audio_select_class(void*u,uint64_t*out){
 MarvelOriginalProductAudio*p=u;
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 if(p&&p->cold.bound)return cold_select_class(p,out);
#endif'''),
 ('{MarvelOriginalProductAudio*p=u;return live(p)&&p->activated&&p->source_class_selected&&id==p->event_class_identity&&id;}', '''{MarvelOriginalProductAudio*p=u;
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 if(p&&p->cold.bound)return marvel_original_product_audio_cold_owns_class(p,id);
#endif
 return live(p)&&p->activated&&p->source_class_selected&&id==p->event_class_identity&&id;}''')])
edit('marvel_original_product_audio_app.c',[
 ('return (live(a)&&marvel_original_product_audio_prepare(audio,a->globals,a->globals->preload,package,ops))||fail(a);','''#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 if(prefix)return (live(a)&&marvel_original_product_audio_bind_cold_prefix(audio,a->globals,a->globals->preload,package,ops))||fail(a);
#endif
 return (live(a)&&marvel_original_product_audio_prepare(audio,a->globals,a->globals->preload,package,ops))||fail(a);''')])
edit('marvel_original_product_audio_app_root.c',[
 ('r->audio_app->app==r->app&&r->audio_app->audio==r->audio&&r->audio->prepared&&!r->audio->failed&&','''r->audio_app->app==r->app&&r->audio_app->audio==r->audio&&
       (r->audio->prepared
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
        ||marvel_original_product_audio_cold_bound(r->audio)
#endif
       )&&!r->audio->failed&&'''),
 ('if(!context_prefix(r)||!in||!out||!r->class_assigned','''if(!context_prefix(r)||
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
       r->audio->cold.bound|| /* diagnostic cannot manufacture future Audio.Init */
#endif
       !in||!out||!r->class_assigned''')])
edit('marvel_product_global_provider.c',[
 ('!p->globals->initialize_renderer_prefix_complete||p->globals->initialize_context_prefix_complete||p->globals->step_live||\n    !p->render->prepared||p->render->globals!=p->globals||!p->audio->prepared||p->audio->globals!=p->globals||','''!p->globals->initialize_renderer_prefix_complete||p->globals->initialize_context_prefix_complete||p->globals->step_live||
    !p->render->prepared||p->render->globals!=p->globals||
    (!p->audio->prepared
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
     &&!marvel_original_product_audio_cold_bound(p->audio)
#endif
    )||p->audio->globals!=p->globals||''')])
edit('marvel_product_native_context_main.c',[
 ('volatile uint32_t marvel_smoke_record[696];','volatile uint32_t marvel_smoke_record[716];'),
 ('marvel_smoke_record[695]=a->process.paris_object_scope_initialized;', '''marvel_smoke_record[695]=a->process.paris_object_scope_initialized;
  marvel_smoke_record[696]=a->audio.cold.bound;
  marvel_smoke_record[697]=a->audio.cold.phase;
  marvel_smoke_record[698]=a->audio.cold.constructed;
  marvel_smoke_record[699]=(uint32_t)a->audio.identity;
  marvel_smoke_record[700]=(uint32_t)a->audio.event_class_identity;
  marvel_smoke_record[701]=a->audio.cold.default_type;
  marvel_smoke_record[702]=a->audio.cold.event_type;
  marvel_smoke_record[703]=a->audio.cold.engine_getters;
  marvel_smoke_record[704]=(uint32_t)a->audio.cold.engine_id;
  marvel_smoke_record[705]=a->audio.prepared;
  marvel_smoke_record[706]=a->audio.manager.prepared;
  marvel_smoke_record[707]=(uint32_t)a->audio.source_settings.size;
  marvel_smoke_record[708]=atomic_load_explicit(&a->audio.manager.published_events,memory_order_acquire);
  marvel_smoke_record[709]=atomic_load_explicit(&a->audio.manager.endpoint_ready,memory_order_acquire);
  marvel_smoke_record[710]=a->audio_root.class_assigned;
  marvel_smoke_record[711]=a->audio_app.failed;
  for(unsigned i=0;i<10;i++)if(a->audio.cold.slots[i])marvel_smoke_record[712]++;
  marvel_smoke_record[713]=a->audio.cold.singleton==&a->audio.manager;
  marvel_smoke_record[714]=a->audio.cold.editor;
  marvel_smoke_record[715]=a->audio.cold.constructed?marvel_original_product_audio_cold_owns_class(&a->audio,a->audio.event_class_identity):0;''')])

a=q/'build.py';s=a.read_text();old=" if p.future_prologue_source_compile_only:flags+=['-DTMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT']"
if s.count(old)!=1:raise ValueError('build ABI anchor')
a.write_text(s.replace(old,old+"\n if p.original_saving_source_prefix_regression:flags+=['-DTMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE']",1))
