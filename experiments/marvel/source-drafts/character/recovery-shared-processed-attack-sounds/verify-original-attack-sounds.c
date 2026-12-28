#include "marvel_original_attack_sounds.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelAttackSoundReceiver { int opaque; };
struct MarvelAttackSoundResult { int opaque; };
struct MarvelAttackSoundDamageInfo { int opaque; };
struct MarvelAttackSoundDamageInfoEx { int opaque; };
struct MarvelAttackSoundDamageType { int opaque; };
struct MarvelAttackSoundAudioManager { int opaque; };
struct MarvelAttackSoundID { int opaque; };
static MarvelAttackSoundReceiver receiver;
static MarvelAttackSoundResult result;
static MarvelAttackSoundDamageInfo info;
static MarvelAttackSoundDamageInfoEx ex;
static MarvelAttackSoundDamageType type;
static MarvelAttackSoundAudioManager manager;
static MarvelAttackSoundID ids[3];
static unsigned cases;
typedef struct Fixture {
    MarvelAttackSoundOwner owner;
    char trace[64]; unsigned n, fail_at, plays, nk, nd;
    bool just, can_die, did_damage, dead[3], ko, can_ko;
    bool cast_null, type_null, manager_null, id_null;
    int32_t kinds[8], damage;
    const MarvelAttackSoundID *last_id;
} Fixture;
static Fixture fresh(void) { Fixture f={0}; f.owner=MARVEL_ATTACK_SOUND_CHARACTER; f.can_die=true; f.damage=1; return f; }
static bool call(Fixture *f, char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail_at; }
static bool qualify(void *c, MarvelAttackSoundOwner m, MarvelAttackSoundReceiver *r, const MarvelAttackSoundResult *a) { Fixture *f=c; assert(m==f->owner && r==&receiver && a==&result); return call(f,'Q'); }
#define RB(name,field,ch) static bool name(void *c,const MarvelAttackSoundResult *r,bool *v) { Fixture *f=c; assert(r==&result); if(!call(f,ch)) return false; *v=f->field; return true; }
RB(just,just,'J')
RB(did_damage,did_damage,'D')
static bool can_die(void *c,MarvelAttackSoundOwner m,MarvelAttackSoundReceiver *r,bool *v) { Fixture *f=c; assert(m==f->owner&&r==&receiver); if(!call(f,'C')) return false; *v=f->can_die; return true; }
static bool dead(void *c,MarvelAttackSoundOwner m,MarvelAttackSoundReceiver *r,bool *v) { Fixture *f=c; assert(m==f->owner&&r==&receiver&&f->nd<3); if(!call(f,'E')) return false; *v=f->dead[f->nd++]; return true; }
static bool ko(void *c,MarvelAttackSoundReceiver *r,bool *v) { Fixture *f=c; assert(f->owner==MARVEL_ATTACK_SOUND_CHARACTER&&r==&receiver); if(!call(f,'O')) return false; *v=f->ko; return true; }
static bool kind(void *c,const MarvelAttackSoundResult *r,int32_t *v) { Fixture *f=c; assert(r==&result&&f->nk<8); if(!call(f,'R')) return false; *v=f->kinds[f->nk++]; return true; }
static bool damage(void *c,const MarvelAttackSoundResult *r,int32_t *v) { Fixture *f=c; assert(r==&result); if(!call(f,'M')) return false; *v=f->damage; return true; }
static bool get_info(void *c,const MarvelAttackSoundResult *r,const MarvelAttackSoundDamageInfo **v) { Fixture *f=c; assert(r==&result); if(!call(f,'I')) return false; *v=&info; return true; }
static bool cast(void *c,const MarvelAttackSoundDamageInfo *r,const MarvelAttackSoundDamageInfoEx **v) { Fixture *f=c; assert(r==&info); if(!call(f,'T')) return false; *v=f->cast_null?NULL:&ex; return true; }
static bool get_type(void *c,const MarvelAttackSoundDamageInfoEx *r,const MarvelAttackSoundDamageType **v) { Fixture *f=c; assert(r==&ex); if(!call(f,'Y')) return false; *v=f->type_null?NULL:&type; return true; }
static bool can_ko(void *c,const MarvelAttackSoundDamageType *r,bool *v) { Fixture *f=c; assert(r==&type); if(!call(f,'B')) return false; *v=f->can_ko; return true; }
static bool audio(void *c,MarvelAttackSoundAudioManager **v) { Fixture *f=c; if(!call(f,'A')) return false; *v=f->manager_null?NULL:&manager; return true; }
static bool sound(void *c,MarvelAttackSoundOwner m,MarvelAttackSoundReceiver *r,MarvelAttackSoundKind k,const MarvelAttackSoundID **v) { Fixture *f=c; assert(m==f->owner&&r==&receiver&&(unsigned)k<3u); if(!call(f,"HKX"[k])) return false; *v=f->last_id=f->id_null?NULL:&ids[k]; return true; }
static bool play(void *c,MarvelAttackSoundAudioManager *m,const MarvelAttackSoundID *id,int32_t slot) { Fixture *f=c; assert(m==&manager&&id==f->last_id&&slot==-1); if(!call(f,'P')) return false; ++f->plays; return true; }
static const MarvelAttackSoundOps ops={qualify,just,can_die,dead,ko,did_damage,kind,damage,get_info,cast,get_type,can_ko,audio,sound,play};
#define DONE MARVEL_ATTACK_SOUND_COMPLETE
#define INC MARVEL_ATTACK_SOUND_INCOMPLETE
#define NS MARVEL_ATTACK_SOUND_NOT_STARTED
static void check(Fixture *f,const MarvelAttackSoundOps *o,const char *expected,MarvelAttackSoundStatus s,unsigned plays) {
    MarvelAttackSoundStatus actual=f->owner==MARVEL_ATTACK_SOUND_CHARACTER?marvel_original_character_play_processed_attack_sounds(o,f,&receiver,&result,123):marvel_original_destroyable_hazard_play_processed_attack_sounds(o,f,&receiver,&result,123);
    if(actual!=s || strcmp(f->trace,expected) || f->plays!=plays) fprintf(stderr,"expected %s status %d plays %u; actual %s status %d plays %u\n",expected,(int)s,plays,f->trace,(int)actual,f->plays);
    assert(actual==s&&!strcmp(f->trace,expected)&&f->plays==plays); ++cases;
}
#define CHECK(t,s,p) check(&f,&ops,t,s,p)
int main(void) {
    Fixture f=fresh(); CHECK("QJCERMAHPEO",DONE,1);
    f=fresh(); f.owner=MARVEL_ATTACK_SOUND_DESTROYABLE_HAZARD; CHECK("QJCERMAHPEE",DONE,1);
    f=fresh(); f.just=true; f.dead[0]=f.dead[1]=f.ko=true; CHECK("QJERMAHPEAXPO",DONE,2);
    f=fresh(); f.can_die=false; f.did_damage=true; f.dead[0]=f.dead[1]=f.ko=true; CHECK("QJCDERMAHPEAXPO",DONE,2);
    f=fresh(); f.can_die=false; f.kinds[0]=f.kinds[1]=f.kinds[2]=2; CHECK("QJCDERRRAKPEO",DONE,1);
    f=fresh(); f.kinds[0]=4; f.kinds[1]=3; CHECK("QJCERRMAHPEO",DONE,1);
    f=fresh(); f.kinds[0]=4; f.kinds[1]=0; f.kinds[2]=2; CHECK("QJCERRRAKPEO",DONE,1);
    f=fresh(); f.damage=0; f.kinds[1]=2; CHECK("QJCERMRAKPEO",DONE,1);
    f=fresh(); f.damage=-1; CHECK("QJCERMREO",DONE,0);
    f=fresh(); f.owner=MARVEL_ATTACK_SOUND_DESTROYABLE_HAZARD; f.kinds[0]=f.kinds[1]=2; CHECK("QJCERREE",DONE,0);
    f=fresh(); f.dead[0]=f.dead[1]=f.ko=true; f.kinds[0]=1; CHECK("QJCEEOR",DONE,0);
    f=fresh(); f.dead[0]=f.dead[1]=f.ko=true; f.cast_null=true; CHECK("QJCEEORIT",DONE,0);
    f=fresh(); f.dead[0]=f.dead[1]=f.ko=true; CHECK("QJCEEORITYB",DONE,0);
    f=fresh(); f.dead[0]=f.dead[1]=f.ko=f.can_ko=true; CHECK("QJCEEORITYBAHP",DONE,1);
    f=fresh(); f.owner=MARVEL_ATTACK_SOUND_DESTROYABLE_HAZARD; f.dead[0]=f.dead[1]=f.dead[2]=f.can_ko=true; CHECK("QJCEEERITYBAHP",DONE,1);
    f=fresh(); f.dead[0]=f.dead[1]=f.ko=true; f.type_null=true; CHECK("QJCEEORITY",INC,0);
    f=fresh(); f.id_null=true; CHECK("QJCERMAHPEO",DONE,1);
    f=fresh(); f.manager_null=true; CHECK("QJCERMAH",INC,0);
    { MarvelAttackSoundOps missing=ops; missing.sound_id=NULL; f=fresh(); check(&f,&missing,"QJCERMA",INC,0); }
    { const char *t="QJCERMAHPEO"; char prefix[64]; unsigned i;
      for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(); f.fail_at=i; CHECK(prefix,i==1?NS:INC,i>9?1:0); }
    }
    { const char *t="QJCEEORITYBAHP"; char prefix[64]; unsigned i;
      for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(); f.dead[0]=f.dead[1]=f.ko=f.can_ko=true; f.fail_at=i; CHECK(prefix,i==1?NS:INC,0); }
    }
    printf("PASS %u original processed attack sound cases\n",cases); return 0;
}
