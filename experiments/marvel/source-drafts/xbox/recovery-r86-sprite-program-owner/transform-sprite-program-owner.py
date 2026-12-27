from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel/marvel_product_native_context_main.c';v=p.read_text()
def replace(old,new):
 global v
 assert v.count(old)==1,(old[:100],v.count(old));v=v.replace(old,new)
replace('#include "marvel_source_sprite_batch.h"','#include "marvel_source_sprite_batch.h"\n#include "marvel_original_sprite_programs.h"')
replace(' MarvelOriginalSpriteEffectOps sprite_effect_ops;',''' MarvelOriginalSpriteEffectOps sprite_effect_ops;
 MarvelOriginalSpritePrograms sprite_programs;
 MarvelOriginalSpriteProgramOps sprite_program_ops;
 struct {const MarvelSpriteRoutine*routine;uint64_t identity;} sprite_shaders[2];
 size_t sprite_shader_count;
 uint64_t sprite_program_id;''')
old=(d.parent/'recovery-r85-sprite-batch-prefix'/'sprite-program-callbacks-missing.c.inc').read_text()
replace(old,(d/'sprite-program-root.c.inc').read_text())
replace('''  /* Actual original SpriteBatch source constructor, actual native
     buffer owner. It still fails closed without real embedded Effect. */''','''  /* Actual source SpriteBatch and exact direct native built-in
     SpriteEffect source constructor. Later source draw remains unbound. */''')
p.write_text(v)
