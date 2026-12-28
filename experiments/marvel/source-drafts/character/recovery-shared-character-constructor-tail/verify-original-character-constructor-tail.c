#include "marvel_original_character_constructor_tail.h"
#include <assert.h>
#include <stdio.h>
typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalAnimatorRef R;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
static const unsigned expected[]={0xbeb,0xbec,0xbed,0xbee,0xbef,0xbf0,0xbf1,0xbf2,0xbf3,0xbf4,0xbf5,0xbf6,0xbf7,0xbf8,0xbfa,0xbfb,0xbfc,0xbfd,0xc02,0xc05,0xc06,0xc1b};
typedef struct F{bool own,prior,duplicate_sound,duplicate_list,old_child,null_path,fail_vector;int fail_sound;unsigned stores,sounds,collections,child_claims;R pending;}F;
static F fresh(void){F f={0};f.own=f.prior=true;f.fail_sound=-1;return f;}
static bool record(F*f,MarvelCharacterCtorTailField field){assert(f->stores<sizeof(expected)/sizeof(expected[0])&&field==expected[f->stores]);++f->stores;return true;}
static bool phase(void*c,const A*a,unsigned first,unsigned last){F*f=c;return f->own&&a->object==1&&a->source_visit==10&&first==0x2cc&&last==0x3b9;}
static bool prior(void*c,const A*a){F*f=c;return f->prior&&a->object==1&&a->source_visit==10;}
static bool single(void*c,const A*a,MarvelCharacterCtorTailField field,float x){F*f=c;(void)a;float v=field==0xbeb?90.0f:field==0xbee?180.0f:field==0xbfb?1.0f:1440.0f;return x==v&&record(f,field);}
static bool boolean(void*c,const A*a,MarvelCharacterCtorTailField field,bool b){F*f=c;(void)a;return b&&record(f,field);}
static bool integer(void*c,const A*a,MarvelCharacterCtorTailField field,int32_t v){F*f=c;(void)a;return field==0xbfa&&v==1&&record(f,field);}
static bool sound(void*c,const A*a,MarvelCharacterCtorTailField field,R*r){F*f=c;assert(a->object==1&&a->source_visit==10&&f->sounds<8&&field==0xbf0+f->sounds);unsigned n=f->sounds++;*r=f->pending=f->duplicate_sound&&n==1?100:100+n;return (int)n!=f->fail_sound;}
static bool collection(void*c,const A*a,R*r){F*f=c;(void)a;assert(f->sounds==8);++f->collections;*r=f->pending=f->duplicate_list?100:108;return true;}
static bool child(void*c,const A*a,MarvelCharacterCtorTailField field,R r){F*f=c;(void)a;assert(field==expected[f->stores]&&r==f->pending);++f->child_claims;return !f->old_child;}
static bool ref_store(void*c,const A*a,MarvelCharacterCtorTailField field,R r){F*f=c;(void)a;assert(r==f->pending);return record(f,field);}
static bool literal(void*c,const A*a,R*r){F*f=c;(void)a;*r=f->pending=f->null_path?0:900;return true;}
static bool vector3(void*c,const A*a,MarvelCharacterCtorTailField field,float x,float y,float z){F*f=c;(void)a;return !f->fail_vector&&field==0xbfd&&x==0&&y==0&&z==55.0f&&record(f,field);}
static bool zero(void*c,const A*a,MarvelCharacterCtorTailField field){F*f=c;(void)a;return field==0xc05&&record(f,field);}
static MarvelComponentStatus run(F*f){MarvelCharacterConstructorTailOps o={phase,prior,single,boolean,integer,sound,collection,child,ref_store,literal,vector3,zero};const A a={1,10};return marvel_original_character_constructor_tail(&o,f,&a);}
#define CK(p) do{assert(p);++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(run(&f)==DONE&&f.stores==22&&f.sounds==8&&f.collections==1&&f.child_claims==9);
 f=fresh();f.own=false;CK(run(&f)==NS&&!f.stores&&!f.sounds);
 f=fresh();f.prior=false;CK(run(&f)==NS&&!f.stores&&!f.sounds);
 f=fresh();f.fail_sound=0;CK(run(&f)==INC&&f.stores==5&&f.sounds==1&&!f.child_claims);
 f=fresh();f.fail_sound=5;CK(run(&f)==INC&&f.stores==10&&f.sounds==6&&f.child_claims==5&&!f.collections);
 f=fresh();f.duplicate_sound=true;CK(run(&f)==INC&&f.stores==6&&f.sounds==2&&f.child_claims==2);
 f=fresh();f.duplicate_list=true;CK(run(&f)==INC&&f.stores==13&&f.sounds==8&&f.collections==1&&f.child_claims==9);
 f=fresh();f.old_child=true;CK(run(&f)==INC&&f.stores==5&&f.sounds==1&&f.child_claims==1);
 f=fresh();f.null_path=true;CK(run(&f)==INC&&f.stores==16&&f.sounds==8&&f.collections==1);
 f=fresh();f.fail_vector=true;CK(run(&f)==INC&&f.stores==17&&f.sounds==8&&f.collections==1);
 printf("PASS %u original Character prebase tail checks\n",count);return 0;}
