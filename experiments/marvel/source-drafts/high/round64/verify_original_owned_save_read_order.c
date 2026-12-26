#include "marvel_original_owned_save_read_order.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef struct F{char calls[16];unsigned n,seat;char fail;bool loaded;} F;
static bool op(F*f,char c){assert(f->n<15);f->calls[f->n++]=c;return f->fail!=c;}
static bool exists(void*u){return op(u,'e');}
static bool clear(void*u){return op(u,'c');}
static bool reset(void*u){return op(u,'r');}
static bool base(void*u,bool*out){F*f=u;if(!op(f,'b'))return false;*out=marvel_original_owned_save_read_player_match(0,f->seat);return true;}
static bool derived(void*u){return op(u,'d');}
static bool loaded(void*u,bool v){F*f=u;if(!op(f,'l'))return false;f->loaded=v;return true;}
static bool done(void*u){return op(u,'m');}
static bool final(void*u){return op(u,'f');}
static bool run(F*f,bool*out){MarvelOriginalOwnedSaveReadOrderOps o={f,exists,clear,reset,base,derived,loaded,done,final};return marvel_original_owned_save_read_order(&o,out);}
int main(void)
{
 for(unsigned seat=0;seat<4;seat++){
  F f={.seat=seat};bool out=false;
  assert(run(&f,&out)&&out==(seat==0)&&f.loaded==out);
  assert(!strcmp(f.calls,seat?"ecrblmf":"ecrbdlmf"));
 }
 const char*steps="ecrbdlmf";
 for(unsigned i=0;i<8;i++){F f={.fail=steps[i]};bool out=false;assert(!run(&f,&out)&&f.n==i+1&&!out);}
 F false_read={.seat=3,.fail='d'};bool out=true;assert(run(&false_read,&out)&&!out&&!strcmp(false_read.calls,"ecrblmf"));
 puts("actual owned source read order helper: 5 positive, 8 negative");
}
