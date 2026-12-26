/* Source call-order fixture only; no fake native Stage or selected player. */
#include "marvel_gameinfo_scene_reset_order.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {
 char calls[16];unsigned n,fail;
 bool editor,shaking,scene,camera,clear;
} Test;
static bool call(Test*t,char c){assert(t->n<sizeof t->calls-1);t->calls[t->n++]=c;return t->n!=t->fail;}
static bool gameinfo(void*u){return call(u,'g');}
static bool editor(void*u,bool*v){Test*t=u;if(!call(t,'e'))return false;*v=t->editor;return true;}
static bool active(void*u){return call(u,'a');}
static bool settings(void*u,bool*v){Test*t=u;if(!call(t,'s'))return false;*v=t->shaking;return true;}
static bool scene(void*u,bool v){Test*t=u;if(!call(t,'w'))return false;t->scene=v;return true;}
static bool camera(void*u,bool v){Test*t=u;if(!call(t,'c'))return false;t->camera=v;return true;}
static bool clear(void*u){Test*t=u;if(!call(t,'x'))return false;t->clear=true;return true;}
static MarvelGameInfoSceneResetOrder order(Test*t)
{return (MarvelGameInfoSceneResetOrder){t,gameinfo,editor,active,settings,scene,camera,clear};}
static void positive(bool e,bool s,const char*seq)
{
 Test t={.editor=e,.shaking=s,.scene=true,.camera=true};
 MarvelGameInfoSceneResetOrder o=order(&t);
 assert(marvel_gameinfo_scene_reset_order(&o));assert(!strcmp(t.calls,seq));
 if(e){assert(t.scene&&t.camera&&!t.clear);}
 else {assert(t.scene==!s&&t.camera==!s&&t.clear==!s);}
}
int main(void)
{
 positive(true,true,"ge");positive(true,false,"ge");
 positive(false,true,"geaswc");positive(false,false,"geaswcx");
 /* Actual reached failure prevents every later source operation. */
 const char seq[]="geaswcx";
 for(unsigned i=1;i<=7;i++){
   Test t={.fail=i};MarvelGameInfoSceneResetOrder o=order(&t);
   assert(!marvel_gameinfo_scene_reset_order(&o)&&t.n==i&&!strncmp(t.calls,seq,i));
   assert(!t.clear);assert(t.scene==(i>5));assert(t.camera==(i>6));
 }
 for(unsigned i=1;i<=2;i++){
   Test t={.editor=true,.fail=i};MarvelGameInfoSceneResetOrder o=order(&t);
   assert(!marvel_gameinfo_scene_reset_order(&o)&&t.n==i&&!t.scene&&!t.camera&&!t.clear);
 }
 Test t={0};MarvelGameInfoSceneResetOrder o=order(&t);o.camera_list_store=NULL;
 assert(!marvel_gameinfo_scene_reset_order(&o)&&!t.n&&!marvel_gameinfo_scene_reset_order(NULL));
 puts("original SceneReset order: 4 positive cases, 11 negative cases PASS");return 0;
}
