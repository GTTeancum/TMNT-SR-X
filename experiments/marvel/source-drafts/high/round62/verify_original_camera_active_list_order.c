#include "marvel_original_camera_active_list_order.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture{char calls[16];size_t n;char fail_at;bool active,member,adjusted,cleared;} Fixture;
static bool visit(Fixture*f,char c){assert(f->n<sizeof(f->calls)-1);f->calls[f->n++]=c;return f->fail_at!=c;}
static bool invalidate(void*u){return visit(u,'i');}
static bool store(void*u,bool v){Fixture*f=u;if(!visit(f,'s'))return false;f->active=v;return true;}
static bool contains(void*u,bool*out){Fixture*f=u;if(!visit(f,'c')||!f->active)return false;*out=f->member;return true;}
static bool add(void*u){Fixture*f=u;bool present;if(!visit(f,'a')||!contains(f,&present))return false;if(!present)f->member=true;f->adjusted=true;return true;}
static bool clear(void*u){Fixture*f=u;if(!visit(f,'t')||f->active)return false;f->cleared=true;return true;}
static bool remove_camera(void*u){Fixture*f=u;if(!visit(f,'r')||f->active||!f->cleared)return false;f->member=false;f->adjusted=true;return true;}
static bool run(Fixture*f,bool active){MarvelOriginalCameraActiveListOrderOps o={f,invalidate,store,contains,add,clear,remove_camera};return marvel_original_camera_active_list_order(&o,active);}
int main(void)
{
 Fixture f={0};
 assert(run(&f,true)&&!strcmp(f.calls,"iscac")&&f.active&&f.member&&f.adjusted&&!f.cleared);
 f=(Fixture){.member=true};assert(run(&f,true)&&!strcmp(f.calls,"isc")&&f.active&&f.member&&!f.adjusted);
 f=(Fixture){.active=true,.member=true};assert(run(&f,false)&&!strcmp(f.calls,"istr")&&!f.active&&!f.member&&f.adjusted&&f.cleared);
 f=(Fixture){0};assert(run(&f,false)&&!strcmp(f.calls,"istr")&&f.adjusted&&f.cleared);
 f=(Fixture){.fail_at='i'};assert(!run(&f,true)&&!strcmp(f.calls,"i")&&!f.active);
 f=(Fixture){.fail_at='s'};assert(!run(&f,true)&&!strcmp(f.calls,"is")&&!f.active);
 f=(Fixture){.fail_at='c'};assert(!run(&f,true)&&!strcmp(f.calls,"isc")&&f.active&&!f.member);
 f=(Fixture){.fail_at='a'};assert(!run(&f,true)&&!strcmp(f.calls,"isca")&&!f.member&&!f.adjusted);
 f=(Fixture){.active=true,.member=true,.fail_at='t'};assert(!run(&f,false)&&!strcmp(f.calls,"ist")&&!f.active&&f.member&&!f.adjusted);
 f=(Fixture){.active=true,.member=true,.fail_at='r'};assert(!run(&f,false)&&!strcmp(f.calls,"istr")&&f.cleared&&f.member&&!f.adjusted);
 assert(!marvel_original_camera_active_list_order(NULL,false));
 puts("source Camera.Active list order: 4 positive, 7 negative");
}
