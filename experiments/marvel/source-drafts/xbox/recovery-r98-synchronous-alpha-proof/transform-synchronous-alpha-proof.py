#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('exact anchor '+a[:80])
 return s.replace(a,b,1)
(p/'marvel_synchronous_prior_proof.h').write_bytes((d/'marvel_synchronous_prior_proof.h').read_bytes())
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'#include "marvel_saving_live_trace.h"','#include "marvel_saving_live_trace.h"\n#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE\n#include "marvel_synchronous_prior_proof.h"\n#endif')
s=one(s,'bool alpha_constructing,alpha_native_gate_reached;','''bool alpha_constructing,alpha_native_gate_reached;
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 MarvelPriorProofScope alpha_prior_scope;
 uint32_t alpha_prior_scope_hits;
#endif''')
s=one(s,'static bool alpha_program_backend(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){',(d/'alpha-proof-root.c.inc').read_text()+'\nstatic bool alpha_program_backend(void*u,const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){')
s=one(s,'!alpha_prior_source_programs(a,e->constructing))return false;','!alpha_prior_or_scope(a,p,e,id))return false;')
s=one(s,'''NativeApp*a=actual;return a&&r==&a->render.renderer&&id&&id==a->alpha_effect.native_identity&&
  a->alpha_effect.source_setters==7&&marvel_original_alpha_effect_owns(&a->alpha_effect,&a->alpha_effect,a->alpha_identity);''','''NativeApp*a=actual;
 if(!a||r!=&a->render.renderer||!id||id!=a->alpha_effect.native_identity||a->alpha_effect.source_setters!=7)return false;
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
 if(a->saving_prefix_scope&&a->process.thread!=SDL_ThreadID())return false;
 if(a->alpha_prior_scope.running){a->alpha_prior_scope.invalid=true;return false;}
 if(alpha_scope_eligible(a))return marvel_prior_proof_run(&a->alpha_prior_scope,a,alpha_scope_capture,alpha_scope_full,alpha_scope_nested);
#endif
 return marvel_original_alpha_effect_owns(&a->alpha_effect,&a->alpha_effect,a->alpha_identity);''')
a.write_text(s)
