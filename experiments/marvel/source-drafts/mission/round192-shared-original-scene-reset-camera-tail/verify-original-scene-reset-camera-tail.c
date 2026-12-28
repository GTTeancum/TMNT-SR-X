#include "marvel_original_scene_reset_camera_tail.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef MarvelOriginalScreenVec3 V3;
typedef struct F {
 MarvelOriginalCameraComposition derived; /* actual derived owner at same abstract address */
 MarvelOriginalCameraUpdateOps base;bool own,hud,deny_binding,bad_binding,unknown;
 int id[20];unsigned count,index,entered,disposed,started,posted,editor_clear,force_true,force_false,layouts,used,fail,binds;
 char trace[256];
} F;
static Ref ref(F*f,int n){return (Ref){&f->id[n],(uint64_t)n+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool owns_scene(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,0));}
static bool owns_tail(void*v,const MarvelOriginalSceneResetCameraTailRef*r){F*f=v;return owns_scene(v,r->scene)&&eq(r->actual_reset_occurrence,ref(f,1));}
static bool owns_base(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,2));}
static bool owns_derived(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,3));}
static bool body(void*v,Ref r,MarvelOriginalCameraMethodBody b){(void)b;return owns_derived(v,r);}
static bool cameras(void*v,Ref scene,Ref*out){F*f=v;assert(owns_scene(v,scene));*out=ref(f,4);return visit(f,'L');}
static bool enumer(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,4)));if(!visit(f,'E'))return false;f->entered++;*out=ref(f,5);return true;}
static bool next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,5)));*out=f->index++<f->count;return visit(f,'n');}
static bool current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,5))&&f->index>=1&&f->index<=2);*out=ref(f,1+(int)f->index);return visit(f,'c');}
static bool dispose(void*v,Ref e){F*f=v;assert(eq(e,ref(f,5)));f->disposed++;return visit(f,'D');}
static bool force_true(void*v,Ref c,bool b){F*f=v;assert((owns_base(v,c)||owns_derived(v,c))&&b);if(!visit(f,'F'))return false;f->force_true++;return true;}
static bool force_false(void*v,Ref c,bool b){F*f=v;assert((owns_base(v,c)||owns_derived(v,c))&&!b);if(!visit(f,'f'))return false;f->force_false++;return true;}
static bool binding(void*v,Ref c,MarvelOriginalSceneResetCameraBinding*out){F*f=v;assert(owns_base(v,c)||owns_derived(v,c));if(!visit(f,'B'))return false;f->binds++;
 *out=(MarvelOriginalSceneResetCameraBinding){.camera=f->bad_binding?ref(f,9):c,.body=f->unknown?(MarvelOriginalSceneResetCameraBody)99:owns_base(v,c)?MARVEL_ORIGINAL_RESET_CAMERA_BASE_12942:MARVEL_ORIGINAL_RESET_CAMERA_BEATEMUP_4128,.base=owns_base(v,c)?&f->base:NULL,.derived=owns_derived(v,c)?&f->derived:NULL};return true;}
static bool owns_binding(void*v,const MarvelOriginalSceneResetCameraTailRef*r,const MarvelOriginalSceneResetCameraBinding*b){F*f=v;return owns_tail(v,r)&&!f->deny_binding&&(owns_base(v,b->camera)||owns_derived(v,b->camera));}
static bool started(void*v,Ref s,bool b){F*f=v;assert(owns_scene(v,s)&&b);if(!visit(f,'S'))return false;f->started++;return true;}
static bool gethud(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=f->hud?ref(f,6):(Ref){0};return visit(f,'H');}
static bool post(void*v,Ref h){F*f=v;assert(eq(h,ref(f,6)));if(!visit(f,'P'))return false;f->posted++;return true;}
static bool editor_changes(void*v,Ref s,bool b){F*f=v;assert(owns_scene(v,s)&&!b);if(!visit(f,'X'))return false;f->editor_clear++;return true;}
/* Actual base body fixture follows original cheat==1 skip. */
static bool active(void*v,Ref*out){F*f=v;*out=ref(f,0);return visit(f,'A');}
static bool speed(void*v,Ref s,float*out){assert(owns_scene(v,s));*out=1;return visit(v,'s');}
static bool manager(void*v,Ref*out){F*f=v;*out=ref(f,7);return visit(f,'M');}
static bool cheat(void*v,Ref m,int32_t k,int32_t*out){F*f=v;assert(eq(m,ref(f,7))&&k==7);*out=1;return visit(f,'h');}
/* Actual R185 derived source body follows retained take-over branch. */
static bool cutscene(void*v,Ref c,Ref*out){F*f=v;assert(owns_derived(v,c));*out=ref(f,8);return visit(f,'C');}
static bool takeover(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,8)));*out=true;return visit(f,'t');}
/* Actual R174 layout uses same retained camera list. */
static bool zero(void*v,V2*out){*out=(V2){0};return visit(v,'0');}
static bool count(void*v,Ref l,int32_t*out){F*f=v;assert(eq(l,ref(f,4)));*out=(int32_t)f->count;return visit(f,'#');}
static bool item(void*v,Ref l,int32_t i,Ref*out){F*f=v;assert(eq(l,ref(f,4))&&i>=0&&(unsigned)i<f->count);*out=ref(f,2+i);return visit(f,'I');}
static bool renderer(void*v,Ref*out){F*f=v;*out=ref(f,10);return visit(f,'R');}
static bool screen(void*v,Ref r,V2*out){F*f=v;assert(eq(r,ref(f,10)));*out=(V2){640,480};return visit(f,'r');}
static bool view(void*v,Ref c,MarvelOriginalScreenRect p){F*f=v;assert(owns_base(v,c)||owns_derived(v,c));assert(p.width==(f->count>1?320:640)&&p.height==(f->count>1?240:480));if(!visit(f,'V'))return false;f->layouts++;return true;}
static bool context(void*v,Ref*out){F*f=v;*out=ref(f,11);return visit(f,'K');}
static bool editor(void*v,Ref c,bool*out){F*f=v;assert(eq(c,ref(f,11)));*out=true;return visit(f,'e');}
static bool pos(void*v,Ref c,V3*out){assert(owns_base(v,c)||owns_derived(v,c));*out=(V3){1,2,3};return visit(v,'p');}
static bool setpos(void*v,Ref c,V3 p){assert((owns_base(v,c)||owns_derived(v,c))&&p.x==1&&p.y==2);return visit(v,'q');}
static bool style(void*v,Ref s,int32_t*out){assert(owns_scene(v,s));*out=0;return visit(v,'Y');}
static bool setstyle(void*v,Ref c,int32_t x){assert((owns_base(v,c)||owns_derived(v,c))&&!x);return visit(v,'y');}
static void bind(F*f){
 f->base=(MarvelOriginalCameraUpdateOps){.ctx=f,.owns_camera=owns_base,.get_active_scene=active,.get_speed_ratio=speed,.get_cheat_manager=manager,.get_cheat_value=cheat,.set_force_reset=force_false};
 MarvelOriginalBeatEmUpUpdateOps d={.ctx=f,.owns_camera=owns_derived,.set_force_reset=force_false};
 MarvelOriginalCameraUpdateOps b={.ctx=f,.owns_camera=owns_derived};
 MarvelOriginalBeatEmUpClampOps t={.ctx=f,.owns_camera=owns_derived,.get_current_cutscene=cutscene,.get_takeover_camera=takeover};
 MarvelOriginalCameraTargetPositionOps p={.ctx=f,.owns_camera=owns_derived};
 MarvelOriginalCameraGroupTargetOps g={.ctx=f,.owns_camera=owns_derived};
 MarvelOriginalClosestProjectionOps c={.entry={.ctx=f,.owns_camera=owns_derived}};
 assert(marvel_original_camera_composition_bind(&f->derived,ref(f,3),body,&d,&b,&t,&p,&g,&c));
}
static MarvelOriginalSceneResetCameraTailOps ops(F*f){return (MarvelOriginalSceneResetCameraTailOps){f,owns_tail,cameras,enumer,next,current,dispose,force_true,binding,owns_binding,started,gethud,post,editor_changes};}
static MarvelOriginalSceneUpdateCameraOps layout(F*f){return (MarvelOriginalSceneUpdateCameraOps){.ctx=f,.owns_scene=owns_scene,.get_vector2_zero=zero,.get_cameras=cameras,.get_count=count,.get_item=item,.get_renderer=renderer,.get_screen_size=screen,.set_render_view=view,.get_context_manager=context,.get_editor_mode=editor,.get_position=pos,.set_position=setpos,.get_scene_camera_type=style,.set_camera_type=setstyle};}
static MarvelOriginalRepresentativeResult run(F*f){bind(f);MarvelOriginalSceneResetCameraTailOps o=ops(f);MarvelOriginalSceneUpdateCameraOps l=layout(f);MarvelOriginalSceneResetCameraTailRef r={ref(f,0),ref(f,1)};return marvel_original_scene_reset_camera_tail(&r,&o,&l);}
int main(void){
 F f={.own=true,.hud=true,.count=2};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.entered==1&&f.disposed==1&&f.force_true==2&&f.force_false==2&&f.binds==2&&f.layouts==2&&f.started==1&&f.posted==1&&f.editor_clear==1);
 assert(!strcmp(f.trace,"LEncFBAsMhfncFBCCtfnD0L#RrL#L#LIVKeLILIpqLIYyL#LIVKeLILIpqL#LIYyL#SHPX"));
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x={.own=true,.hud=true,.count=2,.fail=i};assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.entered==x.disposed);assert(!x.editor_clear);n++;}
 f=(F){.own=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.force_true&&!f.layouts&&f.started==1&&!f.posted&&f.editor_clear==1);n++;
 f=(F){.own=true,.count=1,.deny_binding=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.force_true==1&&!f.force_false&&f.disposed==1&&!f.started);n++;
 f=(F){.own=true,.count=1,.bad_binding=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.force_true==1&&!f.force_false&&f.disposed==1&&!f.started);n++;
 f=(F){.own=true,.count=1,.unknown=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.force_true==1&&!f.force_false&&f.disposed==1&&!f.started);n++;
 f=(F){.own=true};bind(&f);MarvelOriginalSceneResetCameraTailOps o=ops(&f);MarvelOriginalSceneUpdateCameraOps l=layout(&f);MarvelOriginalSceneResetCameraTailRef r={ref(&f,0),ref(&f,1)};r.actual_reset_occurrence.lifetime++;assert(marvel_original_scene_reset_camera_tail(&r,&o,&l)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original Scene.Reset camera tail cases\n",n);
}
