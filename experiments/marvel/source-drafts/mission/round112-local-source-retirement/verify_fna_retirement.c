/* Host-only exact source lifecycle fixture. No NativeApp or guest owner. */
#include "marvel_source_fna_retirement.h"
#include "marvel_source_graphics_resources.h"
#include <SDL.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture {
 const MarvelSourceObjectCacheItem*enumeration[5];
 const void*anim,*texture,*video,*paris1,*paris2;
 MarvelSourceGraphicsResources graphics;
 MarvelSourceGraphicsResourceLink texture_link;
 uint64_t serial;
 bool authentic,initialized,uninit,disposed;
 unsigned values,reads,physical_dispose,manager_dispose,enter,leave,stack_clear,typed_clear,list_clear,dict_clear;
} Fixture;
static bool ids(void*u,uint64_t*out){Fixture*f=u;if(*out)return false;*out=++f->serial;return true;}
static bool phase(void*u,const MarvelSourceFnaRetirement*s,MarvelSourceFnaRetirePhase p,unsigned round,size_t i){
 Fixture*f=u;(void)i;
 if(!f->authentic||!s||s->phase!=p||s->round!=round||s->context!=77||s->ticket!=78||s->worker!=79||s->frame!=80)return false;
 switch(p){
 case MSFR_ENTER:assert(!s->locked);++f->enter;break;
 case MSFR_VALUE:assert(round==1&&s->locked);++f->values;break;
 case MSFR_UNINIT:assert(round==1&&s->current_value->object==f->paris1);break;
 case MSFR_STACK_CLEAR:++f->stack_clear;break;
 case MSFR_TYPED_CLEAR:assert(!s->manager->typed->stack.count);++f->typed_clear;break;
 case MSFR_DISPOSE_OBJECT:assert(!s->manager->typed->stack.count&&!s->manager->typed->loaded.count&&s->current_disposable->object==f->texture);break;
 case MSFR_DISPOSABLE_CLEAR:++f->list_clear;break;
 case MSFR_FNA_CLEAR:assert(!s->manager->cache->disposable_count);++f->dict_clear;break;
 case MSFR_LEAVE:assert(!s->manager->typed->stack.count&&!s->manager->typed->loaded.count&&!s->manager->cache->loaded_count);++f->leave;break;
 case MSFR_MANAGER_DISPOSE:assert(round==1&&s->manager->unload_visits==1&&!s->manager->disposed);++f->manager_dispose;break;
 case MSFR_DONE:assert(round==2&&s->manager->disposed&&!s->manager->weak);break;
 default:break;
 }
 return true;
}
static bool history(void*u,const MarvelSourceFnaRetirement*s){Fixture*f=u;return f->authentic&&s->manager->typed->loaded.count==5&&s->manager->typed->stack.count==6&&s->manager->cache->loaded_count==2&&s->manager->cache->disposable_count==1;}
static bool value(void*u,const MarvelSourceFnaRetirement*s,size_t i,const MarvelSourceObjectCacheItem**x){Fixture*f=u;return s->phase==MSFR_VALUE&&i<5&&!*x&&(*x=f->enumeration[i]);}
static bool klass(void*u,const MarvelSourceFnaRetirement*s,const MarvelSourceObjectCacheItem*x,bool*out){
 Fixture*f=u;if(s->current_value!=x)return false;*out=x->object==f->paris1||x->object==f->paris2;return true;
}
static bool initialized(void*u,const MarvelSourceFnaRetirement*s,const MarvelSourceObjectCacheItem*x,bool*out){
 Fixture*f=u;if(s->current_value!=x||(x->object!=f->paris1&&x->object!=f->paris2))return false;
 ++f->reads;*out=x->object==f->paris1&&f->initialized;return true;
}
static bool uninit(void*u,const MarvelSourceFnaRetirement*s,const MarvelSourceObjectCacheItem*x){
 Fixture*f=u;if(s->phase!=MSFR_UNINIT||x->object!=f->paris1||!f->initialized||f->uninit)return false;
 f->initialized=false;f->uninit=true;return true;
}
static bool uninit_owns(void*u,const MarvelSourceFnaRetirement*s,const MarvelSourceObjectCacheItem*x){
 Fixture*f=u;return s->phase==MSFR_UNINIT&&x->object==f->paris1&&f->uninit&&!f->initialized;
}
static bool stack_item(void*u,const MarvelSourceFnaRetirement*s,const MarvelSourceObjectCacheItem*x){
 Fixture*f=u;(void)s;return f->authentic&&x&&(!x->object?!strcmp(x->key,"menu/project/mainmenu"):true);
}
static bool graphics_scope(void*u,const MarvelSourceGraphicsResources*g,const void*x,uint64_t id,const MarvelSourceGraphicsResourceLink*l){
 Fixture*f=u;return f->authentic&&g==&f->graphics&&x==f->texture&&id==203&&l==&f->texture_link&&f->physical_dispose==1;
}
static bool dispose(void*u,const MarvelSourceFnaRetirement*s,const MarvelFnaObjectEntry*e){
 Fixture*f=u;if(s->phase!=MSFR_DISPOSE_OBJECT||e->kind!=MFNA_TEXTURE2D||e->object!=f->texture||e->identity!=203||f->physical_dispose)return false;
 /* Fixture-only genuine source event receipt and resource-reference
    removal. No real native Texture2D hardware disposal is simulated. */
 ++f->physical_dispose;
 if(!marvel_source_graphics_resources_remove_dispose(&f->graphics,e->object,e->identity,&f->texture_link,f,graphics_scope))return false;
 f->disposed=true;return true;
}
static bool disposed(void*u,const MarvelSourceFnaRetirement*s,const MarvelFnaObjectEntry*e){
 Fixture*f=u;return s->phase==MSFR_DISPOSE_OBJECT&&e->object==f->texture&&f->disposed&&!f->texture_link.self_reference&&f->texture_link.graphics_device==f->graphics.actual_device;
}
static bool release(void*u,const MarvelSourceFnaRetirement*s,const MarvelSourceObjectCacheItem*x){Fixture*f=u;(void)x;return s->complete&&f->authentic;}
int main(void){
 assert(!SDL_Init(0));
 Fixture f={.serial=1000,.authentic=true,.initialized=true};int proc=1,device=2,a=3,t=4,v=5,p1=6,p2=7;f.anim=&a;f.texture=&t;f.video=&v;f.paris1=&p1;f.paris2=&p2;
 MarvelSourceGameServices services={0};MarvelSourceFnaManagerRegistry reg={0};MarvelSourceFnaManager local={0},global={0};
 MarvelSourceFnaCache fc={0},gc={0};MarvelSourceObjectCache tc={0},gt={0};
 assert(marvel_source_game_services_ctor(&services,&proc,101,&f,ids));
 assert(marvel_source_fna_managers_cctor(&reg,&proc,9,&f,ids));
 assert(marvel_source_fna_manager_ctor(&global,&reg,&gc,&gt,&services,102,"Content"));
 assert(marvel_source_fna_manager_ctor(&local,&reg,&fc,&tc,&services,103,"Content"));
 assert(marvel_source_graphics_resources_ctor(&f.graphics,&device,204,9,&f.serial));
 assert(marvel_source_graphics_resources_add(&f.graphics,&t,203,&f.texture_link));
 MarvelSourceObjectCacheItem*item[6]={0};
 const char* keys[]={"animations/global/tribute/tribute","animations/global/tribute/tributetexture","videos/mci_introanimation","stage/a","stage/b","menu/project/mainmenu"};
 const char* names[]={"Tribute","TributeTexture","MCI_IntroAnimation","A","B","MainMenu"};
 const void* objs[]={&a,&t,&v,&p1,&p2};
 uint64_t objids[]={202,203,205,206,207};
 for(unsigned i=0;i<6;i++){
  assert(marvel_source_object_cache_begin(&tc,keys[i],names[i],10+i,&item[i]));
  if(i<5)assert(marvel_source_object_cache_publish(&tc,item[i],objs[i],objids[i],20+i));
 }
 /* Actual original FNA non-disposable Video does not enter IDisposable list. */
 assert(marvel_source_fna_publish(&fc,keys[2],&v,205,MFNA_VIDEO));
 assert(marvel_source_fna_publish(&fc,keys[1],&t,203,MFNA_TEXTURE2D));
 assert(fc.loaded_count==2&&fc.disposable_count==1&&marvel_source_fna_cache_owns_collections(&fc));
 assert(!marvel_source_fna_publish(&fc,"bad",&v,205,MFNA_VIDEO));
 const MarvelFnaObjectEntry*found=NULL;assert(marvel_source_fna_lookup(&fc,"VIDEOS/MCI_INTROANIMATION",&found)&&found&&found->kind==MFNA_VIDEO);
 /* Fixture explicit source Values order different from insertion. */
 f.enumeration[0]=item[2];f.enumeration[1]=item[4];f.enumeration[2]=item[0];f.enumeration[3]=item[3];f.enumeration[4]=item[1];
 MarvelSourceFnaRetireOps ops={&f,phase,history,value,klass,initialized,uninit,uninit_owns,stack_item,dispose,disposed,release};
 SDL_mutex*monitor=SDL_CreateMutex();assert(monitor);
 MarvelSourceFnaRetirement s={0};MarvelSourceFnaRetirement bad={0};
 f.authentic=false;assert(!marvel_source_fna_retirement_prepare(&bad,&reg,&local,monitor,&ops,&proc,77,78,79,80));f.authentic=true;assert(!marvel_source_fna_retirement_run(&bad));
 assert(!marvel_source_fna_manager_retire_empty(&reg,&local));
 assert(!marvel_source_fna_manager_finish_dispose(&reg,&local));
 assert(!marvel_source_graphics_resources_remove_dispose(&f.graphics,&t,203,&f.texture_link,&f,graphics_scope));
 assert(marvel_source_fna_retirement_prepare(&s,&reg,&local,monitor,&ops,&proc,77,78,79,80));
 assert(marvel_source_fna_retirement_run(&s));
 assert(f.enter==2&&f.leave==2&&f.values==5&&f.reads==2&&f.uninit&&f.physical_dispose==1&&f.disposed&&f.manager_dispose==1);
 assert(f.stack_clear==2&&f.typed_clear==2&&f.list_clear==2&&f.dict_clear==2);
 assert(s.uninit_count==1&&s.dispose_count==1&&s.detached_count==6&&local.disposed&&local.cache->disposed&&local.unload_visits==2&&local.dispose_visits==1&&!local.weak);
 assert(marvel_source_fna_manager_owns(&reg,&global,102));
 assert(!marvel_source_fna_manager_owns(&reg,&local,103));
 size_t count=0;assert(marvel_source_fna_manager_count(&reg,&count)&&count==1);
 assert(marvel_source_graphics_resources_count(&f.graphics,&count)&&count==0);
 assert(!marvel_source_fna_retirement_run(&s));
 f.authentic=false;assert(!marvel_source_fna_retirement_release_detached(&s));f.authentic=true;
 assert(marvel_source_fna_retirement_release_detached(&s)&&!s.detached_items&&!s.detached_count);
 assert(!marvel_source_fna_retirement_release_detached(&s));
 SDL_DestroyMutex(monitor);SDL_Quit();
 puts("PASS actual source retirement host fixture: 5 typed Values, 2 ParisObject Initialized, 1 virtual Uninit, 1 IDisposable, Video non-disposable, 2 virtual Unloads, global retained, 9 negatives");
}
