/* Host callback order fixture only; no actual native source UI or audio. */
#include "marvel_product_prologue_dialog_notice.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef struct {
 char trace[256];size_t count;bool current,authority,old,show,subtitles,portrait,active;
 size_t lines;int32_t index;const void*text_ref,*old_ref;MarvelPrologueDialogString sound;
 float duration;unsigned resets,writes;
} Fixture;
static int identities[11];
#define S(z) ((MarvelPrologueDialogString){(const uint8_t*)(z),sizeof(z)-1})
static void logg(Fixture*f,char c){assert(f->count+1<sizeof f->trace);f->trace[f->count++]=c;f->trace[f->count]=0;}
static bool eq(MarvelPrologueDialogString a,MarvelPrologueDialogString b){return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static bool binding(void*u,const MarvelPrologueDialogBinding*b){Fixture*f=u;return f->current&&b->registry==identities&&b->context==identities+2&&b->dialog==identities+4&&b->context_id==1&&b->ticket==2&&b->generation==3;}
static bool dispatch(void*u,const MarvelPrologueDialogBinding*b,const MarvelPrologueDialogNotice*n){Fixture*f=u;return f->authority&&binding(u,b)&&n->actual_message==identities+8;}
static bool base(void*u,const MarvelPrologueDialogBinding*b,const MarvelPrologueDialogNotice*n){assert(dispatch(u,b,n));logg(u,'B');return true;}
static bool speaker(void*u,MarvelPrologueDialogString s){assert(eq(s,S("Nova")));logg(u,'s');return true;}
static bool sound(void*u,MarvelPrologueDialogString s){Fixture*f=u;f->sound=s;logg(u,'a');return true;}
static bool marker(void*u,MarvelPrologueDialogString s){assert(!s.size&&s.data);logg(u,'m');return true;}
static bool readsound(void*u,MarvelPrologueDialogString*out){Fixture*f=u;*out=f->sound;logg(u,'q');return true;}
static bool old(void*u,bool*out){Fixture*f=u;*out=f->old;logg(u,'o');return true;}
static bool show(void*u,bool*out){Fixture*f=u;*out=f->show;logg(u,'h');return true;}
static bool setshow(void*u,bool v){Fixture*f=u;f->show=v;logg(u,v?'H':'i');return true;}
static bool timer(void*u,float v){assert(v==0);logg(u,'t');return true;}
static bool readtext(void*u,const void**out){Fixture*f=u;*out=f->text_ref;logg(u,'r');return true;}
static bool oldtext(void*u,const void*v){Fixture*f=u;f->old_ref=v;f->old=v!=NULL;logg(u,'O');return true;}
static bool subtitles(void*u,bool*out){Fixture*f=u;*out=f->subtitles;logg(u,'u');return true;}
static bool hud(void*u,bool v){Fixture*f=u;assert(v==f->subtitles);logg(u,'U');return true;}
static bool text(void*u,MarvelPrologueDialogString s){Fixture*f=u;assert(eq(s,S("voNovaTest")));f->text_ref=identities+10;logg(u,'T');return true;}
static bool clear(void*u,bool v){assert(!v);logg(u,'c');return true;}
static bool lines(void*u,size_t*out){Fixture*f=u;*out=f->lines;logg(u,'l');return true;}
static bool advance(void*u,float v){Fixture*f=u;f->duration=v;logg(u,'d');return true;}
static bool has(void*u,MarvelPrologueDialogString s,bool*out){Fixture*f=u;assert(eq(s,S("PortraitNova")));*out=f->portrait;logg(u,'p');return true;}
static bool selectp(void*u,MarvelPrologueDialogString s){assert(eq(s,S("PortraitNova")));logg(u,'P');return true;}
static bool visible(void*u,bool v){Fixture*f=u;assert(v==f->portrait);logg(u,'V');return true;}
static bool find(void*u,MarvelPrologueDialogString s,int32_t*out){Fixture*f=u;assert(eq(s,f->sound));*out=f->index;logg(u,'f');return true;}
static bool params(void*u,int32_t i){Fixture*f=u;assert(i==f->index);++f->resets;logg(u,'R');return true;}
static bool active(void*u,MarvelPrologueDialogString s,bool*out){Fixture*f=u;assert(eq(s,S("Nova")));*out=f->active;logg(u,'k');return true;}
static bool param(void*u,int32_t i,const char*k,float v){Fixture*f=u;assert(i==f->index&&!strcmp(k,"CharActive")&&v==(f->active?1.f:0.f));++f->writes;logg(u,'W');return true;}
static void check(Fixture*f,const char*expected){assert(!strcmp(f->trace,expected));f->count=0;f->trace[0]=0;}
int main(void){
 Fixture f={.current=true,.authority=true,.subtitles=true,.portrait=true,.active=false,.lines=2,.index=2606,.text_ref=identities+9};
 MarvelPrologueDialogBinding b={identities,identities+1,identities+2,identities+3,identities+4,identities+5,identities+6,identities+7,1,2,3};
 MarvelPrologueDialogNoticeOps p={&f,binding,dispatch,base,speaker,sound,marker,readsound,old,show,setshow,timer,readtext,oldtext,subtitles,hud,text,clear,lines,advance,has,selectp,visible,find,params,active,param};
 MarvelPrologueDialogNoticeOwner o={0};assert(marvel_prologue_dialog_notice_prepare(&o,&b,&p));
 MarvelPrologueDialogNotice n={.actual_message=identities+8,.actual_payload=identities+9,.speaker=S("Nova"),.sound=S("VO/Test"),.loc=S("voNovaTest"),.duration=4.655f};
 for(unsigned i=0;i<3;i++){n.id=(unsigned[]){0,9,14}[i];assert(marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"B");}
 n.id=25;assert(marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"B");
 n.id=29;assert(marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"BsaoHtrOuUTcldpPVfRkW");
 assert(f.old_ref==identities+9&&f.duration==4.655f&&f.resets==1&&f.writes==1);
 f.lines=1;f.portrait=false;f.index=-1;f.subtitles=false;
 assert(marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"BsaohrOuUTclpVf"); /* no timer, block advance, portrait select or missing-ID parameter writes */
 n.id=26;n.sound=S("VO/Other");assert(marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"Bq");
 n.sound=S("VO/Test");assert(marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"BqamrOit");
 assert(!f.show&&f.sound.size==0&&f.resets==1&&f.writes==1);
 f.authority=false;assert(!marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"");f.authority=true;
 f.current=false;assert(!marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"");f.current=true;
 n.id=27;assert(!marvel_prologue_dialog_notice_dispatch(&o,&n));check(&f,"");
 n.id=25;n.sound=S("VOBubble_test");assert(!marvel_prologue_dialog_notice_dispatch(&o,&n)&&o.failed);check(&f,"B");
 puts("HOST original Prologue dialog source order fixture PASS; no actual UI/audio");return 0;
}
