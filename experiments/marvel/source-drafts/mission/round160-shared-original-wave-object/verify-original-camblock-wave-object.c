#include "marvel_original_camblock_wave_object.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalGameObject2d{int token;};
struct MarvelOriginalCameraBlockWaveObject{int token;};
static const MarvelOriginalGameObject2d object={1};
static const MarvelOriginalCameraBlockWaveObject typed={2};
typedef struct {bool castable,active,can_block,blocking;char calls[8];size_t n,fail_at;}Fixture;
static unsigned checks;
static bool visit(Fixture*f,char op){assert(f->n+1<sizeof f->calls);f->calls[f->n++]=op;f->calls[f->n]=0;return f->n!=f->fail_at;}
static bool cast(void*v,const MarvelOriginalGameObject2d*o,const MarvelOriginalCameraBlockWaveObject**out){Fixture*f=v;assert(o==&object);if(!visit(f,'t'))return false;*out=f->castable?&typed:NULL;return true;}
static bool active(void*v,const MarvelOriginalGameObject2d*o,bool*out){Fixture*f=v;assert(o==&object);if(!visit(f,'a'))return false;*out=f->active;return true;}
static bool can_block(void*v,const MarvelOriginalCameraBlockWaveObject*o,bool*out){Fixture*f=v;assert(o==&typed);if(!visit(f,'c'))return false;*out=f->can_block;return true;}
static bool blocking(void*v,const MarvelOriginalCameraBlockWaveObject*o,bool*out){Fixture*f=v;assert(o==&typed);if(!visit(f,'b'))return false;*out=f->blocking;return true;}
static const MarvelOriginalCamBlockWaveObjectOps good={cast,active,can_block,blocking};
static void expect(Fixture f,const MarvelOriginalCamBlockWaveObjectOps*ops,const MarvelOriginalGameObject2d*o,const char*trace,bool ok,bool initial,bool expected){bool result=initial;assert(marvel_original_camblock_should_count_wave_object(ops,&f,o,&result)==ok);assert(!strcmp(f.calls,trace));assert(result==expected);++checks;}
int main(void){
 for(unsigned mask=0;mask<16;++mask){
  Fixture f={.castable=(mask&1)!=0,.active=(mask&2)!=0,.can_block=(mask&4)!=0,.blocking=(mask&8)!=0};
  const char*trace=!f.castable?"t":f.active?"tab":f.can_block?"tacb":"tac";
  bool want=f.castable&&(f.active||f.can_block)&&f.blocking;
  expect(f,&good,NULL,"",true,true,false);expect(f,&good,&object,trace,true,!want,want);
  for(size_t i=1;i<=strlen(trace);++i){char prefix[8]={0};memcpy(prefix,trace,i);f.fail_at=i;expect(f,&good,&object,prefix,false,true,true);expect(f,&good,&object,prefix,false,false,false);}
 }
 Fixture f={.castable=true,.active=true,.blocking=true};MarvelOriginalCamBlockWaveObjectOps ops=good;
 expect(f,NULL,NULL,"",true,true,false);expect(f,NULL,&object,"",false,true,true);
 assert(!marvel_original_camblock_should_count_wave_object(&good,&f,&object,NULL));assert(f.n==0);++checks;
 ops.as_wave_object=NULL;expect(f,&ops,&object,"",false,true,true);
 ops=good;ops.get_active=NULL;expect(f,&ops,&object,"t",false,true,true);
 f.castable=false;expect(f,&ops,&object,"t",true,true,false);
 f.castable=true;ops=good;ops.get_can_block_when_inactive=NULL;expect(f,&ops,&object,"tab",true,false,true);
 f.active=false;expect(f,&ops,&object,"ta",false,true,true);
 ops=good;ops.get_is_blocking_wave_completion=NULL;expect(f,&ops,&object,"tac",true,true,false);
 f.can_block=true;expect(f,&ops,&object,"tac",false,true,true);
 printf("PASS %u shared wave-object checks\n",checks);return 0;
}
