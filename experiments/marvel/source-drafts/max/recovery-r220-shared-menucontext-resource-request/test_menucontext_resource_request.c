#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menucontext_resource_request.h"
typedef struct F { char trace[64]; unsigned n,fail; bool denied; MarvelOriginalAnimatorRef manager,pixel,menu,texture_reply,menu_reply,arg_path; unsigned writes_menu,writes_pixel; } F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
static bool own(A,unsigned method){assert(method==13895);return H('O');}
static bool prefix(A){F*f=v;return H('P')&&!f->denied;}
static bool manager(A,MarvelOriginalAnimatorRef*out){F*f=v;*out=f->manager;return H('M');}
static bool literal(A,MarvelOriginalMenuContextResourceLiteral l,MarvelOriginalAnimatorRef*out){assert(l==MARVEL_MENU_CONTEXT_EMPTY_STRING||l==MARVEL_MENU_CONTEXT_TRANSPARENT_PIXEL);*out=l==MARVEL_MENU_CONTEXT_EMPTY_STRING?21:22;return H(l==MARVEL_MENU_CONTEXT_EMPTY_STRING?'e':'t');}
static bool unequal(A,MarvelOriginalAnimatorRef p,MarvelOriginalAnimatorRef empty,bool*out){F*f=v;assert(p==f->arg_path&&empty==21);*out=p!=21&&p!=23;return H('Q');}
static bool loadmenu(A,MarvelOriginalAnimatorRef m,MarvelOriginalAnimatorRef p,MarvelOriginalAnimatorRef*out){F*f=v;assert(m==40&&p==f->arg_path);*out=f->menu_reply;return H('L');}
static bool storemenu(A,MarvelOriginalAnimatorRef r){F*f=v;assert(r==f->menu_reply);if(!H('S'))return false;f->menu=r;++f->writes_menu;return true;}
static bool pixel(A,MarvelOriginalAnimatorRef*out){F*f=v;*out=f->pixel;return H('p');}
static bool loadpixel(A,MarvelOriginalAnimatorRef m,MarvelOriginalAnimatorRef p,bool global,bool reload,MarvelOriginalAnimatorRef*out){F*f=v;assert(m==40&&p==22&&global&&!reload);*out=f->texture_reply;return H('T');}
static bool storepixel(A,MarvelOriginalAnimatorRef r){F*f=v;assert(r==f->texture_reply);if(!H('W'))return false;f->pixel=r;++f->writes_pixel;return true;}
static F fresh(void){return(F){.manager=40,.arg_path=31,.menu=51,.menu_reply=61,.texture_reply=62};}
static bool run(F*f){const MarvelOriginalMenuContextResourceRequestOps o={f,own,prefix,manager,literal,unequal,loadmenu,storemenu,pixel,loadpixel,storepixel};return marvel_original_menu_context_resource_request(&o,&(MarvelOriginalAnimatedObjectCall){10,11},f->arg_path);}
int main(void){
    unsigned cases=0;F f=fresh();const char*all="OPMeQLSptTW";
    assert(run(&f)&&!strcmp(f.trace,all)&&f.menu==61&&f.pixel==62&&f.writes_menu==1&&f.writes_pixel==1);++cases;
    for(unsigned i=1;i<=strlen(all);++i){f=fresh();f.fail=i;assert(!run(&f)&&f.n==i&&!strncmp(f.trace,all,i)&&f.writes_menu==(i>7?1u:0u)&&!f.writes_pixel);++cases;}
    for(unsigned i=0;i<2;++i){f=fresh();f.arg_path=i?23:21;assert(run(&f)&&!strcmp(f.trace,"OPMeQptTW")&&f.menu==51&&!f.writes_menu&&f.pixel==62);++cases;}
    f=fresh();f.pixel=73;assert(run(&f)&&!strcmp(f.trace,"OPMeQLSp")&&f.pixel==73&&!f.writes_pixel);++cases;
    f=fresh();f.arg_path=0;f.menu_reply=0;f.texture_reply=0;assert(run(&f)&&!strcmp(f.trace,all)&&!f.menu&&!f.pixel&&f.writes_menu==1&&f.writes_pixel==1);++cases;
    f=fresh();f.arg_path=0;f.fail=6;assert(!run(&f)&&!strcmp(f.trace,"OPMeQL")&&!f.writes_menu);++cases;
    f=fresh();f.arg_path=21;f.manager=0;f.pixel=73;assert(run(&f)&&!strcmp(f.trace,"OPMeQp"));++cases;
    f=fresh();f.manager=0;assert(!run(&f)&&!strcmp(f.trace,"OPMeQ"));++cases;
    f=fresh();f.manager=0;f.arg_path=21;assert(!run(&f)&&!strcmp(f.trace,"OPMeQpt"));++cases;
    f=fresh();f.denied=true;assert(!run(&f)&&!strcmp(f.trace,"OP"));++cases;
    assert(!marvel_original_menu_context_resource_request(NULL,NULL,0));++cases;
    printf("PASS %u original MenuContext logical resource request cases\n",cases);
}
