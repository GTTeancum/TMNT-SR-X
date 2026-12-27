from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel/marvel_product_native_context_main.c';v=p.read_text()
def replace(old,new):
 global v
 assert v.count(old)==1,(old[:100],v.count(old));v=v.replace(old,new)
replace('#include "marvel_original_alpha_test_effect.h"','#include "marvel_original_alpha_test_effect.h"\n#include "marvel_original_alpha_programs.h"')
replace(' MarvelOriginalAlphaOps alpha_ops;',''' MarvelOriginalAlphaOps alpha_ops;
 MarvelOriginalAlphaPrograms alpha_programs;
 MarvelOriginalAlphaProgramOps alpha_program_ops;
 struct {const MarvelAlphaRoutine*routine;uint64_t identity;} alpha_routines[10];
 size_t alpha_routine_count;
 uint64_t alpha_program_id;''')
old=(d.parent/'recovery-r83-renderer-tail'/'alpha-root-source.c.inc').read_text()
start=old.index('static bool alpha_create_native(');end=old.index('static bool alpha_owns_set(',start)
replace(old[start:end],(d/'alpha-program-root.c.inc').read_text())
replace('''/* Reached original embedded FNA AlphaTestEffect source context. Current
   native physical SM2/PRES owner is explicitly absent; no ctor success. */''',
'''/* Reached original embedded FNA AlphaTestEffect source context, direct
   actual named native software programs. Later OnApply/draw unbound. */''')
p.write_text(v)
