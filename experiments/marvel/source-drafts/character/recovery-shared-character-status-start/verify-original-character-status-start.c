#include "marvel_original_character_status_start.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusOwner{int opaque;}; struct MarvelOriginalStatusRow{int opaque;}; struct MarvelStatusEndFX{int opaque;}; struct MarvelStatusStartString{int opaque;}; struct MarvelStatusStartPool{int opaque;}; struct MarvelStatusStartObject{int opaque;}; struct MarvelStatusStartAnimationID{int opaque;}; struct MarvelStatusEndFlashRef{int opaque;}; struct MarvelStatusEndAudioManager{int opaque;}; struct MarvelStatusEndCharacterInfo{int opaque;}; struct MarvelStatusEndSoundID{int opaque;};
static MarvelOriginalStatusOwner owner; static MarvelOriginalStatusRow row; static MarvelStatusEndFX old_fx,new_fx; static MarvelStatusStartString paths[2],name; static MarvelStatusStartPool pool; static MarvelStatusStartObject object; static MarvelStatusStartAnimationID ids[2]; static MarvelStatusEndFlashRef flash; static MarvelStatusEndAudioManager audio; static MarvelStatusEndCharacterInfo info; static MarvelStatusEndSoundID sound;
static unsigned cases;
typedef struct Fixture { MarvelStatusStartMethod method; int32_t types[2]; unsigned type_reads,path_reads,id_reads,n,fail; bool active,empty_path,right,empty_id,null_pool,null_spawn,null_audio; MarvelStatusEndFX *current; char trace[96]; } Fixture;
static Fixture fresh(MarvelStatusStartMethod m,int32_t t){Fixture f={0};f.method=m;f.types[0]=f.types[1]=t;f.active=f.empty_id=true;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static MarvelStatusEndFXField field(Fixture*f){return (MarvelStatusEndFXField)(f->type_reads?f->types[f->type_reads-1]:0);}
static bool qualify(void*c,MarvelOriginalStatusOwner*a,MarvelOriginalStatusRow*r,MarvelStatusStartMethod m){Fixture*f=c;assert(a==&owner&&m==f->method&&r==(m==MARVEL_STATUS_START_SHOW_SLOW?NULL:&row));return step(f,'Q');}
static bool type(void*c,MarvelOriginalStatusRow*r,int32_t*v){Fixture*f=c;assert(r==&row&&f->type_reads<2);if(!step(f,'T'))return false;*v=f->types[f->type_reads++];return true;}
static bool fx_field(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndFXField k,MarvelStatusEndFX**v){Fixture*f=c;assert(a==&owner&&k==field(f));if(!step(f,'F'))return false;*v=f->current;return true;}
static bool active(void*c,MarvelStatusEndFX*x,bool*v){Fixture*f=c;assert(x==&old_fx&&x==f->current);if(!step(f,'A'))return false;*v=f->active;return true;}
static bool despawn(void*c,MarvelStatusEndFX*x){Fixture*f=c;assert(x==&old_fx&&x==f->current);return step(f,'D');}
static bool clear(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndFXField k){Fixture*f=c;assert(a==&owner&&k==field(f));if(!step(f,'C'))return false;f->current=NULL;return true;}
static bool path(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndFXField k,const MarvelStatusStartString**v){Fixture*f=c;assert(a==&owner&&k==field(f)&&f->path_reads<2);if(!step(f,'P'))return false;*v=&paths[f->path_reads++];return true;}
static bool empty(void*c,const MarvelStatusStartString*p,bool*v){Fixture*f=c;assert(p==&paths[0]);if(!step(f,'E'))return false;*v=f->empty_path;return true;}
static bool offset(void*c,MarvelOriginalStatusOwner*a,MarvelStatusStartVector3*v){Fixture*f=c;assert(a==&owner);if(!step(f,'O'))return false;*v=(MarvelStatusStartVector3){2,3,4};return true;}
static bool facing(void*c,MarvelOriginalStatusOwner*a,bool*v){Fixture*f=c;assert(a==&owner);if(!step(f,'R'))return false;*v=f->right;return true;}
static bool singleton(void*c,MarvelStatusStartPool**v){Fixture*f=c;if(!step(f,'M'))return false;*v=f->null_pool?NULL:&pool;return true;}
static bool position(void*c,MarvelOriginalStatusOwner*a,MarvelStatusStartVector3*v){Fixture*f=c;assert(a==&owner);if(!step(f,'V'))return false;*v=(MarvelStatusStartVector3){10,20,30};return true;}
static bool spawn(void*c,MarvelStatusStartPool*p,const MarvelStatusStartString*s,MarvelStatusStartVector3 v,bool b1,bool b2,bool b3,int32_t id,MarvelStatusStartObject**out){Fixture*f=c;assert(p==&pool&&s==&paths[1]&&!b1&&!b2&&b3&&id==-1&&v.x==10.0f+(f->right?2.0f:-2.0f)&&v.y==20.0f+(3.0f+0.003f)&&v.z==34.0f);if(!step(f,'S'))return false;*out=f->null_spawn?NULL:&object;return true;}
static bool cast(void*c,MarvelStatusStartObject*p,MarvelStatusEndFX**v){Fixture*f=c;assert(p==(f->null_spawn?NULL:&object));if(!step(f,'X'))return false;*v=p?&new_fx:NULL;return true;}
static bool publish(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndFXField k,MarvelStatusEndFX*x){Fixture*f=c;assert(a==&owner&&k==field(f)&&x==(f->null_spawn?NULL:&new_fx));if(!step(f,'W'))return false;f->current=x;return true;}
static bool link_offset(void*c,MarvelStatusEndFX*x,MarvelStatusStartVector3 v){Fixture*f=c;assert(x==&new_fx&&v.x==(f->right?2.0f:-2.0f)&&v.y==3.0f+0.003f&&v.z==4.0f);return step(f,'L');}
static bool link(void*c,MarvelStatusEndFX*x,MarvelOriginalStatusOwner*a){Fixture*f=c;assert(x==&new_fx&&a==&owner);return step(f,'K');}
static bool die(void*c,MarvelStatusEndFX*x,bool v){Fixture*f=c;assert(x==&new_fx&&v==(field(f)!=MARVEL_STATUS_END_BURNING_FX));return step(f,'Y');}
static bool animation(void*c,MarvelStatusEndFX*x,const MarvelStatusStartAnimationID**v){Fixture*f=c;assert(x==&new_fx&&f->id_reads<2);if(!step(f,'J'))return false;*v=&ids[f->id_reads++];return true;}
static bool id_empty(void*c,const MarvelStatusStartAnimationID*p,bool*v){Fixture*f=c;assert(p==&ids[0]);if(!step(f,'I'))return false;*v=f->empty_id;return true;}
static bool id_value(void*c,const MarvelStatusStartAnimationID*p,const MarvelStatusStartString**v){Fixture*f=c;assert(p==&ids[1]);if(!step(f,'N'))return false;*v=&name;return true;}
static bool play(void*c,MarvelStatusEndFX*x,const char*s,bool b,float rate){Fixture*f=c;assert(x==&new_fx&&!b&&rate==1.0f&&!strcmp(s,field(f)==MARVEL_STATUS_END_BURNING_FX?"Active":"Start"));return step(f,'B');}
static bool play_id(void*c,MarvelStatusEndFX*x,const MarvelStatusStartString*s,bool b,float rate){Fixture*f=c;assert(x==&new_fx&&s==&name&&!b&&rate==1.0f);return step(f,'b');}
static bool over(void*c,MarvelStatusEndFX*x,bool has,bool v){Fixture*f=c;assert(x==&new_fx&&has&&!v);return step(f,'Z');}
static bool timer(void*c,MarvelOriginalStatusOwner*a,float v){Fixture*f=c;assert(a==&owner&&v==0.0f);return step(f,'t');}
static bool hits(void*c,MarvelOriginalStatusOwner*a,int32_t v){Fixture*f=c;assert(a==&owner&&v==0);return step(f,'h');}
static bool burn_flash(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndFlashRef**v){Fixture*f=c;assert(a==&owner);if(!step(f,'G'))return false;*v=&flash;return true;}
static bool start_flash(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndFlashRef*x,int32_t v){Fixture*f=c;assert(a==&owner&&x==&flash&&v==2);return step(f,'g');}
static bool audio_get(void*c,MarvelStatusEndAudioManager**v){Fixture*f=c;if(!step(f,'u'))return false;*v=f->null_audio?NULL:&audio;return true;}
static bool char_info(void*c,MarvelOriginalStatusOwner*a,const MarvelStatusEndCharacterInfo**v){Fixture*f=c;assert(a==&owner);if(!step(f,'i'))return false;*v=&info;return true;}
static bool start_sound(void*c,const MarvelStatusEndCharacterInfo*a,const MarvelStatusEndSoundID**v){Fixture*f=c;assert(a==&info);if(!step(f,'s'))return false;*v=&sound;return true;}
static bool play_sound(void*c,MarvelStatusEndAudioManager*a,const MarvelStatusEndSoundID*x,int32_t id){Fixture*f=c;assert(a==&audio&&x==&sound&&id==-1);return step(f,'p');}
static const MarvelStatusEndOps base={.type=type,.fx_field=fx_field,.fx_active=active,.play_animation=play,.override_die_on_finish=over,.clear_fx_field=clear,.enemy_burning_flash_field=burn_flash,.audio_singleton=audio_get,.current_character_info=char_info,.play_sound=play_sound};
static const MarvelStatusStartOps ops={qualify,despawn,path,empty,offset,facing,singleton,position,spawn,cast,publish,link_offset,link,die,animation,id_empty,id_value,play_id,timer,hits,start_flash,start_sound};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
#define CH MARVEL_STATUS_START_CHARACTER
#define EN MARVEL_STATUS_START_ENEMY
#define PL MARVEL_STATUS_START_PLAYER
#define SHOW MARVEL_STATUS_START_SHOW_SLOW
static void check(Fixture*f,const char*trace,MarvelStatusListResult want){MarvelStatusListResult r=marvel_original_character_status_start(&base,&ops,f,&owner,f->method==SHOW?NULL:&row,f->method);if(r!=want||strcmp(f->trace,trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,trace,(int)want);assert(r==want&&!strcmp(f->trace,trace));++cases;}
#define BURN "QTFPEORMPVSXWFLFKFYFBFZ"
#define SLOW "QTFPEORMPVSXWFLFKFYFFJIBFZ"
#define DYNAMIC "QTFPEORMPVSXWFLFKFYFFJIFJNbFZ"
#define COSMIC "QTFPEORMPVSXWFLFKFYFBFZth"
int main(void){
 Fixture f=fresh(CH,1);check(&f,BURN,DONE);assert(f.current==&new_fx);
 f=fresh(CH,1);f.right=true;check(&f,BURN,DONE);
 f=fresh(CH,1);f.empty_path=true;check(&f,"QTFPE",DONE);
 f=fresh(CH,1);f.current=&old_fx;f.empty_path=true;check(&f,"QTFFAFDCPE",DONE);assert(!f.current);
 f=fresh(CH,1);f.current=&old_fx;f.active=false;f.empty_path=true;check(&f,"QTFFACPE",DONE);assert(!f.current);
 f=fresh(CH,0);check(&f,SLOW,DONE);
 f=fresh(CH,0);f.empty_id=false;check(&f,DYNAMIC,DONE);
 f=fresh(SHOW,0);check(&f,"QFPEORMPVSXWFLFKFYFFJIBFZ",DONE);
 f=fresh(CH,4);check(&f,COSMIC,DONE);
 f=fresh(CH,4);f.empty_path=true;check(&f,"QTFPEth",DONE);
 f=fresh(CH,1);f.null_pool=true;check(&f,"QTFPEORMPV",INC);
 f=fresh(CH,1);f.null_spawn=true;check(&f,"QTFPEORMPVSXWF",INC);assert(!f.current);
 f=fresh(CH,2);check(&f,"QT",DONE);
 f=fresh(CH,99);check(&f,"QT",DONE);
 f=fresh(EN,1);f.empty_path=true;check(&f,"QTGgTFPE",DONE);
 f=fresh(EN,2);f.types[1]=4;f.empty_path=true;check(&f,"QTTFPEth",DONE);
 f=fresh(PL,3);check(&f,"QTuispT",DONE);
 f=fresh(PL,3);f.null_audio=true;check(&f,"QTuis",INC);
 f=fresh(PL,3);f.types[1]=1;f.empty_path=true;check(&f,"QTuispTFPE",DONE);
 {struct{int32_t type;const char*t;bool dynamic;} paths_test[]={{0,DYNAMIC,true},{4,COSMIC,false}};unsigned j,i;char prefix[96];for(j=0;j<sizeof paths_test/sizeof paths_test[0];++j)for(i=1;i<=strlen(paths_test[j].t);++i){memcpy(prefix,paths_test[j].t,i);prefix[i]=0;f=fresh(CH,paths_test[j].type);f.empty_id=!paths_test[j].dynamic;f.fail=i;check(&f,prefix,i==1?NS:INC);}}
 printf("PASS %u original Character status-start cases\n",cases);return 0;
}
