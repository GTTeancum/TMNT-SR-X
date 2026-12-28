#include "marvel_original_camera_reset_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef MarvelOriginalScreenVec3 V3;
typedef struct F {
 int ids[20];bool own,faded,render;
 int32_t cheat_field,cheats[4];unsigned cheat_reads,render_reads,used,failed,allocated,stores,updates,restores;
 char trace[160];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool gsize(void *v,Ref c,V2 *out){F *f=v;assert(owns(v,c));*out=(V2){1,2};return ev(f,'S');}
static bool ssize(void *v,Ref c,V2 p){F *f=v;assert(owns(v,c)&&p.x==3&&p.y==4);return ev(f,'s');}
static bool z2(void *v,V2 *out){F *f=v;*out=(V2){0};return ev(f,'2');}
static bool z3(void *v,V3 *out){F *f=v;*out=(V3){0};return ev(f,'3');}
static bool empty(void *v,MarvelOriginalScreenRect *out){F *f=v;*out=(MarvelOriginalScreenRect){0};return ev(f,'E');}
static bool pos2(void *v,Ref c,V2 p){F *f=v;assert(owns(v,c)&&p.x==0&&p.y==0);return ev(f,'p');}
#define SIMPLE(name,ch) static bool name(void *v,Ref c){F *f=v;assert(owns(v,c));return ev(f,ch);}
SIMPLE(init,'I')
SIMPLE(reset,'R')
SIMPLE(deadzone,'n')
SIMPLE(render_null,'u')
SIMPLE(hud_null,'h')
SIMPLE(uninit,'U')
static bool position(void *v,Ref c,V3 *out){F *f=v;assert(owns(v,c));*out=(V3){7,8,9};return ev(f,'P');}
static bool cheat_field(void *v,Ref c,int32_t *out){F *f=v;assert(owns(v,c));*out=f->cheat_field;return ev(f,'C');}
static bool cheat_mgr(void *v,Ref *out){F *f=v;*out=ref(f,1);return ev(f,'M');}
static bool cheat(void *v,Ref m,int32_t k,int32_t *out){F *f=v;assert(eq(m,ref(f,1))&&k==7&&f->cheat_reads<4);*out=f->cheats[f->cheat_reads++];return ev(f,'c');}
static bool restore_pos(void *v,Ref c,V3 p){F *f=v;assert(owns(v,c)&&p.x==7&&p.y==8&&p.z==9);if(!ev(f,'p'))return false;++f->restores;return true;}
static bool targets(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=ref(f,2);return ev(f,'T');}
static bool clear(void *v,Ref a){F *f=v;assert(eq(a,ref(f,2)));return ev(f,'t');}
static bool vec2(void *v,Ref c,MarvelOriginalCameraVec2Field field,V2 p){F *f=v;assert(owns(v,c)&&field>=0&&field<6&&p.x==0&&p.y==0);return ev(f,(char)('a'+field));}
static bool vec3(void *v,Ref c,MarvelOriginalCameraVec3Field field,V3 p){F *f=v;assert(owns(v,c)&&field>=0&&field<3&&p.x==0&&p.y==0&&p.z==0);return ev(f,(char)('A'+field));}
static bool scalar(void *v,Ref c,MarvelOriginalCameraFloatField field,float p){F *f=v;assert(owns(v,c)&&p==0);return ev(f,field?'j':'i');}
static bool zone(void *v,Ref c,MarvelOriginalScreenRect p){F *f=v;assert(owns(v,c)&&p.x==0&&p.width==0);return ev(f,'z');}
static bool new_list(void *v,MarvelOriginalCameraResetList kind,Ref *out){F *f=v;assert((unsigned)kind==f->allocated);*out=ref(f,3+f->allocated++);return ev(f,'N');}
static bool store_list(void *v,Ref c,MarvelOriginalCameraResetList kind,Ref a){F *f=v;assert(owns(v,c)&&eq(a,ref(f,3+kind))&&(unsigned)kind==f->stores);if(!ev(f,'l'))return false;++f->stores;return true;}
static bool group_dir(void *v,Ref c,int32_t x){F *f=v;assert(owns(v,c)&&x==0);return ev(f,'g');}
static bool horizontal(void *v,Ref c,int32_t x){F *f=v;assert(owns(v,c)&&x==0);return ev(f,'d');}
static bool shake(void *v,Ref c,V2 p){F *f=v;assert(owns(v,c)&&p.x==0&&p.y==0);return ev(f,'k');}
#define FL(name,ch,val) static bool name(void *v,Ref c,float p){F *f=v;assert(owns(v,c)&&p==(val));return ev(f,ch);}
FL(min_speed,'1',100.0f)
FL(max_speed,'4',280.0f)
FL(accel,'5',400.0f)
FL(max_follow,'6',60.0f)
FL(follow_accel,'7',400.0f)
FL(delay,'8',0.0f)
static bool force(void *v,Ref c,bool b){F *f=v;assert(owns(v,c)&&b);return ev(f,'F');}
static bool vertical(void *v,Ref c,bool b){F *f=v;assert(owns(v,c)&&!b);return ev(f,'V');}
static bool update(void *v,Ref c,float d){F *f=v;assert(owns(v,c)&&d==0);if(!ev(f,'Q'))return false;++f->updates;return true;}
static bool faded(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->faded;return ev(f,'Y');}
static bool fader(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=ref(f,10);return ev(f,'G');}
static bool black(void *v,MarvelOriginalCameraColor *out){F *f=v;*out=(MarvelOriginalCameraColor){0,0,0,255};return ev(f,'B');}
static bool fade(void *v,Ref r,float d,MarvelOriginalCameraColor c){F *f=v;assert(eq(r,ref(f,10))&&d==0&&c.r==0&&c.a==255);return ev(f,'J');}
static bool reset_fade(void *v,Ref r){F *f=v;assert(eq(r,ref(f,10)));return ev(f,'H');}
static bool set_faded(void *v,Ref c,bool b){F *f=v;assert(owns(v,c)&&!b);return ev(f,'y');}
static bool render(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=f->render?ref(f,11+f->render_reads):(Ref){0};++f->render_reads;return ev(f,'W');}
static bool dispose(void *v,Ref r){F *f=v;assert(eq(r,ref(f,12)));return ev(f,'D');}
static MarvelOriginalCameraResetOps ops(F *f){return (MarvelOriginalCameraResetOps){f,owns,gsize,ssize,z2,z3,empty,pos2,init,position,reset,cheat_field,cheat_mgr,cheat,restore_pos,targets,clear,vec2,vec3,scalar,zone,new_list,store_list,group_dir,horizontal,shake,min_speed,max_speed,accel,max_follow,follow_accel,delay,deadzone,force,vertical,update,faded,fader,black,fade,reset_fade,set_faded,render,dispose,render_null,hud_null,uninit};}
static unsigned run(F base,const char *trace,unsigned updates,unsigned restores)
{
 F f=base;MarvelOriginalCameraResetOps o=ops(&f);assert(marvel_original_camera_reset_base(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.stores==3&&f.updates==updates&&f.restores==restores);
 if(strcmp(f.trace,trace)){fprintf(stderr,"expected %s\nactual %s\n",trace,f.trace);assert(false);}
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);assert(marvel_original_camera_reset_base(ref(&t,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true},"PRCTt2ai2bEz3A3B3C2c2d2ejNlNlNlg2fd2k145678nMcFVQYGHy",1,0);
 passed+=run((F){.own=true,.cheat_field=1,.cheats={2,3,2,4},.faded=true},"PRCMcMcpTt2ai2bEz3A3B3C2c2d2ejNlNlNlg2fd2k145678nMcMcFVQYGBJy",1,1);
 passed+=run((F){.own=true,.cheat_field=1,.cheats={2,4,2,3}},"PRCMcMcTt2ai2bEz3A3B3C2c2d2ejNlNlNlg2fd2k145678nMcMcYGHy",0,0);
 F f={.own=true};MarvelOriginalCameraResetOps o=ops(&f);V2 old={0};
 assert(marvel_original_camera_set_screen_size(ref(&f,0),&o,(V2){3,4},&old)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&old.x==1&&old.y==2&&!strcmp(f.trace,"Ss"));++passed;
 f=(F){.own=true};o=ops(&f);assert(marvel_original_camera_init(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"2pI"));++passed;
 f=(F){.own=true,.render=true};o=ops(&f);assert(marvel_original_camera_uninit(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"WWDuTthU"));++passed;
 f=(F){.own=true};o=ops(&f);assert(marvel_original_camera_uninit(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"WTthU"));++passed;
 printf("PASS %u original shared camera reset lifecycle cases\n",passed);return 0;
}
