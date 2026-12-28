#include "marvel_original_scene_reset_settings.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;typedef MarvelOriginalScreenVec2 V2;
typedef struct F{
 int id[24];bool own,editor,has_shader,null_data,disable,missing_simple,missing_overlay;unsigned camera_count,iter,opened,closed,propagates,clears,scene_stores,shader_reads,shader_writes,data_writes,ambient_writes,color_reads,playfield_reads,renderer_reads,simple_reads,audio_writes,used,fail;Ref shader;
 MarvelOriginalCameraResetOps clear;
 char trace[160];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns_scene(void*v,Ref s){F*f=v;return f->own&&eq(s,ref(f,0));}
static bool owns_reset(void*v,const MarvelOriginalSceneResetSettingsRef*r){F*f=v;return owns_scene(v,r->scene)&&eq(r->actual_reset_occurrence,ref(f,1));}
static bool owns_camera(void*v,Ref c){F*f=v;return f->own&&(eq(c,ref(f,4))||eq(c,ref(f,5)));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool scene_disable(void*v,Ref s,bool x){F*f=v;assert(owns_scene(v,s)&&x==f->disable);if(!visit(f,'S'))return false;f->scene_stores++;return true;}
static bool camera_list(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,2);return visit(f,'L');}
static bool en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,2)));if(!visit(f,'E'))return false;f->opened++;f->iter=0;*out=ref(f,3);return true;}
static bool next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,3)));*out=f->iter++<f->camera_count;return visit(f,'n');}
static bool current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,3))&&f->iter>=1&&f->iter<=2);*out=ref(f,3+(int)f->iter);return visit(f,'c');}
static bool dispose(void*v,Ref e){F*f=v;assert(eq(e,ref(f,3)));f->closed++;return visit(f,'D');}
static bool camera_disable(void*v,Ref c,bool x){F*f=v;assert(owns_camera(v,c)&&x==f->disable);if(!visit(f,'d'))return false;f->propagates++;return true;}
static bool zero(void*v,V2*out){*out=(V2){0};return visit(v,'0');}
static bool shake_offset(void*v,Ref c,V2 x){assert(owns_camera(v,c)&&!x.x&&!x.y);return visit(v,'k');}
static bool shake_timer(void*v,Ref c,MarvelOriginalCameraFloatField field,float x){F*f=v;assert(owns_camera(v,c)&&field==MARVEL_ORIGINAL_CAMERA_SHAKE_TIMER_1EA8&&!x);if(!visit(f,'t'))return false;f->clears++;return true;}
static bool bind_clear(void*v,Ref c,const MarvelOriginalCameraResetOps**out){F*f=v;assert(owns_camera(v,c));*out=&f->clear;return visit(f,'b');}
static MarvelOriginalSceneShakeOps shake(F*f){f->clear=(MarvelOriginalCameraResetOps){.ctx=f,.owns_camera=owns_camera,.vector2_zero=zero,.set_shake_offset=shake_offset,.write_float_field=shake_timer};return (MarvelOriginalSceneShakeOps){f,owns_scene,scene_disable,camera_list,en,next,current,dispose,camera_disable,bind_clear};}
static bool pf(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,6+(int)f->playfield_reads++);return visit(f,'p');}
static bool overlay(void*v,Ref r,MarvelOriginalSceneAmbientOverlay k,Ref*out){F*f=v;assert(eq(r,ref(f,6+k))&&(unsigned)k==f->ambient_writes);*out=f->missing_overlay?(Ref){0}:ref(f,8+k);return visit(f,k?'f':'b');}
static bool ambient_color(void*v,Ref r,MarvelOriginalCameraColor c){F*f=v;assert(eq(r,ref(f,8+(int)f->ambient_writes))&&c.r==0&&c.g==0&&c.b==0&&c.a==0);if(!visit(f,'A'))return false;f->ambient_writes++;return true;}
static MarvelOriginalSceneAmbientOps ambient(F*f){return (MarvelOriginalSceneAmbientOps){f,owns_scene,pf,overlay,ambient_color};}
static bool speed(void*v,Ref s,float x){assert(owns_scene(v,s)&&x==1.0f);return visit(v,'s');}
static bool freeze(void*v,Ref s,float x){assert(owns_scene(v,s)&&x==0.0f);return visit(v,'z');}
static bool tiles(void*v,Ref s,bool x){assert(owns_scene(v,s)&&!x);return visit(v,'i');}
static bool tile_speed(void*v,Ref s,bool x){assert(owns_scene(v,s)&&!x);return visit(v,'j');}
static bool context(void*v,Ref*out){F*f=v;*out=ref(f,10);return visit(f,'K');}
static bool editor(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,10)));*out=f->editor;return visit(f,'e');}
static bool main_shader(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));f->shader_reads++;*out=f->shader;return visit(f,'m');}
static bool renderer(void*v,Ref*out){F*f=v;f->renderer_reads++;*out=ref(f,11);return visit(f,'R');}
static bool simple(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,11)));f->simple_reads++;*out=f->missing_simple?(Ref){0}:ref(f,12);return visit(f,'q');}
static bool set_shader(void*v,Ref s,Ref r){F*f=v;assert(owns_scene(v,s));if(!visit(f,'M'))return false;f->shader=r;f->shader_writes++;return true;}
static bool data(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,f->shader)&&r.object);*out=f->null_data?(Ref){0}:ref(f,13);return visit(f,'C');}
static bool set_data(void*v,Ref s,Ref r){F*f=v;assert(owns_scene(v,s)&&eq(r,f->null_data?(Ref){0}:ref(f,13)));if(!visit(f,'W'))return false;f->data_writes++;return true;}
static bool transparent(void*v,MarvelOriginalCameraColor*out){F*f=v;*out=(MarvelOriginalCameraColor){0};f->color_reads++;return visit(f,'T');}
static bool audio(void*v,Ref*out){F*f=v;*out=ref(f,14);return visit(f,'O');}
static bool dim(void*v,Ref r,float x){F*f=v;assert(eq(r,ref(f,14))&&x==1.0f);if(!visit(f,'o'))return false;f->audio_writes++;return true;}
static MarvelOriginalSceneResetSettingsOps ops(F*f){f->shader=f->has_shader?ref(f,15):(Ref){0};return (MarvelOriginalSceneResetSettingsOps){f,owns_reset,speed,freeze,tiles,tile_speed,context,editor,main_shader,renderer,simple,set_shader,data,set_data,transparent,audio,dim};}
static MarvelOriginalRepresentativeResult run(F*f){MarvelOriginalSceneResetSettingsOps o=ops(f);MarvelOriginalSceneShakeOps s=shake(f);MarvelOriginalSceneAmbientOps a=ambient(f);MarvelOriginalSceneResetSettingsRef r={ref(f,0),ref(f,1)};return marvel_original_scene_reset_settings(&r,&o,&s,&a);}
static unsigned test(F seed,const char*trace){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s expected=%s\n",f.trace,trace);assert(false);}
 assert(f.scene_stores==1&&f.propagates==f.camera_count&&!f.clears&&f.opened==1&&f.closed==1&&f.ambient_writes==2&&f.color_reads==2&&f.playfield_reads==2&&f.audio_writes==1&&f.shader_writes==(unsigned)!f.editor&&f.data_writes==(unsigned)!f.editor&&f.renderer_reads==(unsigned)(!f.editor&&!f.has_shader));
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.opened==x.closed&&!x.audio_writes);n++;}
 return n;
}
int main(void){
 unsigned n=test((F){.own=true,.camera_count=2,.has_shader=true},"szSLEncdncdnDijKemMmCWTpbATpfAOo");
 n+=test((F){.own=true,.camera_count=1,.null_data=true},"szSLEncdnDijKemRqMmCWTpbATpfAOo");
 n+=test((F){.own=true,.editor=true},"szSLEnDijKeTpbATpfAOo");
 F f={.own=true,.disable=true,.camera_count=2};MarvelOriginalSceneShakeOps s=shake(&f);
 assert(marvel_original_scene_set_disable_camera_shake(ref(&f,0),&s,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"SLEncdncdnDLEncb0ktncb0ktnD")&&f.opened==2&&f.closed==2&&f.clears==2);n++;
 unsigned shake_calls=f.used;
 for(unsigned i=1;i<=shake_calls;i++){F x={.own=true,.disable=true,.camera_count=2,.fail=i};s=shake(&x);assert(marvel_original_scene_set_disable_camera_shake(ref(&x,0),&s,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.opened==x.closed);n++;}
 f=(F){.own=true,.missing_simple=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.shader_writes==1&&f.shader_reads==2&&!f.data_writes&&!f.ambient_writes);n++;
 f=(F){.own=true,.editor=true,.missing_overlay=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.ambient_writes&&!f.audio_writes);n++;
 f=(F){.own=true};MarvelOriginalSceneResetSettingsOps o=ops(&f);s=shake(&f);MarvelOriginalSceneAmbientOps a=ambient(&f);MarvelOriginalSceneResetSettingsRef r={ref(&f,0),ref(&f,1)};r.actual_reset_occurrence.lifetime++;assert(marvel_original_scene_reset_settings(&r,&o,&s,&a)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original shared Scene.Reset settings cases\n",n);
}
