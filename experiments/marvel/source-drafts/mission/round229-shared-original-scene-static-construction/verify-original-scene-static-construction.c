#include "marvel_original_scene_static_construction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[16];static const char music[]="MUS/Levels/",empty[]="";
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static MarvelOriginalRepresentativeRef S(const char*s){return (MarvelOriginalRepresentativeRef){s,s?1u:0u};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[48];size_t n,fail,lose;bool owned,null_logger,null_type;}F;
static F reset(void){F f={0};f.owned=true;return f;}
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->owned=false;return f->n!=f->fail;}
static bool owns(void*p,const MarvelOriginalSceneStaticCtorRef*r){return ((F*)p)->owned&&eq(r->backing,R(0))&&eq(r->occurrence,R(1));}
static bool logger(void*p,MarvelOriginalRepresentativeRef*out){F*f=p;*out=f->null_logger?(MarvelOriginalRepresentativeRef){0}:R(2);return step(f,'l');}
static bool wlogger(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef v){F*f=p;assert(eq(b,R(0))&&(f->null_logger?!v.object:eq(v,R(2))));return step(p,'L');}
static bool color(void*p,float r,float g,float b,float a,MarvelOriginalCameraColor*out){assert(r==0&&g==0&&b==0&&a==0);*out=(MarvelOriginalCameraColor){0,0,0,0};return step(p,'c');}
static bool flash(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalCameraColor v){assert(eq(b,R(0))&&!v.r&&!v.g&&!v.b&&!v.a);return step(p,'C');}
static bool literal(void*p,const char*s,MarvelOriginalRepresentativeRef*out){if(!strcmp(s,music))*out=S(music);else{assert(!strcmp(s,empty));*out=S(empty);}return step(p,*s?'m':'e');}
static bool wmusic(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef v){assert(eq(b,R(0))&&eq(v,S(music)));return step(p,'M');}
#define NULLWRITE(name,code) static bool name(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef v){assert(eq(b,R(0))&&!v.object&&!v.lifetime);return step(p,code);}
NULLWRITE(hud,'H') NULLWRITE(wipe,'W')
#define NEW(name,code,id) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(id);return step(p,code);}
NEW(openlist,'o',3) NEW(minimap,'n',5)
#define WRITE(name,code,id) static bool name(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef v){assert(eq(b,R(0))&&eq(v,R(id)));return step(p,code);}
WRITE(wopen,'O',3) WRITE(wminimap,'N',5)
static bool wloading(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef v){assert(eq(b,R(0))&&eq(v,S(empty)));return step(p,'E');}
static bool type(void*p,uint32_t token,MarvelOriginalRepresentativeRef*out){F*f=p;assert(token==0x02000a1c);*out=f->null_type?(MarvelOriginalRepresentativeRef){0}:R(4);return step(f,'t');}
static bool wtype(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef v){F*f=p;assert(eq(b,R(0))&&(f->null_type?!v.object:eq(v,R(4))));return step(f,'T');}
static bool zero(void*p,MarvelOriginalScreenVec3*out){*out=(MarvelOriginalScreenVec3){0,0,0};return step(p,'z');}
static bool wzero(void*p,MarvelOriginalRepresentativeRef b,MarvelOriginalScreenVec3 v){assert(eq(b,R(0))&&!v.x&&!v.y&&!v.z);return step(p,'Z');}
static bool owninfo(void*p,const MarvelOriginalSceneInfoCtorRef*r){return ((F*)p)->owned&&eq(r->info,R(6))&&eq(r->occurrence,R(7));}
static bool objectctor(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(6)));return step(p,'B');}
NEW(entrances,'d',8)
static bool wentrances(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(6))&&eq(v,R(8)));return step(p,'D');}
int main(void){
 F f=reset();MarvelOriginalSceneStaticCtorRef r={R(0),R(1)};
 MarvelOriginalSceneStaticCtorOps o={&f,owns,logger,wlogger,color,flash,literal,wmusic,hud,wipe,openlist,wopen,wloading,type,wtype,minimap,wminimap,zero,wzero};
 const char*trace="lLcCmMHWoOeEtTnNzZ";
 T(marvel_original_scene_static_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,trace));
 for(size_t i=1;i<=strlen(trace);i++){f=reset();f.fail=i;T(marvel_original_scene_static_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,trace,i));f=reset();f.lose=i;T(marvel_original_scene_static_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,trace,i));}
 f=reset();f.null_logger=true;f.null_type=true;T(marvel_original_scene_static_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,trace));
 f=reset();r.occurrence.lifetime++;T(marvel_original_scene_static_construct(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);r.occurrence=R(1);
 MarvelOriginalSceneInfoCtorRef info={R(6),R(7)};MarvelOriginalSceneInfoCtorOps i={&f,owninfo,objectctor,entrances,wentrances};
 f=reset();T(marvel_original_scene_info_construct(&info,&i)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"B"));
 f=reset();T(marvel_original_stage_room_construct(&info,&i)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"dDB"));
 for(size_t n=1;n<=3;n++){f=reset();f.fail=n;T(marvel_original_stage_room_construct(&info,&i)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==n&&!strncmp(f.log,"dDB",n));f=reset();f.lose=n;T(marvel_original_stage_room_construct(&info,&i)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==n&&!strncmp(f.log,"dDB",n));}
 f=reset();info.occurrence.lifetime++;T(marvel_original_stage_room_construct(&info,&i)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original Scene static/SceneInfo constructor checks\n",checks);
}
