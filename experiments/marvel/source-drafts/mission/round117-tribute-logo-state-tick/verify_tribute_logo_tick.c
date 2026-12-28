#include "marvel_original_tribute_logo_tick.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>
typedef struct Fixture {uint64_t ids;unsigned frame,active,editor;bool refusal,wrongscene;int tex;} Fixture;
static bool id(void*u,uint64_t*out){*out=++((Fixture*)u)->ids;return true;}
static bool owns(void*u,const MarvelOriginalLogoAnimatorState*a,MarvelLogoAnimatorPhase p){(void)u;(void)a;(void)p;return true;}
static bool dbg(void*u,const MarvelOriginalLogoAnimatorState*a,bool*out){(void)u;(void)a;*out=false;return true;}
static bool no_scene(void*u,const MarvelOriginalLogoAnimatorState*a,const void**out){(void)u;(void)a;*out=NULL;return true;}
static bool no_editor(void*u,const MarvelOriginalLogoAnimatorState*a,bool*out){(void)u;(void)a;*out=false;return true;}
static bool phase(void*u,const MarvelOriginalTributeLogoTick*t,MarvelOriginalTributeTickPhase p,uint64_t fixed,float dt){Fixture*f=u;(void)t;(void)dt;if(f->refusal)return false;if(p==MTL_POSITION)return !fixed;if(p==MTL_FRAME_ACTIVE)++f->frame;return fixed>0;}
static bool active(void*u,const MarvelOriginalTributeLogoTick*t,const void**out){Fixture*f=u;assert(t->inflight);++f->active;*out=f->wrongscene?t->logo:NULL;return true;}
static bool editor(void*u,const MarvelOriginalTributeLogoTick*t,bool*out){Fixture*f=u;assert(t->inflight);++f->editor;*out=false;return true;}
static void setup(Fixture*f,MarvelSourceLogoOwner*l,MarvelOriginalLogoAnimatorState*a,MarvelTributeSourceAnimator*d,MarvelOriginalTributeLogoTick*t,MarvelLogoAnimatorOps*ao,MarvelOriginalTributeTickOps*to){
 *ao=(MarvelLogoAnimatorOps){f,owns,dbg,no_scene,no_editor};*to=(MarvelOriginalTributeTickOps){f,phase,active,editor};
 l->live=true;l->context=1;assert(marvel_original_logo_animator_ctor(a,ao,l,1));static const char k[]="Animations\\Global\\Tribute\\Tribute";
 assert(marvel_original_logo_animator_begin_path(a,(MarvelCookedBytes){(const uint8_t*)k,sizeof k-1}));assert(marvel_original_logo_animator_finish_path(a,d));
 assert(marvel_original_tribute_logo_position(t,to,l,a));assert(a->x==112&&a->y==95&&a->scale==1&&a->delay==0);
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t b[1061];assert(fread(b,1,sizeof b,f)==sizeof b&&fgetc(f)==EOF);fclose(f);
 Fixture x={0};MarvelTributeSourceAnimator d={0};assert(marvel_tribute_source_animator_read_fields(&d,(MarvelCookedBytes){b,sizeof b},&x,id));
 /* Host-only logical fixture, actual physical plain texture proof not implied. */
 d.texture_count=1;d.textures[0]=&x.tex;
 MarvelSourceLogoOwner l={0};MarvelOriginalLogoAnimatorState a={0};MarvelOriginalTributeLogoTick t={0};MarvelLogoAnimatorOps ao;MarvelOriginalTributeTickOps to;
 setup(&x,&l,&a,&d,&t,&ao,&to);
 assert(marvel_original_tribute_logo_tick(&t,1,0)&&a.frame==1&&a.time==d.frames[0].source.duration&&a.changed);
 float delay=a.delay;assert(marvel_original_tribute_logo_tick(&t,2,delay*.5f)&&a.frame==1&&!a.changed);
 for(uint64_t i=3;i<=21;i++)assert(marvel_original_tribute_logo_tick(&t,i,100.f)&&a.frame==(int)i-1&&a.changed);
 assert(marvel_original_tribute_logo_tick(&t,22,100.f)&&a.frame==20&&a.finished&&!a.changed&&a.looped_once&&a.delay==0);
 assert(marvel_original_tribute_logo_tick(&t,23,100.f)&&a.frame==0&&!a.finished&&a.changed&&a.time==0&&a.delay==d.frames[0].source.duration);
 assert(!d.initialized&&x.frame==21&&x.active==21&&x.editor==21);
 assert(!marvel_original_tribute_logo_tick(&t,23,.01f)&&t.failed);
 for(unsigned i=0;i<5;i++){
  Fixture y={0};MarvelSourceLogoOwner m={0};MarvelOriginalLogoAnimatorState s={0};MarvelOriginalTributeLogoTick q={0};MarvelLogoAnimatorOps p;MarvelOriginalTributeTickOps o;
  setup(&y,&m,&s,&d,&q,&p,&o);
  uint64_t visit=1;float dt=.01f;
  switch(i){case 0:y.wrongscene=true;break;case 1:y.refusal=true;break;case 2:m.logo=1;break;case 3:visit=0;break;case 4:dt=NAN;break;}
  assert(!marvel_original_tribute_logo_tick(&q,visit,dt)&&q.failed);
 }
 puts("PASS actual typed Tribute first Tick advances frame1, one-step overshoot, final Finished/next loop, active/editor source order, initialized false, 6 refusals; host logical only");return 0;
}
