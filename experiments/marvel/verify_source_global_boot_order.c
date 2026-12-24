/* HOST original typed settings + explicit fixture global service receipts.
 * Tests actual source operation ordering, not actual platform/global boot. */
#include "marvel_stage01_source_global_boot_order.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct Fixture {
    MarvelSourceGlobalBootOrder b;
    MarvelCookedBytes engine,game;
    unsigned last,preload;
    bool first,saw_queue;
} Fixture;
static bool settings(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){
    Fixture*f=u;return gen==1&&e.data==f->engine.data&&e.size==f->engine.size&&g.data==f->game.data&&g.size==f->game.size;
}
static bool visit(void*u,MarvelSourceGlobalBootStep s,uint64_t*out){
    Fixture*f=u;assert((f->first||s>f->last)&&out);f->first=false;f->last=(unsigned)s;
    if(s==MARVEL_GLOBAL_INITIAL_CONTEXT){
        assert(f->b.queue_in_flight&&!f->b.start_returned);
        assert(marvel_source_global_boot_owns(&f->b,&f->b.fields,f->engine,1));
        assert(!marvel_source_global_boot_loader_allowed(&f->b));f->saw_queue=true;
    }
    if(s==MARVEL_GLOBAL_ATTACK_LIST)assert(f->saw_queue&&!f->b.start_returned);
    assert(s!=MARVEL_GLOBAL_MULTI_SAVE_ACHIEVEMENT_INIT&&s!=MARVEL_GLOBAL_MULTI_SAVE_REQUEST_LOAD);
    *out=(uint64_t)s+1;return true;
}
static bool owns(void*u,MarvelSourceGlobalBootStep s,uint64_t id){(void)u;return id==(uint64_t)s+1;}
static bool branches(void*u,bool*online,size_t*debug){(void)u;*online=true;*debug=0;return true;}
static bool packs(void*u,bool*out){(void)u;*out=true;return true;}
static bool preload(void*u,unsigned*out){Fixture*f=u;*out=f->preload;return true;}
static bool epoch(void*u,uint64_t g){(void)u;return g==1;}
static MarvelCookedBytes file(const char*p){
    FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
    void*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
    assert(argc==3);Fixture f={.engine=file(argv[1]),.game=file(argv[2]),.first=true};
    MarvelSourceGlobalBootOps o={&f,settings,visit,owns,branches,packs,preload,epoch};
    assert(marvel_source_global_boot_prepare(&f.b,&o,f.engine,f.game,1)&&f.b.engine_fields.save_slots==1);
    assert(!marvel_source_global_boot_owns(&f.b,&f.b.fields,f.engine,1));
    assert(marvel_source_global_boot_start(&f.b)&&f.b.start_returned&&f.b.initializing&&f.saw_queue);
    assert(marvel_source_global_boot_loader_allowed(&f.b)&&f.b.receipts[MARVEL_GLOBAL_CHARACTER_MANAGER]);
    bool finished;f.preload=62;assert(marvel_source_global_boot_finish_init(&f.b,&finished)&&!finished&&!f.b.initialized);
    f.preload=63;assert(marvel_source_global_boot_finish_init(&f.b,&finished)&&finished&&f.b.initialized&&!f.b.initializing);
    assert(marvel_source_global_boot_finish_init(&f.b,&finished)&&!finished);
    free((void*)f.engine.data);free((void*)f.game.data);
    puts("PASS actual typed original Engine/Game + source StartInit order fixture; queue before combat tail, source preload63 only (HOST fixture)");
}
