#include "marvel_synchronous_prior_proof.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
enum Fault { GOOD,CAPTURE_FAIL,PRE_FAIL,POST_FAIL,PRE_MUTATION,POST_MUTATION,NEST_FAIL,REENTRY,WRONG_POINTER,WRONG_WORD,NEST_MUTATION,POST_CAPTURE_FAIL };
typedef struct T { MarvelPriorProofKey key; MarvelPriorProofScope scope; int tokens[48],other; unsigned fulls,nests,captures,slot; enum Fault fault; } T;
static bool capture(void *v,MarvelPriorProofKey *out){T*t=v;++t->captures;if(t->fault==CAPTURE_FAIL||(t->fault==POST_CAPTURE_FAIL&&t->nests))return false;*out=t->key;return true;}
static bool full(void *v){T*t=v;++t->fulls;assert(!t->scope.active);if((t->fault==PRE_FAIL&&t->fulls==1)||(t->fault==POST_FAIL&&t->fulls==2))return false;if((t->fault==PRE_MUTATION&&t->fulls==1)||(t->fault==POST_MUTATION&&t->fulls==2))++t->key.words[0];return true;}
static bool nested(void *v){T*t=v;++t->nests;assert(t->scope.running&&t->scope.active);MarvelPriorProofKey q=t->key;assert(marvel_prior_proof_reuse(&t->scope,&q));switch(t->fault){case NEST_FAIL:return false;case REENTRY:assert(!marvel_prior_proof_run(&t->scope,t,capture,full,nested));return true;case WRONG_POINTER:q.pointers[t->slot]=&t->other;assert(!marvel_prior_proof_reuse(&t->scope,&q));return true;case WRONG_WORD:++q.words[t->slot];assert(!marvel_prior_proof_reuse(&t->scope,&q));return true;case NEST_MUTATION:++t->key.words[t->slot];return true;default:return true;}}
static void reset(T*t,enum Fault f,unsigned i){*t=(T){0};t->fault=f;t->slot=i;for(unsigned j=0;j<48;++j){t->key.pointers[j]=&t->tokens[j];t->key.words[j]=10+j;}}
static void clean(T*t){assert(!t->scope.running&&!t->scope.active&&!t->scope.invalid);assert(!marvel_prior_proof_reuse(&t->scope,&t->key));assert(!t->scope.running&&!t->scope.active&&!t->scope.invalid);}
static void success(T*t){t->fault=GOOD;t->fulls=t->nests=t->captures=0;assert(marvel_prior_proof_run(&t->scope,t,capture,full,nested));assert(t->fulls==2&&t->nests==1);clean(t);}
int main(void){T t;reset(&t,GOOD,0);clean(&t);success(&t);unsigned negatives=0;for(enum Fault f=CAPTURE_FAIL;f<=POST_CAPTURE_FAIL;++f){unsigned n=(f==WRONG_POINTER||f==WRONG_WORD||f==NEST_MUTATION)?48:1;for(unsigned i=0;i<n;++i){reset(&t,f,i);assert(!marvel_prior_proof_run(&t.scope,&t,capture,full,nested));if(f==CAPTURE_FAIL||f==PRE_FAIL||f==PRE_MUTATION)assert(!t.nests);clean(&t);success(&t);negatives++;}}printf("synchronous actual header %u prior-proof negatives PASS; host fixture only\n",negatives);return 0;}
