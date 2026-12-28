#include "marvel_original_player_spawn_in.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOSpawnInOccurrence{int n;};struct MOStartStateOccurrence{int n;};struct MOEnginePlayerInfo{int n;};struct MOJumpPlayerInfo{int n;};struct MOJumpHeroInfo{int n;};struct MOJumpCharacterInfo{int n;};struct MOStartScene{int n;};struct MOSpawnPlayfield{int n;};struct MOSpawnHeightmapInfo{int n;};struct MOSpawnAudioManager{int n;};struct MOSpawnSoundID{int n;};struct MOStartContextManager{int n;};struct MOJumpFSM{int n;};struct MOJumpCutscene{int n;};
typedef struct{char log[56];unsigned n,fail,sounds,changes;bool start,forced,drop,null_info,bad_cast,no_ci,other_hero,no_height,no_field,no_audio;float z;MOJumpActor actor;MOSpawnInOccurrence occ;MOStartStateOccurrence child;MOEnginePlayerInfo engine;MOJumpPlayerInfo info;MOJumpHeroInfo hero[2];MOJumpCharacterInfo ci;MOStartScene scene;MOSpawnPlayfield field;MOSpawnHeightmapInfo heightmap;MOSpawnAudioManager audio;MOSpawnSoundID sound;MOStartContextManager ctx;MOJumpFSM fsm;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOSpawnInOccurrence*q,MOEnginePlayerInfo*i,bool s,bool forced){A;assert(q==&f->occ&&i==(f->null_info?NULL:&f->engine)&&s==f->start&&forced==f->forced);return mark(f,'Q');}
static bool scene(void*x,MOStartScene**out){F*f=x;if(!mark(f,'S'))return false;*out=&f->scene;return true;}
static bool field(void*x,MOStartScene*s,MOSpawnPlayfield**out){F*f=x;assert(s==&f->scene);if(!mark(f,'F'))return false;*out=f->no_field?NULL:&f->field;return true;}
static bool pos2(void*x,MOJumpActor*a,MOJumpVec2*out){A;if(!mark(f,'p'))return false;*out=(MOJumpVec2){2,3};return true;}
static bool height_at(void*x,MOSpawnPlayfield*p,MOJumpVec2 v,MOSpawnHeightmapInfo**out){F*f=x;assert(p==&f->field&&v.x==2&&v.y==3);if(!mark(f,'H'))return false;*out=f->no_height?NULL:&f->heightmap;return true;}
static bool pos(void*x,MOJumpActor*a,MOJumpVec3*out){A;if(!mark(f,'P'))return false;*out=(MOJumpVec3){2,3,f->z};return true;}
static bool height(void*x,MOSpawnHeightmapInfo*h,int16_t*out){F*f=x;assert(h==&f->heightmap);if(!mark(f,'h'))return false;*out=-2;return true;}
static bool drop_write(void*x,MOJumpActor*a,bool v){A;assert(v==(!f->forced&&(!f->start||f->z>-2)));if(!mark(f,'D'))return false;f->drop=v;return true;}
static bool drop_read(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'d'))return false;*out=f->drop;return true;}
static bool cast(void*x,MOEnginePlayerInfo*i,MOJumpPlayerInfo**out){F*f=x;assert(i==(f->null_info?NULL:&f->engine));if(!mark(f,'C')||f->bad_cast)return false;*out=i?&f->info:NULL;return true;}
static bool set_info(void*x,MOJumpActor*a,MOJumpPlayerInfo*i){A;assert(i==&f->info);return mark(f,'I');}
static bool ci(void*x,MOJumpActor*a,MOJumpCharacterInfo**out){A;if(!mark(f,'K'))return false;*out=f->no_ci?NULL:&f->ci;return true;}
static bool current_hero(void*x,MOJumpPlayerInfo*i,MOJumpHeroInfo**out){F*f=x;assert(i==&f->info);if(!mark(f,'U'))return false;*out=&f->hero[0];return true;}
static bool hero(void*x,MOJumpActor*a,MOJumpHeroInfo**out){A;if(!mark(f,'V'))return false;*out=&f->hero[f->other_hero];return true;}
static bool audio(void*x,MOSpawnAudioManager**out){F*f=x;if(!mark(f,'A'))return false;*out=f->no_audio?NULL:&f->audio;return true;}
static bool sound(void*x,MOJumpCharacterInfo*i,MOSpawnSoundID**out){F*f=x;assert(i==&f->ci);if(!mark(f,'X'))return false;*out=&f->sound;return true;}
static bool play(void*x,MOSpawnAudioManager*m,MOSpawnSoundID*s,int32_t a){F*f=x;assert(m==&f->audio&&s==&f->sound&&a==-1);if(!mark(f,'Y'))return false;++f->sounds;return true;}
static bool claim(void*x,MOJumpActor*a,const MOSpawnInOccurrence*q,const MOStartStateOccurrence**out){A;assert(q==&f->occ);if(!mark(f,'J'))return false;*out=&f->child;return true;}
static bool own_select(void*x,MOJumpActor*a,const MOStartStateOccurrence*q,bool reset){A;assert(q==&f->child&&!reset);return mark(f,'q');}
static bool context(void*x,MOStartContextManager**out){F*f=x;if(!mark(f,'M'))return false;*out=&f->ctx;return true;}
static bool editor(void*x,MOStartContextManager*c,bool*out){F*f=x;assert(c==&f->ctx);if(!mark(f,'E'))return false;*out=false;return true;}
static bool info(void*x,MOJumpActor*a,MOJumpPlayerInfo**out){A;if(!mark(f,'L'))return false;*out=f->null_info?NULL:&f->info;return true;}
static bool cut(void*x,MOJumpActor*a,MOJumpCutscene**out){A;if(!mark(f,'N'))return false;*out=NULL;return true;}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'f'))return false;*out=&f->fsm;return true;}
static bool change(void*x,MOJumpFSM*s,uint8_t state){F*f=x;assert(s==&f->fsm&&state==(f->null_info?0:5));if(!mark(f,'T'))return false;++f->changes;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.position=pos,.current_character_info=ci};MOOriginalJumpTickTailOps t={.shared=&o,.fsm_field=fsm,.change_state=change};MOOriginalPlayerStartStateOps s={.shared=&o,.fsm=&t,.owns_select_start_state=own_select,.context_manager_singleton=context,.editor_mode=editor,.player_info_field=info,.current_cutscene_field=cut};MOOriginalPlayerWaitForLoadOps w={.select=&s,.active_scene=scene};MOOriginalPlayerSpawnInOps p={.wait=&w,.owns_spawn_in=own,.playfield=field,.position2d=pos2,.height_at_pos=height_at,.height=height,.write_spawn_dropping_in=drop_write,.read_spawn_dropping_in=drop_read,.cast_game_player_info=cast,.set_player_info_virtual=set_info,.player_info_current_hero=current_hero,.hero_info_field=hero,.audio_manager_singleton=audio,.spawn_sound=sound,.play_sound_virtual=play,.claim_select_start_state=claim};return marvel_original_player_spawn_in(&p,&f->actor,&f->occ,f->null_info?NULL:&f->engine,f->start,f->forced);}
static unsigned tests;
static void check(F f,bool ok,const char*t,unsigned sounds,unsigned changes){assert(run(&f)==ok&&!strcmp(f.log,t)&&f.sounds==sounds&&f.changes==changes);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.start=true,.z=3};const char*full="QSFpHPhDCIKdUVAKXYJqMELNfT";check(f,true,full,1,1);fail_each(f,full);
 f.z=-2;check(f,true,"QSFpHPhDCIKdJqMELNfT",0,1);f.z=NAN;check(f,true,"QSFpHPhDCIKdJqMELNfT",0,1);
 f.z=3;f.forced=true;check(f,true,"QSFpHPhDCIKdJqMELNfT",0,1);
 f.forced=false;f.other_hero=true;check(f,true,"QSFpHPhDCIKdUVJqMELNfT",0,1);
 f.other_hero=false;f.start=false;f.no_height=true;check(f,true,"QSFpHDCIKdUVAKXYJqMELNfT",1,1);
 f.null_info=true;check(f,false,"QSFpHDCKd",0,0);
 f.no_ci=true;check(f,true,"QSFpHDCKJqMELfT",0,1);
 f=(F){.start=true,.z=3,.no_field=true};check(f,false,"QSFp",0,0);
 f.no_field=false;f.no_audio=true;check(f,false,"QSFpHPhDCIKdUVAKX",0,0);
 f.no_audio=false;f.bad_cast=true;check(f,false,"QSFpHPhDC",0,0);
 printf("PASS %u shared original Player SpawnIn host cases\n",tests);return 0;}
