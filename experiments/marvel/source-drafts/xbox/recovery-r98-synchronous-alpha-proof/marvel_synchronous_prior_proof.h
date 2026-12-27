#ifndef MARVEL_SYNCHRONOUS_PRIOR_PROOF_H
#define MARVEL_SYNCHRONOUS_PRIOR_PROOF_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
/* Only source-thread synchronous proof. All required key fields must be
   filled by the actual root; never accept a persistent receipt. */
typedef struct {const void*pointers[48];uint64_t words[48];} MarvelPriorProofKey;
typedef struct {const MarvelPriorProofKey*active;bool running,invalid;} MarvelPriorProofScope;
typedef bool (*MarvelPriorCapture)(void*,MarvelPriorProofKey*);
typedef bool (*MarvelPriorCheck)(void*);
static inline bool marvel_prior_proof_equal(const MarvelPriorProofKey*a,const MarvelPriorProofKey*b){
 if(!a||!b)return false;
 for(unsigned i=0;i<48;i++)if(a->pointers[i]!=b->pointers[i]||a->words[i]!=b->words[i])return false;
 return true;
}
static inline bool marvel_prior_proof_reuse(MarvelPriorProofScope*s,const MarvelPriorProofKey*k){
 if(!s||!s->running)return false;
 if(s->invalid||!marvel_prior_proof_equal(s->active,k)){s->invalid=true;return false;}
 return true;
}
static inline bool marvel_prior_proof_run(MarvelPriorProofScope*s,void*ctx,MarvelPriorCapture capture,MarvelPriorCheck full,MarvelPriorCheck nested){
 if(!s||!ctx||!capture||!full||!nested)return false;
 if(s->running||s->active){s->invalid=true;return false;}
 MarvelPriorProofKey k={0},now={0};
 s->running=true;s->invalid=false;
 bool pre=capture(ctx,&k)&&full(ctx)&&capture(ctx,&now)&&marvel_prior_proof_equal(&k,&now)&&!s->invalid;
 if(!pre){s->active=NULL;s->running=false;s->invalid=false;return false;}
 s->active=&k;
 bool inner=nested(ctx);
 now=(MarvelPriorProofKey){0};
 bool stable=capture(ctx,&now)&&marvel_prior_proof_reuse(s,&now);
 s->active=NULL; /* No reuse during full postproof or after return. */
 bool post=full(ctx);
 now=(MarvelPriorProofKey){0};
 bool same=capture(ctx,&now)&&marvel_prior_proof_equal(&k,&now);
 bool result=inner&&stable&&post&&same&&!s->invalid;
 s->running=false;s->invalid=false;
 return result;
}
#endif
