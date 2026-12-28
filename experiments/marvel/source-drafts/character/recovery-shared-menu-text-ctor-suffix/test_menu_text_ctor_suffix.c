#include "marvel_original_menu_text_ctor_suffix.h"
#include <assert.h>
#include <stdio.h>
typedef struct T {unsigned own,base,visit,prefix;bool deny;} T;
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a){T*t=x;assert(a->object==55);++t->own;return !t->deny;}
static bool receipt(void*x,const MarvelOriginalAnimatedObjectCall*a){T*t=x;assert(a->object==55&&a->source_visit==10);++t->base;return false;}
static bool visit(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatedObjectCall*v){T*t=x;(void)a;(void)m;(void)v;++t->visit;return false;}
static bool prefix(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==55&&m==14825);++t->prefix;return false;}
int main(void){T t={0};MarvelOriginalAnimatedObjectCall a={55,10},invalid={55,0};MarvelTextControlMetadataOps text={0};MarvelOriginalOptionalColorOps color={0};MarvelTextControlCtorOps pre={.owns_body=prefix};MarvelMenuTextCtorSuffixOps o={.prefix=&pre,.text=&text,.optional=&color,.owns_ctor=own,.completed_through_base=receipt,.text_visit=visit};unsigned checks=0;
#define CK(q) do{assert(q);++checks;}while(0)
CK(!marvel_original_menu_text_ctor_suffix(&o,&t,&a)&&t.own==1&&t.base==1&&t.visit==0);
t=(T){.deny=true};CK(!marvel_original_menu_text_ctor_suffix(&o,&t,&a)&&t.own==1&&t.base==0&&t.visit==0);
t=(T){0};CK(!marvel_original_menu_text_ctor_suffix(&o,&t,&invalid)&&t.own==0&&t.base==0&&t.visit==0);
t=(T){0};{MarvelMenuTextCtorSuffixOps missing=o;missing.completed_through_base=NULL;CK(!marvel_original_menu_text_ctor_suffix(&missing,&t,&a)&&t.own==1&&t.base==0&&t.visit==0);}
t=(T){0};CK(!marvel_original_menu_text_ctor(&o,&t,&a)&&t.own==1&&t.prefix==1&&t.base==0&&t.visit==0);
t=(T){0};{MarvelMenuTextCtorSuffixOps missing=o;missing.prefix=NULL;CK(!marvel_original_menu_text_ctor(&missing,&t,&a)&&t.own==1&&t.prefix==0&&t.base==0&&t.visit==0);}
printf("PASS %u unavailable MenuText base/ctor gates\n",checks);return 0;}
