#include "marvel_original_character_overlay_registration.h"
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalComponentCall C;typedef MarvelOriginalAnimatorCall N;
#define D MARVEL_COMPONENT_COMPLETE
#define I MARVEL_COMPONENT_INCOMPLETE
#define S MARVEL_COMPONENT_NOT_STARTED
typedef struct F{char t[64];unsigned n;bool has,own,bad;char fail;R overlay,owner,path;unsigned mode;}F;
static bool e(F*f,char k){f->t[f->n++]=k;return f->fail!=k;}
static bool phase(void*x,const A*a,MarvelCharacterOverlayPhase m){F*f=x;return a->object==1&&a->source_visit==10&&f->own&&m==f->mode;}
static bool has(void*x,const A*a,bool*b){F*f=x;(void)a;*b=f->has;return e(f,'H');}
static bool make(void*x,const A*a,R*r){(void)a;*r=2;return e(x,'N');}
static bool literal(void*x,const A*a,R*r){(void)a;*r=3;return e(x,'L');}
static bool cv(void*x,const A*a,R r,unsigned m,C*v){F*f=x;(void)a;*v=(C){f->bad?9:r,m};return e(f,m==1185?'n':'p');}
static bool cm(void*x,const C*c,unsigned m){(void)x;return c->component==2&&c->source_visit==m;}
static bool name(void*x,const C*c,R r){return c->component==2&&r==3&&e(x,'W');}
static bool ca(void*x,const A*a,R*r){(void)a;*r=4;return e(x,'A');}
static bool path(void*x,const A*a,R r,R*p){F*f=x;(void)a;*p=f->path;return r==4&&e(f,'P');}
static bool oa(void*x,const C*c,R*r){*r=5;return c->component==2&&e(x,'a');}
static bool av(void*x,const C*c,R r,N*v){*v=(N){r,16842};return c->component==2&&e(x,'v');}
static bool ap(void*x,const N*n,R p){F*f=x;return n->animator==5&&p==f->path&&e(f,'s');}
static bool of(void*x,const A*a,R*r){F*f=x;(void)a;*r=f->overlay;return e(f,'R');}
static bool os(void*x,const A*a,R r){F*f=x;(void)a;if(!e(f,r?'F':'Z'))return false;f->overlay=r;return true;}
static bool rv(void*x,const A*a,MarvelComponentMethod m,R r,A*v){(void)r;*v=(A){a->object,m};return e(x,'V');}
static bool cb(void*x,const A*a,MarvelComponentMethod m,R r){(void)x;(void)r;return a->object==1&&a->source_visit==(unsigned)m;}
static bool co(void*x,const C*c,MarvelComponentMethod m){(void)x;return c->component==2&&c->source_visit==(unsigned)m;}
static bool lf(void*x,const A*a,R*r){(void)a;*r=6;return e(x,'l');}
static bool la(void*x,const A*a,R l,R r){(void)a;return l==6&&r==2&&e(x,'+');}
static bool lr(void*x,const A*a,R l,R r,bool*b){(void)a;*b=true;return l==6&&r==2&&e(x,'-');}
static bool sv(void*x,const A*a,R r,C*v){(void)a;*v=(C){r,1183};return e(x,'o');}
static bool ev(void*x,const A*a,R r,MarvelComponentMethod m,MarvelComponentMethod*d,C*v){(void)a;*d=m;*v=(C){r,m};return e(x,m==1196?'E':'U');}
static bool so(void*x,const C*c,R r){F*f=x;(void)c;if(!e(f,'O'))return false;f->owner=r;return true;}
static MarvelComponentLifecycleOps lc={.owns_character_body=cb,.owns_component_body=co,.components_field=lf,.list_add=la,.list_remove=lr,.component_setter_visit=sv,.resolve_event_visit=ev,.set_owner_field=so};
static MarvelCharacterOverlayRegistrationOps ops={.component=&lc,.owns_phase=phase,.has_overlay_virtual=has,.new_overlay_1271=make,.overlay_literal=literal,.component_visit=cv,.owns_component_method=cm,.store_name=name,.character_animator=ca,.character_animator_path=path,.overlay_animator=oa,.animator_path_visit=av,.set_animator_path_16842=ap,.overlay_field=of,.store_overlay_field=os,.registration_visit=rv};
static const A actor={1,10};static unsigned count;
#define CK(p) do{++count;if(!(p)){fprintf(stderr,"FAIL %u: %s\n",count,#p);return 1;}}while(0)
static F fresh(unsigned mode){F f={0};f.mode=mode;f.own=true;f.has=true;f.path=7;return f;}
#define INIT(f) marvel_original_character_overlay_registration(&ops,&(f),&actor,MARVEL_CHAR_OVERLAY_INIT)
#define UNINIT(f) marvel_original_character_overlay_registration(&ops,&(f),&actor,MARVEL_CHAR_OVERLAY_UNINIT)
int main(void){F f=fresh(5363);
 CK(INIT(f)==D&&!strcmp(f.t,"HNLnWAPpavsFRVl+oOE")&&f.overlay==2&&f.owner==1);
 f=fresh(5363);f.has=false;CK(INIT(f)==D&&!strcmp(f.t,"H")&&!f.overlay);
 f=fresh(5363);f.own=false;CK(INIT(f)==S&&!f.n);
 f=fresh(5363);f.fail='N';CK(INIT(f)==I&&!strcmp(f.t,"HN"));
 f=fresh(5363);f.bad=true;CK(INIT(f)==I&&!strcmp(f.t,"HNLn"));
 f=fresh(5363);f.fail='s';CK(INIT(f)==I&&!strcmp(f.t,"HNLnWAPpavs")&&!f.overlay);
 f=fresh(5363);f.path=0;CK(INIT(f)==D&&f.overlay==2);
 f=fresh(5363);f.fail='+';CK(INIT(f)==I&&f.overlay==2&&!f.owner&&!strcmp(f.t,"HNLnWAPpavsFRVl+"));
 f=fresh(5364);f.overlay=2;f.owner=1;CK(UNINIT(f)==D&&!strcmp(f.t,"RRVUl-oOZ")&&!f.overlay&&!f.owner);
 f=fresh(5364);CK(UNINIT(f)==D&&!strcmp(f.t,"R"));
 f=fresh(5364);f.overlay=2;f.owner=1;f.fail='U';CK(UNINIT(f)==I&&!strcmp(f.t,"RRVU")&&f.overlay==2&&f.owner==1);
 f=fresh(5364);f.overlay=2;f.owner=1;f.fail='O';CK(UNINIT(f)==I&&!strcmp(f.t,"RRVUl-oO")&&f.overlay==2&&f.owner==1);
 f=fresh(5364);f.overlay=2;f.owner=1;f.fail='Z';CK(UNINIT(f)==I&&!strcmp(f.t,"RRVUl-oOZ")&&f.overlay==2&&!f.owner);
 f=fresh(5363);{C v={2,1185};CK(marvel_original_component_set_name(&ops,&f,&v,3)==D&&!strcmp(f.t,"W"));}
 f=fresh(5363);{C v={2,1224};CK(marvel_original_overlay_set_animation_path(&ops,&f,&v,7)==D&&!strcmp(f.t,"avs"));}
 printf("PASS %u original overlay registration checks\n",count);return 0;}
