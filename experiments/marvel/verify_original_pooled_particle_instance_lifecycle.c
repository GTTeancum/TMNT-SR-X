/* Host low-level source physical instance-list mechanics only. Actual user
 * original source typed actor/project, native C compiled implementation;
 * explicit isolated host Scene fixture for base reset. No source asset
 * lease, Project.Init call proof, native guest, emitted particles or real
 * original Scene registry claimed. Unreached runtime hooks abort. */
#include "marvel_particle_fx_native.h"
#include "scene.h"
#include "physics.h"
#include "fx.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int invalidate_visits;
void sceneInvalidate(Scene*s,SceneObject*o){assert(s&&o&&o->index>=0&&s->objects[o->index]==o&&o->pos.x==o->initialPos.x&&o->pos.y==o->initialPos.y&&o->pos.z==o->initialPos.z);++invalidate_visits;}
void sceneAdd(Scene*s,SceneObject*o){(void)s;(void)o;abort();}
Vec3 sceneChildAttachmentPoint(const SceneObject*p,int l){(void)p;(void)l;abort();}
double sceneRandomDouble(Scene*s,const char*k){(void)s;(void)k;abort();}
int sceneRandomInt(Scene*s,const char*k,int a,int b){(void)s;(void)k;(void)a;(void)b;abort();}
float sceneRandomFloat(Scene*s,const char*k,float a,float b){(void)s;(void)k;(void)a;(void)b;abort();}
int16_t physicsHeightAt(const CollisionMap*m,float x,float y,uint16_t*f){(void)m;(void)x;(void)y;(void)f;abort();}
int animFind(const AnimSet*s,const char*k){(void)s;(void)k;abort();}
void animatorInit(Animator*a,const AnimSet*s){(void)a;(void)s;abort();}
void animatorSetAnim(Animator*a,int i){(void)a;(void)i;abort();}
void animatorReplay(Animator*a){(void)a;abort();}
void animatorTick(Animator*a,float dt){(void)a;(void)dt;abort();}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);
 assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};
}
static void check_empty(const ParticleFX*p){
 assert(!p->systemCount&&p->obj.initialized&&p->obj.pooled&&p->obj.disposed);
 for(unsigned i=0;i<PARTICLEFX_MAX_SYSTEMS;i++)assert(!p->systems[i].lib&&!p->systems[i].project&&!p->systems[i].scene&&!p->systems[i].emitters&&!p->systems[i].particles&&!p->timeAlive[i]);
}
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes actor=file(argv[1]),project=file(argv[2]);
 MarvelParticleFXSource s={0};MarvelParticleNativeProject p={0};assert(marvel_particle_fx_loose_read(actor,1,1,&s)&&s.count==1&&marvel_particle_native_project_read(project,&p)&&p.exact_decoded&&!p.resources_bound);
 assert(marvel_cooked_string_equals(s.defs[0].project_key,"Particles\\Newspapers"));
 LvlParticleFX d={.definitionCount=1,.project0=0,.project1=-1,.project2=-1,.project3=-1,.timeLimit=s.time_limit,.startWithAutoScroll=s.start_auto_scroll,.shouldFinishWhenStopped=true};
 LvlObject b={.name="HOST_PARTICLE_INSTANCE_MECHANICS",.flags=LVL_OBJ_POOLED,.startActive=s.prefix.starts_active};
 const ParticleLibrary*libs[PARTICLEFX_MAX_SYSTEMS]={&p.library};
 ParticleFX fx={0};assert(particleFXInitOriginalShell(&fx,&d,&b)&&particleFXBindOriginalSystems(&fx,libs,NULL)&&particleFXCompleteOriginalEagerInit(&fx));
 const ObjectVT*vt=fx.obj.vt;fx.obj.disposed=true;
 assert(particleFXDisposeOriginalPooledSystems(&fx));check_empty(&fx);
 assert(!particleFXDisposeOriginalPooledSystems(&fx)); /* no double dispose */
 static Scene scene;scene.objects[0]=&fx.obj;scene.objectCount=1;fx.obj.index=0;
 for(int cycle=0;cycle<2;cycle++){
   fx.obj.disposed=false;fx.obj.startActive=true;
   fx.obj.initialPos=(Vec3){(float)cycle+10.f,20.f,3.f};
   assert(particleFXOriginalPooledResetBase(&fx,&scene));
   assert(particleFXRebindOriginalPooledSystems(&fx,libs,&scene));
   assert(!particleFXRebindOriginalPooledSystems(&fx,libs,&scene));
   assert(particleFXOriginalPooledResetInstances(&fx,&scene));
   assert(fx.obj.vt==vt&&fx.obj.active&&fx.systemCount==1&&fx.systems[0].lib==&p.library&&fx.systems[0].project==&p.project&&
          fx.systems[0].marvelStartPending&&!fx.systems[0].emitterCount&&!fx.systems[0].particleCount&&!fx.timeAlive[0]);
   /* Host allocator fixture backing only, never emitted or ticked. Actual
    * source ReleaseSystem disposes both physical arrays on Unspawn. */
   fx.systems[0].emitters=calloc(2,sizeof(ParticleEmitter));fx.systems[0].particles=calloc(2,sizeof(Particle));assert(fx.systems[0].emitters&&fx.systems[0].particles);
   fx.systems[0].emitterCap=2;fx.systems[0].particleCap=2;
   fx.obj.active=false;fx.obj.disposed=true;
   assert(!particleFXDisposeOriginalPooledSystems(&fx)); /* base SetScene(null) required */
   particleFXSetScene(&fx,NULL);assert(particleFXDisposeOriginalPooledSystems(&fx));check_empty(&fx);
 }
 assert(invalidate_visits==2&&p.exact_decoded&&!p.resources_bound);
 marvel_particle_native_project_free(&p);free((void*)actor.data);free((void*)project.data);
 printf("Host native physical mechanics PASS: 1 initial instance release, 2 admitted fixture recreation/reset/release cycles; exact source actor+project parse, no RNG/tick/resource lease/guest policy claim\n");return 0;
}
