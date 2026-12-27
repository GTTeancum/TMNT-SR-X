from pathlib import Path
import sys
q=Path(sys.argv[1]);s=q/'egr-stage/experiments/marvel';x=q/'xbox';d=Path(__file__).parent
def edit(p,pairs):
 v=p.read_text()
 for a,b in pairs:
  assert v.count(a)==1,(str(p),a[:100],v.count(a));v=v.replace(a,b)
 p.write_text(v)
edit(x/'render/render.h',[
 ('bool tmnxOriginalDeviceViewportRead(uint64_t,int*,int*,int*,int*);','''bool tmnxOriginalDeviceViewportRead(uint64_t,int*,int*,int*,int*);
bool tmnxOriginalSpriteBufferCreate(uint64_t,uint64_t,unsigned,unsigned,unsigned,const int32_t*,unsigned,const void**);
bool tmnxOriginalSpriteBufferOwns(uint64_t,uint64_t,unsigned,unsigned,unsigned,const void*);
bool tmnxOriginalSpriteIndexUpload(uint64_t,uint64_t,const void*,const uint16_t*,size_t);
bool tmnxOriginalSpriteIndexOwns(uint64_t,uint64_t,const void*,const uint16_t*,size_t);
bool tmnxOriginalSpriteSupportsNoOverwrite(uint64_t,const void*,const void*,bool*);'''),
])
p=x/'render/render.c';v=p.read_text();assert 'tmnxOriginalSpriteBufferCreate(' not in v
p.write_text(v+'\n'+(d/'native-sprite-buffers.c.inc').read_text())
edit(s/'marvel_stage01_product_boot_renderer.h',[
 ('    bool (*construct_source_sprite_batch)(struct MarvelProductBootRenderer*);','    const struct MarvelSourceSpriteBatch*source_sprite_batch_field;\n    bool (*construct_source_sprite_batch)(struct MarvelProductBootRenderer*);'),
])
root=(d/'sprite-batch-root.c.inc').read_text().replace('SPRITE_PROGRAM_CALLBACKS',(d/'sprite-program-callbacks-missing.c.inc').read_text())
edit(s/'marvel_product_native_context_main.c',[
 ('#include "marvel_original_alpha_test_effect.h"','#include "marvel_original_alpha_test_effect.h"\n#include "marvel_source_sprite_batch.h"'),
 (' MarvelOriginalAlphaTestEffect alpha_effect;',''' MarvelSourceSpriteStatics sprite_statics;
 MarvelSourceSpriteBatch source_sprite_batch;
 MarvelSourceSpriteBatchOps sprite_batch_ops;
 MarvelOriginalSpriteEffectOps sprite_effect_ops;
 MarvelCookedBytes sprite_resource;
 MarvelSpriteEffectAllocation sprite_effect_allocations[32];
 uint64_t sprite_resource_id;
 size_t sprite_effect_allocation_count;
 bool sprite_constructing,sprite_native_gate_reached;
 MarvelOriginalAlphaTestEffect alpha_effect;'''),
 ('static bool prepare_renderer(NativeApp*a){','#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n'+root+'\n#endif\nstatic bool prepare_renderer(NativeApp*a){'),
 ('''  /* Full original SpriteBatch resource owner not yet restored. */
  a->render.renderer.construct_source_sprite_batch=NULL;a->render.renderer.owns_source_sprite_batch=NULL;''',
 '''  /* Actual original SpriteBatch source constructor, actual native
     buffer owner. It still fails closed without real embedded Effect. */
  a->render.renderer.construct_source_sprite_batch=source_sprite_batch_construct;
  a->render.renderer.owns_source_sprite_batch=source_sprite_batch_owns;'''),
])
