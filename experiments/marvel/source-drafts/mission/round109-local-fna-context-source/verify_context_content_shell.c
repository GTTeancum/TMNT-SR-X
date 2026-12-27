/* Isolated host source callback fixture. Actual original GameSettings
   typed entry and native registry structs, no source worker or guest. */
#include "marvel_stage01_native_boot_registry.h"
#include "marvel_product_context_state.h"
#include "marvel_stage01_product_global_services.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* These cannot execute with fixture's explicit null shared source state. */
bool marvel_product_context_state_owns_boot(const MarvelProductContextState*s,const struct MarvelStage01NativeBootRuntime*b,const struct MarvelProductGlobalServices*g){assert(!"actual process not fixture");return false;}
bool marvel_product_global_services_identity_begin(MarvelProductGlobalServices*g){assert(!"actual process not fixture");return false;}
bool marvel_product_global_services_identity_end(MarvelProductGlobalServices*g){assert(!"actual process not fixture");return false;}
bool marvel_product_context_state_register(MarvelProductContextState*s,uint64_t a,uint64_t b,uint64_t c,MarvelSourceBootKind k,const void*p){assert(!"actual process not fixture");return false;}
typedef struct F {MarvelStage01NativeBootRegistry r;MarvelBootContextManager m;MarvelStage01NativeBootSession *session;MarvelSourceBootFrontendFields *fields;uint64_t serial;unsigned worker_calls;} F;
static bool global(void*u,const MarvelSourceBootFrontendFields*f,MarvelCookedBytes e,uint64_t g){F*x=u;return f==x->fields&&e.data&&e.size&&g==77;}
static bool worker(void*u,uint64_t w,const MarvelBootContextRequest*q){F*x=u;return w==x->m.worker&&q->ticket==x->m.next.ticket&&q->target==x->m.next.target&&q->type.data==x->m.next.type.data;}
static bool channel(void*u,unsigned c){assert(!"fixture never Uninit");return false;}
static bool retire(void*u,MarvelSourceBootKind k,uint64_t id,const void*p){assert(!"fixture never retire");return false;}
static bool enter(void*u,uint64_t a,uint64_t b,MarvelCookedBytes c,const void*p){assert(!"fixture never Init");return false;}
static bool ready(void*u,uint64_t a,const void*p){assert(!"fixture never ready");return false;}
static bool draw(void*u,uint64_t a,const uint8_t b[4]){assert(!"fixture never draw");return false;}
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){
 assert(argc==2);MarvelCookedBytes b=file(argv[1]);MarvelSourceBootFrontendFields fields={0};assert(marvel_source_boot_frontend_fields_read(b,&fields)&&fields.entry.size);
 for(unsigned mode=0;mode<5;++mode){
  F f={.fields=&fields,.serial=100};f.session=calloc(1,sizeof*f.session);assert(f.session);
  MarvelBootContextRequest q={.target=MARVEL_BOOT_LOGO,.ticket=19,.initial=true,.type=fields.entry};f.m.next=q;f.m.request_pending=true;f.m.worker=9;
  MarvelStage01NativeBootRegistryOps ops={.ctx=&f,.owns_actual_global=global,.owns_actual_loader_worker=worker,.source_network_set_channel=channel,.source_context_content_retired=retire,.enter_actual_main=enter,.owns_actual_main_ready=ready,.main_context_fade_in=ready,.draw_context_clear=draw};
  assert(marvel_stage01_native_boot_registry_prepare(&f.r,&ops,&f.m,f.session,&fields,b,77,&f.serial));
  MarvelStage01NativeBootContextInfo*shell=NULL;uint64_t out=0;int real_fixture_content=1;
  if(mode==0){assert(!marvel_stage01_native_boot_registry_register(&f.r,&q,9,NULL,&out)&&f.r.failed&&!out&&!f.r.count);}
  else{
   assert(marvel_stage01_native_boot_registry_begin_content(&f.r,&q,9,&shell)&&shell==f.r.current&&shell==f.r.records&&f.r.count==1&&shell->id==101&&shell->content_shell&&!shell->content_assigned&&!shell->source_content_path.size&&!shell->actual_source_object&&!shell->registered&&!shell->loaded&&!shell->source_content_manager);
   assert(!marvel_stage01_native_boot_registry_owns_registered(&f.r,MARVEL_BOOT_LOGO,shell->id,q.ticket));
   if(mode==1){assert(!marvel_stage01_native_boot_registry_register(&f.r,&q,9,NULL,&out)&&f.r.failed&&!shell->registered);}
   else if(mode==2){MarvelBootContextRequest wrong=q;wrong.ticket++;assert(!marvel_stage01_native_boot_registry_finish_content(&f.r,&wrong,shell,&real_fixture_content,200)&&f.r.failed&&!shell->content_assigned);}
   else{
    assert(marvel_stage01_native_boot_registry_finish_content(&f.r,&q,shell,&real_fixture_content,200)&&shell->content_assigned&&!shell->registered&&!shell->actual_source_object&&shell->source_content_path.data==q.type.data&&shell->source_content_manager==&real_fixture_content);
    if(mode==3){assert(!marvel_stage01_native_boot_registry_finish_content(&f.r,&q,shell,&real_fixture_content,200)&&f.r.failed);}
    else{assert(marvel_stage01_native_boot_registry_register(&f.r,&q,9,NULL,&out)&&out==101&&f.r.count==1&&f.r.current==shell&&shell->actual_source_object==&f.session->logo&&shell->source_content_manager==&real_fixture_content&&shell->registered&&!shell->loaded&&!shell->base_init&&f.serial==101);}
   }
  }
  free(f.session);
 }
 free((void*)b.data);puts("Actual typed source entry; explicit fixture ContextInfo shell then Content/Path then same source object store: 1+/4 negatives, no Init/worker/guest proof");
}
