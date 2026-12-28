#include "marvel_original_character_status_end.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusOwner { int opaque; };
struct MarvelOriginalStatusRow { int opaque; };
struct MarvelStatusEndFX { int opaque; };
struct MarvelStatusEndAnimator { int opaque; };
struct MarvelStatusEndFlashRef { int opaque; };
struct MarvelStatusEndAudioManager { int opaque; };
struct MarvelStatusEndCharacterInfo { int opaque; };
struct MarvelStatusEndSoundID { int opaque; };
static MarvelOriginalStatusOwner owner;
static MarvelOriginalStatusRow row;
static MarvelStatusEndFX fx[5];
static MarvelStatusEndAnimator animations[2];
static MarvelStatusEndFlashRef flashes[7];
static MarvelStatusEndAudioManager audio;
static MarvelStatusEndCharacterInfo info;
static MarvelStatusEndSoundID sound_id;
static unsigned cases;
typedef struct Fixture {
    MarvelStatusEndMethod method;
    int32_t types[2]; unsigned type_reads,fx_reads,flash_reads,n,fail,null_fx_at;
    bool has_fx,active,has_end,flash_active,slow_same,enemy_same,null_audio,null_info,null_id;
    char trace[64];
} Fixture;
static Fixture fresh(MarvelStatusEndMethod m,int32_t t) { Fixture f={0}; f.method=m; f.types[0]=f.types[1]=t; f.active=f.has_end=true; return f; }
static bool step(Fixture *f,char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail; }
static bool qualify(void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r,MarvelStatusEndMethod m) { Fixture *f=c; assert(a==&owner&&r==&row&&m==f->method); return step(f,'Q'); }
static bool type(void *c,MarvelOriginalStatusRow *r,int32_t *v) { Fixture *f=c; assert(r==&row&&f->type_reads<2); if(!step(f,'T')) return false; *v=f->types[f->type_reads++]; return true; }
static bool fx_field(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFXField field,MarvelStatusEndFX **v) { Fixture *f=c; assert(a==&owner&&f->type_reads&&field==(MarvelStatusEndFXField)f->types[f->type_reads-1]&&f->fx_reads<5); if(!step(f,'F')) return false; ++f->fx_reads; *v=f->has_fx&&f->fx_reads!=f->null_fx_at?&fx[f->fx_reads-1]:NULL; return true; }
static bool active(void *c,MarvelStatusEndFX *x,bool *v) { Fixture *f=c; assert(f->fx_reads&&x==&fx[f->fx_reads-1]); if(!step(f,'A')) return false; *v=f->active; return true; }
static bool fx_animator(void *c,MarvelStatusEndFX *x,MarvelStatusEndAnimator **v) { Fixture *f=c; assert(x==&fx[f->fx_reads-1]); if(!step(f,'N')) return false; *v=&animations[0]; return true; }
static bool has_animation(void *c,MarvelStatusEndAnimator *a,const char *name,bool *v) { Fixture *f=c; assert(a==&animations[0]&&!strcmp(name,"End")); if(!step(f,'H')) return false; *v=f->has_end; return true; }
static bool play_animation(void *c,MarvelStatusEndFX *x,const char *name,bool arg,float speed) { Fixture *f=c; assert(x==&fx[f->fx_reads-1]&&!strcmp(name,"End")&&!arg&&speed==1.0f); return step(f,'P'); }
static bool override(void *c,MarvelStatusEndFX *x,bool has,bool v) { Fixture *f=c; assert(x==&fx[f->fx_reads-1]&&has&&v); return step(f,'D'); }
static bool stop(void *c,MarvelStatusEndFX *x) { Fixture *f=c; assert(x==&fx[f->fx_reads-1]); return step(f,'S'); }
static bool clear_fx(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFXField field) { Fixture *f=c; assert(a==&owner&&field==(MarvelStatusEndFXField)f->types[f->type_reads-1]); return step(f,'C'); }
static bool retained(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndRetainedField field) { Fixture *f=c; assert(a==&owner&&(unsigned)field<3u); return step(f,"BRY"[field]); }
static bool flash(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFlashRef **v) { Fixture *f=c; assert(a==&owner&&f->flash_reads<3); if(!step(f,'L')) return false; *v=&flashes[f->flash_reads++]; return true; }
static bool flash_active(void *c,MarvelStatusEndFlashRef *r,bool *v) { Fixture *f=c; assert(r==&flashes[0]); if(!step(f,'V')) return false; *v=f->flash_active; return true; }
static bool slow(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFlashRef **v) { Fixture *f=c; assert(a==&owner); if(!step(f,'W')) return false; *v=&flashes[f->slow_same?1:3]; return true; }
static bool stop_flash(void *c,MarvelStatusEndFlashRef *r) { Fixture *f=c; assert(r==&flashes[2]); return step(f,'Z'); }
static bool enemy_flash(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFlashRef **v) { Fixture *f=c; assert(a==&owner); if(!step(f,'J')) return false; *v=&flashes[4]; return true; }
static bool flash_anim(void *c,MarvelStatusEndFlashRef *r,MarvelStatusEndFlashRef **v) { Fixture *f=c; assert(r==&flashes[4]); if(!step(f,'M')) return false; *v=&flashes[5]; return true; }
static bool burn_flash(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFlashRef **v) { Fixture *f=c; assert(a==&owner); if(!step(f,'G')) return false; *v=&flashes[f->enemy_same?5:6]; return true; }
static bool stop_tinted(void *c,MarvelOriginalStatusOwner *a) { Fixture *f=c; assert(a==&owner); return step(f,'K'); }
static bool offset(void *c,MarvelOriginalStatusOwner *a) { Fixture *f=c; assert(a==&owner); return step(f,'O'); }
static bool char_animator(void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndAnimator **v) { Fixture *f=c; assert(a==&owner); if(!step(f,'I')) return false; *v=&animations[1]; return true; }
static bool white(void *c,MarvelStatusEndAnimator *a) { Fixture *f=c; assert(a==&animations[1]); return step(f,'X'); }
static bool singleton(void *c,MarvelStatusEndAudioManager **v) { Fixture *f=c; if(!step(f,'u')) return false; *v=f->null_audio?NULL:&audio; return true; }
static bool char_info(void *c,MarvelOriginalStatusOwner *a,const MarvelStatusEndCharacterInfo **v) { Fixture *f=c; assert(a==&owner); if(!step(f,'i')) return false; *v=f->null_info?NULL:&info; return true; }
static bool sound(void *c,const MarvelStatusEndCharacterInfo *a,const MarvelStatusEndSoundID **v) { Fixture *f=c; assert(a==&info); if(!step(f,'s')) return false; *v=f->null_id?NULL:&sound_id; return true; }
static bool play_sound(void *c,MarvelStatusEndAudioManager *a,const MarvelStatusEndSoundID *id,int32_t arg) { Fixture *f=c; assert(a==&audio&&id==(f->null_id?NULL:&sound_id)&&arg==-1); return step(f,'p'); }
static const MarvelStatusEndOps ops={qualify,type,fx_field,active,fx_animator,has_animation,play_animation,override,stop,clear_fx,retained,flash,flash_active,slow,stop_flash,enemy_flash,flash_anim,burn_flash,stop_tinted,offset,char_animator,white,singleton,char_info,sound,play_sound};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
#define CH MARVEL_STATUS_END_CHARACTER
#define EN MARVEL_STATUS_END_ENEMY
#define PL MARVEL_STATUS_END_PLAYER
static void check(Fixture *f,const MarvelStatusEndOps *o,const char *trace,MarvelStatusListResult expected) { MarvelStatusListResult r=marvel_original_character_status_end(o,f,&owner,&row,f->method); if(r!=expected||strcmp(f->trace,trace)) fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,trace,(int)expected); assert(r==expected&&!strcmp(f->trace,trace)); ++cases; }
#define CHECK(t,r) check(&f,&ops,t,r)
int main(void) {
    Fixture f=fresh(CH,0); f.has_fx=true; CHECK("QTFFAFNHFPFDCLV",DONE);
    f=fresh(CH,0); f.has_fx=true; f.has_end=false; CHECK("QTFFAFNHFSCLV",DONE);
    f=fresh(CH,0); f.has_fx=true; f.active=false; CHECK("QTFFACLV",DONE);
    f=fresh(CH,0); CHECK("QTFLV",DONE);
    f=fresh(CH,0); f.flash_active=true; CHECK("QTFLVLW",DONE);
    f=fresh(CH,0); f.flash_active=f.slow_same=true; CHECK("QTFLVLWLZ",DONE);
    f=fresh(CH,0); f.has_fx=true; f.null_fx_at=2; CHECK("QTFF",INC);
    f=fresh(CH,1); f.has_fx=true; CHECK("QTFFAFSCBR",DONE);
    f=fresh(CH,1); f.has_fx=true; f.active=false; CHECK("QTFFACBR",DONE);
    f=fresh(CH,1); CHECK("QTFBR",DONE);
    f=fresh(CH,4); f.has_fx=true; CHECK("QTFFAFPFDCOIXY",DONE);
    f=fresh(CH,4); f.has_fx=true; f.active=false; CHECK("QTFFACOIXY",DONE);
    f=fresh(CH,4); CHECK("QTFOIXY",DONE);
    f=fresh(CH,2); CHECK("QT",DONE);
    f=fresh(CH,99); CHECK("QT",DONE);
    f=fresh(EN,1); f.enemy_same=true; CHECK("QTJMGKTFBR",DONE);
    f=fresh(EN,1); CHECK("QTJMGTFBR",DONE);
    f=fresh(EN,2); f.types[1]=0; CHECK("QTTFLV",DONE);
    f=fresh(PL,3); CHECK("QTuispT",DONE);
    f=fresh(PL,3); f.null_id=true; CHECK("QTuispT",DONE);
    f=fresh(PL,3); f.null_audio=true; CHECK("QTuis",INC);
    f=fresh(PL,3); f.null_info=true; CHECK("QTui",INC);
    f=fresh(PL,3); f.types[1]=1; CHECK("QTuispTFBR",DONE);
    { MarvelStatusEndOps missing=ops; missing.override_die_on_finish=NULL; f=fresh(CH,4); f.has_fx=true; check(&f,&missing,"QTFFAFPF",INC); }
    { const char *t="QTFFAFNHFPFDCLVLWLZ"; char prefix[64]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(CH,0); f.has_fx=f.flash_active=f.slow_same=true; f.fail=i; CHECK(prefix,i==1?NS:INC); } }
    { const char *t="QTFFAFPFDCOIXY"; char prefix[64]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(CH,4); f.has_fx=true; f.fail=i; CHECK(prefix,i==1?NS:INC); } }
    { const char *t="QTuispTFBR"; char prefix[64]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(PL,3); f.types[1]=1; f.fail=i; CHECK(prefix,i==1?NS:INC); } }
    printf("PASS %u original Character status-end cases\n",cases); return 0;
}
