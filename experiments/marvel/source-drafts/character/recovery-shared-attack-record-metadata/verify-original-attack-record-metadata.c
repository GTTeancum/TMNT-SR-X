#include "marvel_original_attack_record_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelAttackRecordMetadata{int opaque;};struct MarvelDamageRecord{int opaque;};struct MarvelDamageRecordActor{int opaque;};struct MarvelDamageRecordString{int opaque;};
static MarvelAttackRecordMetadata result;static MarvelDamageRecord info[2];static MarvelDamageRecordActor victim,owner;static MarvelDamageRecordString name,undefined_name;static unsigned cases;
typedef struct Fixture{MarvelAttackRecordMethod method;int32_t kinds[3],ids[2],arg;MarvelDamageRecord *infos[2],*arg_info;MarvelDamageRecordActor *arg_victim;bool no_cast,bad_cast,null_name,null_owner;unsigned n,fail,k_reads,id_reads,info_reads;char trace[32];}Fixture;
static Fixture fresh(MarvelAttackRecordMethod m){Fixture f={0};f.method=m;f.arg=7;f.arg_info=&info[0];f.arg_victim=&victim;f.infos[0]=&info[0];f.infos[1]=&info[1];return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qual_result(void*c,MarvelAttackRecordMetadata*r,MarvelAttackRecordMethod m){Fixture*f=c;assert(r==&result&&m==f->method);return step(f,'Q');}
static bool qual_damage(void*c,MarvelDamageRecord*r,MarvelAttackRecordMethod m){Fixture*f=c;assert(r==&info[0]&&m==f->method);return step(f,'D');}
static bool ctor(void*c,MarvelAttackRecordMetadata*r){Fixture*f=c;assert(r==&result);return step(f,'O');}
static bool set_victim(void*c,MarvelAttackRecordMetadata*r,MarvelDamageRecordActor*a){Fixture*f=c;assert(r==&result&&a==f->arg_victim);return step(f,'V');}
static bool set_result(void*c,MarvelAttackRecordMetadata*r,int32_t v){Fixture*f=c;assert(r==&result&&v==(f->method==MARVEL_ATTACK_RECORD_BASE_CTOR_EXPLICIT?f->arg:1));return step(f,'R');}
static bool set_info(void*c,MarvelAttackRecordMetadata*r,MarvelDamageRecord*i){Fixture*f=c;assert(r==&result&&i==f->arg_info);return step(f,'I');}
static bool get_result(void*c,MarvelAttackRecordMetadata*r,int32_t*v){Fixture*f=c;assert(r==&result&&f->k_reads<3);if(!step(f,'K'))return false;*v=f->kinds[f->k_reads++];return true;}
static bool get_info(void*c,MarvelAttackRecordMetadata*r,MarvelDamageRecord**v){Fixture*f=c;assert(r==&result&&f->info_reads<2);if(!step(f,'G'))return false;*v=f->infos[f->info_reads++];return true;}
static bool cast_info(void*c,MarvelDamageRecord*r,MarvelDamageRecord**v){Fixture*f=c;assert(r==f->infos[0]);if(!step(f,'C'))return false;*v=f->bad_cast?&info[1]:(f->no_cast?NULL:r);return true;}
static bool damage_owner(void*c,MarvelDamageRecord*r,MarvelDamageRecordActor**v){Fixture*f=c;assert(r==f->infos[1]);if(!step(f,'W'))return false;*v=f->null_owner?NULL:&owner;return true;}
static bool enum_name(void*c,bool extended,int32_t k,const MarvelDamageRecordString**v){Fixture*f=c;assert(k==f->arg&&extended==(f->method==MARVEL_ATTACK_RECORD_EX_GET_NAME&&k>=2&&k<10));if(!step(f,extended?'X':'E'))return false;*v=f->null_name?NULL:&name;return true;}
static bool undef(void*c,const MarvelDamageRecordString**v){Fixture*f=c;if(!step(f,'U'))return false;*v=&undefined_name;return true;}
static bool id(void*c,MarvelDamageRecord*r,int32_t*v){Fixture*f=c;assert(r==&info[0]&&f->id_reads<2);if(!step(f,'A'))return false;*v=f->ids[f->id_reads++];return true;}
static const MarvelAttackRecordMetadataOps ops={qual_result,qual_damage,ctor,set_victim,set_result,set_info,get_result,get_info,cast_info,damage_owner,enum_name,undef,id};
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
#define BC MARVEL_ATTACK_RECORD_BASE_CTOR_DEFAULT
#define BE MARVEL_ATTACK_RECORD_BASE_CTOR_EXPLICIT
#define EC MARVEL_ATTACK_RECORD_EX_CTOR
#define BD MARVEL_ATTACK_RECORD_BASE_DID_DAMAGE
#define ED MARVEL_ATTACK_RECORD_EX_DID_DAMAGE
#define DI MARVEL_ATTACK_RECORD_EX_DAMAGE_INFO
#define IN MARVEL_ATTACK_RECORD_BASE_INSTIGATOR
#define BN MARVEL_ATTACK_RECORD_BASE_GET_NAME
#define EN MARVEL_ATTACK_RECORD_EX_GET_NAME
#define VA MARVEL_ATTACK_RECORD_DAMAGE_VALID
#define MI MARVEL_ATTACK_RECORD_DAMAGE_MULTI_INFINITE
static void check(Fixture*f,const char*t,MarvelDamageRecordStatus r,MarvelDamageRecordStatus want){if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace));++cases;}
#define CTOR(t,s) check(&f,t,marvel_original_attack_record_construct(&ops,&f,&result,f.method,f.arg_victim,f.arg_info,f.arg),s)
#define DID(t,s) check(&f,t,marvel_original_attack_record_did_damage(&ops,&f,&result,f.method,&v),s)
#define INFO(t,s) check(&f,t,marvel_original_attack_record_damage_info_ex(&ops,&f,&result,&d),s)
#define INST(t,s) check(&f,t,marvel_original_attack_record_instigator(&ops,&f,&result,&a),s)
#define NAME(t,s) check(&f,t,marvel_original_attack_record_result_name(&ops,&f,&result,f.method,f.arg,&n),s)
#define READY(t,s) check(&f,t,marvel_original_damage_record_readiness(&ops,&f,&info[0],f.method,&v),s)
int main(void){Fixture f=fresh(BC);bool v=false;MarvelDamageRecord*d=NULL;MarvelDamageRecordActor*a=NULL;const MarvelDamageRecordString*n=NULL;
 CTOR("QOVRI",DONE);f=fresh(BE);f.arg=-3;CTOR("QOVRI",DONE);f=fresh(EC);f.arg_victim=NULL;f.arg_info=NULL;CTOR("QOVRI",DONE);
 f=fresh(BD);DID("QK",DONE);assert(v);f=fresh(BD);f.kinds[0]=2;DID("QK",DONE);assert(!v);
 f=fresh(ED);DID("QK",DONE);assert(v);f=fresh(ED);f.kinds[0]=1;f.kinds[1]=2;DID("QKK",DONE);assert(v);f=fresh(ED);f.kinds[0]=1;f.kinds[1]=4;f.kinds[2]=3;DID("QKKK",DONE);assert(v);f=fresh(ED);f.kinds[0]=3;f.kinds[1]=0;f.kinds[2]=2;DID("QKKK",DONE);assert(!v);
 f=fresh(DI);INFO("QGC",DONE);assert(d==&info[0]);f=fresh(DI);f.no_cast=true;INFO("QGC",DONE);assert(!d);f=fresh(DI);f.infos[0]=NULL;INFO("QGC",DONE);assert(!d);f=fresh(DI);f.bad_cast=true;d=&info[1];INFO("QGC",INC);assert(d==&info[1]);
 f=fresh(IN);INST("QGGW",DONE);assert(a==&owner);f=fresh(IN);f.infos[0]=NULL;INST("QG",DONE);assert(!a);f=fresh(IN);f.infos[1]=NULL;a=&victim;INST("QGG",INC);assert(a==&victim);f=fresh(IN);f.null_owner=true;INST("QGGW",DONE);assert(!a);
 f=fresh(BN);f.arg=0;NAME("QE",DONE);assert(n==&name);f=fresh(BN);f.arg=-1;f.null_name=true;NAME("QE",DONE);assert(!n);f=fresh(BN);f.arg=2;NAME("QU",DONE);assert(n==&undefined_name);f=fresh(EN);f.arg=1;NAME("QE",DONE);assert(n==&name);f=fresh(EN);f.arg=2;NAME("QX",DONE);assert(n==&name);f=fresh(EN);f.arg=9;NAME("QX",DONE);assert(n==&name);f=fresh(EN);f.arg=10;NAME("QU",DONE);assert(n==&undefined_name);
 f=fresh(VA);READY("DA",DONE);assert(!v);f=fresh(VA);f.ids[0]=-1;READY("DA",DONE);assert(v);f=fresh(MI);f.ids[0]=INT32_MIN;READY("DA",DONE);assert(v);f=fresh(MI);f.ids[0]=1;f.ids[1]=INT32_MIN+1;READY("DAA",DONE);assert(v);f=fresh(MI);f.ids[0]=1;f.ids[1]=INT32_MIN;READY("DAA",DONE);assert(!v);
 {const char*t="QOVRI";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(EC);f.fail=i;CTOR(p,i==1?NS:INC);}}
 {const char*t="QKKK";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(ED);f.kinds[0]=1;f.kinds[1]=4;f.kinds[2]=3;f.fail=i;v=false;DID(p,i==1?NS:INC);assert(!v);}}
 {const char*t="QGGW";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(IN);f.fail=i;a=&victim;INST(p,i==1?NS:INC);assert(a==&victim);}}
 {const char*t="DAA";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(MI);f.ids[1]=INT32_MIN+1;f.fail=i;v=false;READY(p,i==1?NS:INC);assert(!v);}}
 printf("PASS %u original attack record metadata cases\n",cases);return 0;}
