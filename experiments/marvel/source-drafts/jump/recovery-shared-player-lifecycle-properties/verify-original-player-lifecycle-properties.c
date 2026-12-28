#include "marvel_original_player_lifecycle_properties.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int token;};struct MOJumpPlayerInfo{int token;};struct MOCombatRing{int token;};struct MOPlayerBaseSave{int token;};struct MOPlayerGameSave{int token;};
typedef struct{char trace[24];unsigned n,fail,method;bool leaving,finish,should,flip_finish,have_info,have_save,bad_cast,null_cast;uint8_t index;MOJumpActor a;MOJumpPlayerInfo info;MOCombatRing ring,*stored_ring;MOPlayerBaseSave save;MOPlayerGameSave game;} F;
static bool hit(F*f,char c){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool owns(void*v,const MOPlayerLifecyclePropertyCall*c,unsigned m){F*f=v;assert(c->actor==&f->a&&c->source_visit==8&&m==f->method);return hit(f,'Q');}
#define A F*f=v;assert(a==&f->a)
static bool rb(void*v,MOJumpActor*a,MOPlayerLifecycleBoolField field,bool*out){A;if(field==MO_PLAYER_LEAVING_GAME){*out=f->leaving;return hit(f,'l');}assert(field==MO_PLAYER_FINISH_CELEBRATION);if(f->flip_finish)f->finish=!f->finish;*out=f->finish;return hit(f,'f');}
static bool wb(void*v,MOJumpActor*a,MOPlayerLifecycleBoolField field,bool x){A;switch(field){case MO_PLAYER_LEAVING_GAME:if(!hit(f,'L'))return false;f->leaving=x;return true;case MO_PLAYER_FINISH_CELEBRATION:if(!hit(f,'F'))return false;f->finish=x;return true;case MO_PLAYER_SHOULD_CELEBRATE:assert(!x);if(!hit(f,'C'))return false;f->should=x;return true;default:assert(0);return false;}}
static bool ri(void*v,MOJumpActor*a,MOJumpPlayerInfo**out){A;*out=f->have_info?&f->info:0;return hit(f,'I');}
static bool rx(void*v,MOJumpActor*a,uint8_t*out){A;*out=f->index;return hit(f,'x');}
static bool wx(void*v,MOJumpActor*a,uint8_t x){A;if(!hit(f,'X'))return false;f->index=x;return true;}
static bool rr(void*v,MOJumpActor*a,MOCombatRing**out){A;*out=f->stored_ring;return hit(f,'r');}
static bool wr(void*v,MOJumpActor*a,MOCombatRing*x){A;if(!hit(f,'R'))return false;f->stored_ring=x;return true;}
#undef A
static bool saves(void*v,MOJumpPlayerInfo*i,MOPlayerBaseSave**out){F*f=v;assert(i==&f->info);*out=f->have_save?&f->save:0;return hit(f,'S');}
static bool cast(void*v,MOPlayerBaseSave*b,MOPlayerGameSave**out){F*f=v;assert(!b||b==&f->save);*out=b&&!f->null_cast?&f->game:0;return hit(f,'c')&&!f->bad_cast;}
static MOOriginalPlayerLifecyclePropertyOps ops(F*f){return (MOOriginalPlayerLifecyclePropertyOps){f,owns,rb,wb,ri,rx,wx,rr,wr,saves,cast};}
#define RESET(m) do{f.n=0;f.trace[0]=0;memset(f.trace,0,sizeof f.trace);f.method=m;}while(0)
int main(void){F f={.method=9439,.leaving=true};MOOriginalPlayerLifecyclePropertyOps o=ops(&f);MOPlayerLifecyclePropertyCall c={&f.a,8};bool b=false;assert(mo_original_player_get_is_leaving_game(&o,&c,&b)&&b&&!strcmp(f.trace,"Ql"));RESET(9440);assert(mo_original_player_set_is_leaving_game(&o,&c,false)&&!f.leaving&&!strcmp(f.trace,"QL"));
 RESET(9450);f.finish=true;b=false;assert(mo_original_player_get_finish_celebration(&o,&c,&b)&&b&&!strcmp(f.trace,"Qf"));RESET(9451);f.should=true;assert(mo_original_player_set_finish_celebration(&o,&c,true)&&!f.should&&!strcmp(f.trace,"QFfC"));RESET(9451);f.should=true;assert(mo_original_player_set_finish_celebration(&o,&c,false)&&f.should&&!strcmp(f.trace,"QFf"));RESET(9451);f.flip_finish=true;assert(mo_original_player_set_finish_celebration(&o,&c,false)&&!f.should&&!strcmp(f.trace,"QFfC"));f.flip_finish=false;
 RESET(9443);assert(mo_original_player_set_player_index(&o,&c,UINT8_MAX)&&f.index==UINT8_MAX&&!strcmp(f.trace,"QX"));RESET(9442);uint8_t x=0;assert(mo_original_player_get_player_index(&o,&c,&x)&&x==UINT8_MAX&&!strcmp(f.trace,"Qx"));
 RESET(9514);MOCombatRing*r=&f.ring;assert(mo_original_player_get_combat_ring(&o,&c,&r)&&!r&&!strcmp(f.trace,"Qr"));RESET(9515);assert(mo_original_player_set_combat_ring(&o,&c,&f.ring)&&f.stored_ring==&f.ring&&!strcmp(f.trace,"QR"));RESET(9514);assert(mo_original_player_get_combat_ring(&o,&c,&r)&&r==&f.ring&&!strcmp(f.trace,"Qr"));RESET(9515);assert(mo_original_player_set_combat_ring(&o,&c,0)&&!f.stored_ring);
 RESET(9471);MOJumpPlayerInfo*i=&f.info;assert(mo_original_player_get_player_info(&o,&c,&i)&&!i&&!strcmp(f.trace,"QI"));f.have_info=true;RESET(9470);assert(mo_original_iplayer_get_player_info(&o,&c,&i)&&i==&f.info&&!strcmp(f.trace,"QI"));RESET(9471);assert(mo_original_player_get_player_info(&o,&c,&i)&&i==&f.info&&!strcmp(f.trace,"QI"));
 RESET(9478);f.have_info=false;MOPlayerGameSave*s=&f.game;assert(mo_original_player_get_current_save(&o,&c,&s)&&!s&&!strcmp(f.trace,"QIc"));RESET(9478);f.have_info=true;assert(mo_original_player_get_current_save(&o,&c,&s)&&!s&&!strcmp(f.trace,"QISc"));RESET(9478);f.have_save=true;assert(mo_original_player_get_current_save(&o,&c,&s)&&s==&f.game&&!strcmp(f.trace,"QISc"));
 for(unsigned j=1;j<=4;j++){RESET(9478);f.fail=j;s=0;assert(!mo_original_player_get_current_save(&o,&c,&s)&&!s&&f.n==j&&!strncmp(f.trace,"QISc",j));}f.fail=0;RESET(9478);f.bad_cast=true;s=0;assert(!mo_original_player_get_current_save(&o,&c,&s)&&!s);f.bad_cast=false;RESET(9478);f.null_cast=true;s=&f.game;assert(!mo_original_player_get_current_save(&o,&c,&s)&&s==&f.game);f.null_cast=false;
 RESET(9439);b=true;f.fail=2;assert(!mo_original_player_get_is_leaving_game(&o,&c,&b)&&b);f.fail=0;RESET(9451);f.should=true;f.fail=3;assert(!mo_original_player_set_finish_celebration(&o,&c,true)&&f.should);puts("PASS 26 original Player retained lifecycle property cases (abstract only)");return 0;}
#undef RESET
