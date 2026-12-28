#include "marvel_original_character_attack_result.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCharacter{int token;};struct MarvelOriginalAttackResult{int token;};
struct MarvelOriginalDamageVictim{int token;};struct MarvelOriginalAttackExtra{int token;};
typedef struct{MarvelOriginalCharacter c,other[2];MarvelOriginalAttackResult result;MarvelOriginalDamageVictim victim[2];MarvelOriginalAttackExtra extra[2];
char trace[96];size_t n,fail_at;bool authority,connected,cast_ok[2],knockdown,duplicate_extra,dead,flipped;
int32_t kind,current_hp,current_armor,raw_hp,hp_loss,armor_loss;MarvelOriginalAttackPosition pos;unsigned victims,casts,extras;}F;
static bool step(F*f,char t){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=t;f->trace[f->n]=0;return f->n!=f->fail_at;}
#define CTX F*f=v;assert(c==&f->c)
static bool qual(void*v,MarvelOriginalCharacter*c,MarvelOriginalAttackResult*r){F*f=v;return step(f,'Q')&&c==&f->c&&r==&f->result;}
static bool pending(void*v,MarvelOriginalCharacter*c,MarvelOriginalAttackResult*r){CTX;assert(r==&f->result);return step(f,'P');}
#define READC(name,type,field,tag) static bool name(void*v,MarvelOriginalCharacter*c,type*out){CTX;*out=f->field;return step(f,tag);}
READC(current,int32_t,current_hp,'C')
READC(armor,int32_t,current_armor,'A')
READC(authority,bool,authority,'R')
READC(hp,int32_t,raw_hp,'h')
READC(dead,bool,dead,'d')
READC(position,MarvelOriginalAttackPosition,pos,'p')
READC(flipped,bool,flipped,'f')
static bool process(void*v,MarvelOriginalCharacter*c,MarvelOriginalAttackResult*r,int32_t mode){CTX;assert(r==&f->result&&mode==0);if(!step(f,'V'))return false;f->current_hp=999;f->current_armor=999;f->raw_hp=80;f->dead=false;f->flipped=true;f->pos=(MarvelOriginalAttackPosition){1,2,3};return true;}
static bool connected(void*v,bool*out){F*f=v;*out=f->connected;return step(f,'N');}
static bool kind(void*v,MarvelOriginalAttackResult*r,int32_t*out){F*f=v;assert(r==&f->result);*out=f->kind;return step(f,'T');}
static bool victim(void*v,MarvelOriginalAttackResult*r,MarvelOriginalDamageVictim**out){F*f=v;assert(r==&f->result&&f->victims<2);*out=&f->victim[f->victims++];return step(f,'I');}
static bool cast(void*v,MarvelOriginalDamageVictim*d,MarvelOriginalCharacter**out){F*f=v;assert(f->casts<2&&d==&f->victim[f->casts]);unsigned n=f->casts++;*out=f->cast_ok[n]?&f->other[n]:NULL;return step(f,'K');}
static bool knockdown(void*v,MarvelOriginalCharacter*c,bool*out){F*f=v;assert(c==&f->other[1]);*out=f->knockdown;return step(f,'D');}
static bool write_kind(void*v,MarvelOriginalAttackResult*r,int32_t k){F*f=v;assert(r==&f->result&&k==2);if(!step(f,'W'))return false;f->kind=k;return true;}
static bool extra(void*v,MarvelOriginalAttackResult*r,int32_t h,int32_t loss,bool d,MarvelOriginalAttackPosition p,bool flip,int32_t al,MarvelOriginalAttackExtra**out){F*f=v;assert(r==&f->result&&h==f->raw_hp&&loss==f->hp_loss&&al==f->armor_loss);assert(d==f->dead&&p.x==f->pos.x&&p.y==f->pos.y&&p.z==f->pos.z&&flip==f->flipped&&f->extras<2);unsigned n=f->extras++;*out=&f->extra[f->duplicate_extra?0:n];return step(f,'E');}
static bool to(void*v,MarvelOriginalCharacter*s,MarvelOriginalCharacter*r,int32_t id,MarvelOriginalAttackExtra*e,bool a,bool b){F*f=v;assert(s==&f->c&&r==s&&id==54&&a&&b&&e==&f->extra[0]);if(!step(f,'S'))return false;f->raw_hp=81;f->dead=true;f->flipped=false;f->pos=(MarvelOriginalAttackPosition){4,5,6};return true;}
static bool all(void*v,MarvelOriginalCharacter*s,int32_t id,MarvelOriginalAttackExtra*e,bool a,bool b){F*f=v;assert(s==&f->c&&id==33&&!a&&!b&&f->extras>0&&e==&f->extra[f->extras-1]);return step(f,'B');}
static F sample(bool auth,bool conn,int32_t k){F f={0};f.authority=auth;f.connected=conn;f.kind=k;f.cast_ok[0]=true;f.cast_ok[1]=true;f.knockdown=true;f.current_hp=70;f.current_armor=20;f.hp_loss=30;f.armor_loss=10;return f;}
static MarvelOriginalAttackResultOps ops(F*f){return(MarvelOriginalAttackResultOps){.ctx=f,.qualify=qual,.write_pending_result=pending,.get_current_hp=current,.get_reinforced_armor_hp=armor,.process_attack_result=process,.get_has_authority=authority,.get_network_connected=connected,.get_result_kind=kind,.get_victim=victim,.cast_victim_character=cast,.get_is_in_state_knockdown=knockdown,.set_result_kind=write_kind,.get_hp=hp,.get_is_dead=dead,.get_position=position,.get_horizontal_flipped=flipped,.new_attack_result_extra=extra,.send_message_to=to,.send_message_all=all};}
static MarvelOriginalResultStatus run(F*f){MarvelOriginalAttackResultOps o=ops(f);return marvel_original_character_internal_process_attack_result(&o,&f->c,&f->result,100,30);}
static void expect(F*f,MarvelOriginalResultStatus s,const char*trace){assert(run(f)==s);assert(!strcmp(f->trace,trace));}
int main(void){
 unsigned cases=0;
 F f=sample(true,true,0);expect(&f,MARVEL_ORIGINAL_RESULT_COMPLETE,"QPCAVRhdpfEB");++cases;
 f=sample(false,false,0);expect(&f,MARVEL_ORIGINAL_RESULT_COMPLETE,"QPCAVRNhdpfEB");++cases;
 f=sample(false,true,5);expect(&f,MARVEL_ORIGINAL_RESULT_COMPLETE,"QPCAVRNThdpfEShdpfEB");assert(f.kind==5);++cases;
 f=sample(false,true,0);f.cast_ok[0]=false;expect(&f,MARVEL_ORIGINAL_RESULT_COMPLETE,"QPCAVRNTIKhdpfEShdpfEB");assert(f.kind==0);++cases;
 f=sample(false,true,0);f.knockdown=false;expect(&f,MARVEL_ORIGINAL_RESULT_COMPLETE,"QPCAVRNTIKIKDhdpfEShdpfEB");assert(f.kind==0);++cases;
 const char*longest="QPCAVRNTIKIKDWhdpfEShdpfEB";
 f=sample(false,true,0);expect(&f,MARVEL_ORIGINAL_RESULT_COMPLETE,longest);assert(f.kind==2);++cases;
 f=sample(false,true,0);f.cast_ok[1]=false;expect(&f,MARVEL_ORIGINAL_RESULT_INCOMPLETE,"QPCAVRNTIKIK");++cases;
 f=sample(false,true,0);f.duplicate_extra=true;expect(&f,MARVEL_ORIGINAL_RESULT_INCOMPLETE,"QPCAVRNTIKIKDWhdpfEShdpfE");++cases;
 for(size_t i=1;i<=strlen(longest);++i){f=sample(false,true,0);f.fail_at=i;
 assert(run(&f)==(i==1?MARVEL_ORIGINAL_RESULT_NOT_STARTED:MARVEL_ORIGINAL_RESULT_INCOMPLETE));assert(f.n==i&&!strncmp(f.trace,longest,i));++cases;}
 f=sample(true,false,0);MarvelOriginalAttackResultOps o=ops(&f);
 assert(marvel_original_character_internal_process_attack_result(&o,&f.other[0],&f.result,100,30)==MARVEL_ORIGINAL_RESULT_NOT_STARTED&&!strcmp(f.trace,"Q"));++cases;
 f=sample(true,true,0);o=ops(&f);o.get_network_connected=NULL;o.send_message_to=NULL;
 assert(marvel_original_character_internal_process_attack_result(&o,&f.c,&f.result,100,30)==MARVEL_ORIGINAL_RESULT_COMPLETE&&!strcmp(f.trace,"QPCAVRhdpfEB"));++cases;
 f=sample(false,true,0);o=ops(&f);o.get_network_connected=NULL;
 assert(marvel_original_character_internal_process_attack_result(&o,&f.c,&f.result,100,30)==MARVEL_ORIGINAL_RESULT_INCOMPLETE&&!strcmp(f.trace,"QPCAVR"));++cases;
 f=sample(true,false,0);o=ops(&f);o.send_message_all=NULL;
 assert(marvel_original_character_internal_process_attack_result(&o,&f.c,&f.result,100,30)==MARVEL_ORIGINAL_RESULT_NOT_STARTED&&f.n==0);++cases;
 f=sample(true,false,0);f.current_hp=INT32_MAX;f.current_armor=INT32_MIN;f.hp_loss=1;f.armor_loss=-1;o=ops(&f);
 assert(marvel_original_character_internal_process_attack_result(&o,&f.c,&f.result,INT32_MIN,INT32_MAX)==MARVEL_ORIGINAL_RESULT_COMPLETE);++cases;
 printf("PASS %u original result orchestration checks (opaque tokens only)\n",cases);return 0;
}
