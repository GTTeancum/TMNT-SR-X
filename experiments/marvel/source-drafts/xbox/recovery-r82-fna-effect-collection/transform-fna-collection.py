from pathlib import Path
import sys
s=Path(sys.argv[1]); draft=Path(__file__).parent
def edit(name,pairs):
 p=s/name;v=p.read_text()
 for old,new in pairs:
  assert v.count(old)==1,(name,old[:100],v.count(old))
  v=v.replace(old,new)
 p.write_text(v)
# Exact R81 header/source identity. The real source collection is part of
# the actual same source-native Effect; no separate fabricated cache object.
edit('marvel_product_process_ctor.h',[
 ('#include "marvel_source_fna_cache.h"', '#include "marvel_source_fna_cache.h"\n#include "marvel_original_effect_parameters.h"'),
 (''' const void*physical;
 MarvelCookedBytes original;
 uint64_t identity,native_effect,generation;
} MarvelSourceRendererEffect;''',''' const MarvelOriginalEffectEntry*physical;
 const MarvelOriginalEffectOwner*physical_owner;
 const struct MarvelProductBootRenderer*device; /* actual native GraphicsDevice owner */
 MarvelCookedBytes original;
 uint64_t identity,native_effect,generation,sampler_map_identity;
 size_t sampler_map_count;
 MarvelOriginalEffectParameterOps parameter_ops;
 MarvelOriginalEffectParameterCollection parameters;
 MarvelOriginalEffectAllocation allocations[MARVEL_FNA_EFFECT_ALLOCS];
 size_t allocation_count;
} MarvelSourceRendererEffect;'''),
 (''' const MarvelSourceRendererEffect*effect;
 uint64_t identity;
 bool loaded;
} MarvelSourceRendererShader;''',''' MarvelSourceRendererEffect*effect;
 uint64_t identity;
 /* Actual distinct source Shader and derived backing fields. */
 MarvelOriginalEffectParameter *world_view_projection_param,*diffuse_color_param,*timer_param;
 MarvelOriginalEffectParameter *palette_texture_param,*palette_id_param;
 MarvelOriginalEffectParameter *text_color_param,*text_outline_param,*texture_size_param;
 MarvelOriginalEffectParameter *text_color2_param,*gradient_y_param,*smooth_param,*is8way_param;
 unsigned parameter_phase;
 bool sync_world_view,loaded;
} MarvelSourceRendererShader;'''),
 ('bool (*complete_actual_shader_parameter_tail)(void*,const MarvelProductProcessCtor*,const MarvelSourceRendererShader*,unsigned);','bool (*complete_actual_shader_parameter_tail)(void*,MarvelProductProcessCtor*,MarvelSourceRendererShader*,unsigned);'),
 (' MarvelSourceRendererShader source_shader[5];',' MarvelSourceRendererShader source_shader[5];\n MarvelSourceRendererShader *renderer_shader_field[5];'),
 (' bool shader_global_write,shader_global_value;', ' bool shader_global_write,shader_global_value;\n bool shader_parameter_inflight;uint64_t shader_parameter_visit;'),
 ('bool marvel_product_process_shader_owns_effect_read(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,const char*);','''bool marvel_product_process_shader_owns_effect_read(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,const char*);
bool marvel_product_process_shader_effect_begin(MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,const MarvelOriginalEffectOwner*,unsigned,MarvelCookedBytes);
bool marvel_product_process_shader_finish_parameters(MarvelProductProcessCtor*,MarvelSourceRendererShader*,unsigned);'''),
])
root=(draft/'shader-parameter-root.c.inc').read_text()
edit('marvel_product_process_ctor.c',[
 (''' if(i>=5||p->shader_constructed!=i||p->source_shader[i].identity||*p->serial==UINT64_MAX)return false;
 p->source_shader[i]=(MarvelSourceRendererShader){.type=shader_type(i),.path=shader_path(i),.identity=++*p->serial};p->shader_constructed++;return true;''',
 ''' if(i>=5||p->shader_constructed!=i||p->source_shader[i].identity||p->renderer_shader_field[i]||*p->serial==UINT64_MAX)return false;
 p->source_shader[i]=(MarvelSourceRendererShader){.type=shader_type(i),.path=shader_path(i),.identity=++*p->serial};
 /* Actual source Renderer._indexedShader/... field write after ctor. */
 p->renderer_shader_field[i]=p->source_shader+i;p->shader_constructed++;return true;'''),
 ('static bool shader_physical_absent(unsigned i,const char*ext){','''/* Actual FNA ReadAsset source newobj after successful raw stream read
   and before source FNA3D_CreateEffect. Distinct Effect and samplerMap
   identities. GraphicsDevice refers to the same actual native renderer
   device owner, not an invented second device. */
bool marvel_product_process_shader_effect_begin(MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,const MarvelOriginalEffectOwner*o,unsigned i,MarvelCookedBytes raw){
 if(i>=5||!p||p->shader_count!=i||!marvel_product_process_shader_owns_effect_read(p,r,shader_path(i))||
  !o||o->generation!=p->generation||o->serial!=p->serial||o->installed!=i||!raw.data||!raw.size||
  raw.size!=o->entries[i].extent||*p->serial>UINT64_MAX-2)return false;
 MarvelSourceRendererEffect*v=p->source_effect+i;
 if(v->identity||v->sampler_map_identity||v->original.data||v->physical||v->physical_owner||v->device||v->name)return false;
 v->identity=++*p->serial;v->sampler_map_identity=++*p->serial;v->device=r;
 v->generation=p->generation;v->physical_owner=o;v->original=raw;return true;
}
'''+root+'''
static bool shader_physical_absent(unsigned i,const char*ext){'''),
 ('''   !p->source_effect[i].original.data||*p->serial==UINT64_MAX)goto done;
 MarvelSourceRendererEffect*v=&p->source_effect[i];v->identity=++*p->serial;v->name=shader_path(i);
 if(!marvel_source_fna_publish''','''   !p->source_effect[i].original.data||!p->source_effect[i].identity||!p->source_effect[i].sampler_map_identity)goto done;
 MarvelSourceRendererEffect*v=&p->source_effect[i];
 /* Genuine #2810/#2817 must complete BEFORE ReadAsset Name, native
    FNA RecordDisposable/dictionary, Paris Obj publication and DONE. */
 if(!shader_effect_collection_construct(p,i))goto done;v->name=shader_path(i);
 if(!marvel_source_fna_publish'''),
])
edit('marvel_product_effect_disc_owner.c',[
 ('''    o->raw[i]=(MarvelCookedBytes){b,x->extent};*out=o->raw[i];return true;''','''    o->raw[i]=(MarvelCookedBytes){b,x->extent};
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    /* Actual FNA ReadAsset reads raw bytes then invokes Effect ctor.
       Retain same source object/samplerMap before physical parse. */
    if(o->globals->binary_process&&i<5&&
      !marvel_product_process_shader_effect_begin(o->globals->binary_process,o->renderer,&o->effect,(unsigned)i,o->raw[i]))return fail(o);
#endif
    *out=o->raw[i];return true;'''),
 ('''        p->source_effect[i].physical=&o->effect.entries[i];p->source_effect[i].native_effect=*out;
        p->source_effect[i].original=o->raw[i];p->source_effect[i].generation=o->generation;return true;''','''        MarvelSourceRendererEffect*v=p->source_effect+i;
        if(v->physical_owner!=&o->effect||v->device!=o->renderer||v->generation!=o->generation||
           !v->identity||!v->sampler_map_identity||!same(v->original,o->raw[i])||v->name)return fail(o);
        v->physical=&o->effect.entries[i];v->native_effect=*out;return true;'''),
])
edit('marvel_product_native_context_main.c',[
 ('''static bool priority_list_visit(void*u,const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,bool log_phase){''','''static bool actual_shader_parameter_tail(void*u,MarvelProductProcessCtor*p,MarvelSourceRendererShader*w,unsigned i){
 NativeApp*a=u;return root(a)&&p==&a->process&&i<5&&w==p->source_shader+i&&
  w->effect==p->source_effect+i&&w->effect->physical_owner==&a->render.effects.effect&&
  a->render.effects.effect.installed==i+1&&p->source_pixel_renderer==&a->render.renderer&&
  marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT)&&
  marvel_product_process_shader_finish_parameters(p,w,i);
}
static bool priority_list_visit(void*u,const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,bool log_phase){'''),
 (''' /* Actual FNA EffectParameterCollection source owner is not yet restored;
    do not infer it from CTAB executable parameters or report Shader.Load. */
 a->process_ops.complete_actual_shader_parameter_tail=NULL;''',''' /* Actual source complete FNA object-level collection and same physical
    Effect owner; exact original ordered source Find/Set tail. */
 a->process_ops.complete_actual_shader_parameter_tail=actual_shader_parameter_tail;'''),
])
