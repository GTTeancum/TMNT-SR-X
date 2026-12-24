/* HOST fixture checks actual native ContextInfo record identity and
 * rejects registration-only source completion. No actual source class
 * init, global boot, user input or guest reported by this test. */
#include "marvel_stage01_native_boot_registry.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture {MarvelStage01NativeBootRegistry r;MarvelBootContextManager m;MarvelStage01NativeBootSession s;
    MarvelSourceBootFrontendFields fields;MarvelCookedBytes engine;uint64_t serial;} Fixture;
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool globals(void*u,const MarvelSourceBootFrontendFields*f,MarvelCookedBytes e,uint64_t g){
    Fixture*x=u;return f==&x->fields&&e.data==x->engine.data&&e.size==x->engine.size&&g==1;
}
static bool worker(void*u,uint64_t w,const MarvelBootContextRequest*q){Fixture*x=u;return w==5&&q->ticket==x->m.next.ticket;}
static bool network(void*u,unsigned n){(void)u;(void)n;assert(0);return false;}
static bool retired(void*u,MarvelSourceBootKind k,uint64_t id,const void*o){(void)u;(void)k;(void)id;(void)o;assert(0);return false;}
static bool main_(void*u,uint64_t id,uint64_t t,MarvelCookedBytes b,const void*o){(void)u;(void)id;(void)t;(void)b;(void)o;assert(0);return false;}
static bool main_ready(void*u,uint64_t id,const void*o){(void)u;(void)id;(void)o;assert(0);return false;}
static bool draw(void*u,uint64_t id,const uint8_t c[4]){(void)u;(void)id;(void)c;assert(0);return false;}
int main(void){
    Fixture x={.serial=10};x.fields=(MarvelSourceBootFrontendFields){.ready=true,.entry=key("actual fixture source logo type")};
    x.engine=key("fixture source engine");
    x.m=(MarvelBootContextManager){.request_pending=true,.worker=5,.next={.ticket=7,.target=MARVEL_BOOT_LOGO,.type=x.fields.entry,.initial=true}};
    MarvelStage01NativeBootRegistryOps o={&x,globals,worker,network,retired,main_,main_ready,main_ready,draw};
    assert(marvel_stage01_native_boot_registry_prepare(&x.r,&o,&x.m,&x.s,&x.fields,x.engine,1,&x.serial));
    uint64_t id=0;
    assert(marvel_stage01_native_boot_registry_register(&x.r,&x.m.next,5,NULL,&id)&&id==11);
    assert(x.r.current->actual_source_object==&x.s.logo);
    assert(marvel_stage01_native_boot_registry_owns_registered(&x.r,MARVEL_BOOT_LOGO,id,7));
    assert(!marvel_stage01_native_boot_registry_owns_loaded(&x.r,MARVEL_BOOT_LOGO,id,7));
    assert(marvel_stage01_native_boot_registry_owns_initial(&x.r,id,7));
    assert(marvel_stage01_native_boot_registry_base_init(&x.r,id));
    assert(!marvel_stage01_native_boot_registry_owns_loaded(&x.r,MARVEL_BOOT_LOGO,id,7));
    /* Registration and empty base Init are insufficient without actual
     * source subtype Init/visual owner. */
    assert(!marvel_stage01_native_boot_registry_finish_load(&x.r,id)&&x.r.failed);
    puts("PASS source registry actual object identity; early registration/empty base Init cannot claim source-loaded (HOST fixture)");
}
