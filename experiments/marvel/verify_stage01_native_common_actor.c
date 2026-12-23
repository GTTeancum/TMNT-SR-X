/* Host source/ABI fixture only. Actual native v4 parsed animator and authored
 * body bytes are used; external component/Scene/global callbacks below are
 * deliberately synthetic observation counters. No product source owner,
 * resident GPU backing, FX allocation, live participant or guest claim. */
#include "marvel_stage01_native_common_actor.h"
#include "marvel_stage01_native_charclass.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture { MarvelStage01NativeCommonActor *actor; unsigned pools,overlay,visits; } Fixture;
static bool owner(void *x,const MarvelStage01NativeCommonActor *a){return ((Fixture*)x)->actor==a;}
static bool ao(void *x,const MarvelStage01NativeAnimatedBase *a){return a==&((Fixture*)x)->actor->animated;}
static bool active(void*x,MarvelStage01NativeAnimatedBase*a,bool v){assert(ao(x,a));return marvel_stage01_common_actor_set_active(((Fixture*)x)->actor,v);}
static bool pos(void*x,MarvelStage01NativeAnimatedBase*a,Vec3 v){assert(ao(x,a));return marvel_stage01_common_actor_set_position(((Fixture*)x)->actor,v);}
static bool flip(void*x,MarvelStage01NativeAnimatedBase*a,bool v){assert(ao(x,a));return marvel_stage01_common_actor_set_flipped(((Fixture*)x)->actor,v);}
static bool sync(void*x,MarvelStage01NativeAnimatedBase*a,bool v){assert(ao(x,a));a->force_sync=v;return true;}
static bool no(void*x,bool*v){(void)x;*v=false;return true;}
static bool no_group(void*x,const MarvelStage01NativeAnimatedBase*a,bool*v){assert(ao(x,a));*v=false;return true;}
static bool invalidate(void*x,SceneObject*a){(void)x;(void)a;return true;}
static bool va(void*x,MarvelStage01NativeAnimatedBase*a,MarvelStage01AnimatedVisit v,float dt){assert(ao(x,a));(void)v;(void)dt;((Fixture*)x)->visits++;return true;}
static bool gate(void*x,const MarvelStage01NativeAnimatedBase*a,bool*v){assert(ao(x,a));*v=false;return true;}
static bool can_msg(void*x,const MarvelStage01NativeAnimatedBase*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d){(void)n;(void)s;(void)k;(void)t;(void)d;return ao(x,a);}
static bool msg(void*x,MarvelStage01NativeAnimatedBase*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d){return can_msg(x,a,n,s,k,t,d);}
static void afault(void*x,MarvelStage01NativeAnimatedBase*a,const char*m){(void)x;(void)a;fprintf(stderr,"%s\n",m);assert(!"animated fault");}
static void cfault(void*x,MarvelStage01NativeCommonActor*a,const char*m){(void)x;(void)a;fprintf(stderr,"%s\n",m);assert(!"common fault");}
static bool cb(void*x,const MarvelStage01NativeCommonActor*a,MarvelStage01CommonBool w,bool*v){assert(owner(x,a));*v=w==MARVEL_COMMON_HAS_OVERLAY||w==MARVEL_COMMON_HAS_SHADOW||w==MARVEL_COMMON_IS_PLAYER||w==MARVEL_COMMON_IS_3D||w==MARVEL_COMMON_CAN_TOGGLE_SHADOW;return true;}
static bool shadow(void*x,const MarvelStage01NativeCommonActor*a,int32_t*v){assert(owner(x,a));*v=0;return true;}
static bool gravity(void*x,const MarvelStage01NativeCommonActor*a,float*v,float*m){assert(owner(x,a));*v=a->character->cls->gravityAcceleration;*m=a->character->cls->gravityMaxSpeed;return true;}
static bool floor0(void*x,const MarvelStage01NativeCommonActor*a,Vec3 p,float*v){assert(owner(x,a));(void)p;*v=0;return true;}
static bool vc(void*x,MarvelStage01NativeCommonActor*a,MarvelStage01CommonVisit v,float dt,bool b){assert(owner(x,a));(void)v;(void)dt;(void)b;((Fixture*)x)->visits++;return true;}
static bool states(void*x,MarvelStage01NativeCommonActor*a,unsigned*n){assert(owner(x,a));*n=41;return true;}
static bool overlay(void*x,MarvelStage01NativeCommonActor*a,Animator*n){assert(owner(x,a)&&n==&a->character->overlay);((Fixture*)x)->overlay++;return true;}
static bool count(void*x,const MarvelStage01NativeCommonActor*a,size_t*n){assert(owner(x,a));*n=((Fixture*)x)->overlay;return true;}
static bool ca(void*x,const MarvelStage01NativeCommonActor*a,size_t n,const void**p,bool*v){assert(owner(x,a)&&!n);*p=&a->character->overlay;*v=true;return true;}
static bool pool(void*x,MarvelStage01NativeCommonActor*a,MarvelCookedBytes name,int32_t n,bool persistent){assert(owner(x,a)&&n==5&&persistent&&marvel_cooked_string_equals(name,"FX\\HealthRegen"));((Fixture*)x)->pools++;return true;}
static bool palette(void*x,MarvelStage01NativeCommonActor*a,int32_t row){assert(owner(x,a));(void)row;return true;}
static bool no_health(void*x,const MarvelStage01NativeCommonActor*a,bool*v){assert(owner(x,a));*v=false;return true;}
static const MarvelCookedRoleField *readf(const void*x,size_t n){const MarvelStage01BodyInput*d=x;return n<d->field_count?d->fields+n:NULL;}
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
static MarvelCookedBytes str(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
int main(int argc,char**argv)
{
    assert(argc==4);
    MarvelCookedBytes raw=file(argv[1]),settings=file(argv[2]),anim=file(argv[3]);AnimSet set;
    assert(animDataParse(&set,(void*)anim.data,anim.size)&&set.marvelClipMeta);
    MarvelCookedStage01Globals globals;assert(marvel_cooked_game_settings_read(settings,NULL,&globals,NULL)==MARVEL_GAME_SETTINGS_OK);
    MarvelCookedRoleField fields[256];MarvelStage01BodyInput input;
    MarvelStage01BodySource src={.character_info=1,.template_id=1,.content_owner=1,
        .actor_template_key=str("Player\\Nova"),.character_animator_key=str("Animations\\Players\\Nova\\Nova"),.payload=raw};
    assert(marvel_stage01_body_input_decode(&src,fields,256,&input));
    MarvelStage01NativeCharClassInputs ci={.globals=&globals,.game_settings_owner=1,.extras={.original_class_owner=2,.can_grab=true,.height=20}};
    CharClass cls;assert(marvel_stage01_native_charclass_project(&input,&ci,&cls));
    Character *c=calloc(1,sizeof*c);assert(c);static const CharacterVT cvt={0};static const ObjectVT ovt={0};
    c->cvt=&cvt;c->cls=&cls;c->obj.vt=&ovt;c->obj.kind=OBJ_PLAYER;c->obj.pooled=true;
    c->obj.startActive=input.prefix.starts_active;c->obj.pos=c->obj.initialPos=(Vec3){input.prefix.x,input.prefix.y,input.prefix.z};
    c->hp=1;c->maxHP=cls.maxHP;
    MarvelStage01NativeCommonActor a={0};Fixture f={.actor=&a};
    MarvelStage01NativeAnimatedOps ao_ops={.ctx=&f,.owns_subject=ao,.set_active=active,.set_position=pos,.set_flipped=flip,.set_force_sync=sync,.read_editor=no,.read_visibility_group=no_group,.active_collision_manager=no,.invalidate_game_object=invalidate,.visit=va,.animation_gate=gate,.animation_can_deliver=can_msg,.animation_deliver=msg,.fault=afault};
    MarvelStage01NativeCommonActorOps ops={.ctx=&f,.animated=&ao_ops,.owns_actual_actor=owner,.read_bool=cb,
        .read_effective_shadow_type=shadow,.read_gravity=gravity,.read_active_point_floor=floor0,.visit=vc,.add_original_states=states,
        .add_overlay_component=overlay,.read_component_count=count,.read_component=ca,.apply_palette=palette,.add_original_pool=pool,.has_external_health_stat=no_health,.fault=cfault};
    MarvelStage01CommonCharacterFields cf={&input,readf,input.field_count};
    MarvelStage01NativeAnimatedInput ai={.source_descriptor=&input,.source_generation=1,.source_lease=1,.allocation_generation=1,
        .prefix=input.prefix,.animator_key=input.animator_key,.anim_data=&set,.face_right_on_start=input.face_right_on_start,
        .enable_messages_on_start=input.animation_messages_on_start,.reenable_messages_on_play=true,.rgba={255,255,255,255}};
    MarvelStage01NativeCommonActorInput in={.animated=&ai,.fields=&cf,.effective_class=&cls,.class_owner=2};
    MarvelStage01NativeCommonActor bad={0};
    assert(!marvel_stage01_common_actor_bind(&bad,c,&in,NULL));
    assert(marvel_stage01_common_actor_bind(&a,c,&in,&ops));
    assert(marvel_stage01_common_actor_init(&a));
    assert(c->obj.initialized&&a.body_present&&a.overlay_present&&f.overlay==1&&f.pools==1&&a.state_count==41);
    assert(c->anim.marvelMessages&&c->overlay.marvelMessages&&c->anim.set==&set&&c->overlay.set==&set);
    assert(c->box.w==16&&c->box.h==16&&c->collisionMask==65535);
    assert(marvel_stage01_common_actor_reset(&a));
    assert(c->hp==1&&c->minHP==0&&c->canBeHurt&&c->speed.z==0&&c->accel.z==800&&c->maxSpeed.z==-1800&&!c->overlay.visible);
    printf("Host fixture only: actual Nova v4 typed asset + source base Actor2d/Character Init/Reset invariants; %u fixture component observations, source HealthRegen AddPool request (not registration)\n",f.visits);
    animDataFree(&set);free(c);free((void*)raw.data);free((void*)settings.data);return 0;
}
