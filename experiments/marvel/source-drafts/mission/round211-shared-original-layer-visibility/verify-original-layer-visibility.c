#include "marvel_original_layer_visibility.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int identities[40];
static MarvelOriginalRepresentativeRef ref(int n){return (MarvelOriginalRepresentativeRef){&identities[n],(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[50];int n,fail,invalid,ng,nf,nd;bool own,hidden,forced,group,tag,contains,other,filter,inv,has,second_has,editor_hidden,process;int type,difficulty;uint32_t flags;}F;
static F reset(void){F f={0};f.own=true;f.group=true;f.type=1;f.filter=true;f.inv=true;f.has=true;f.second_has=true;f.difficulty=2;f.flags=4;f.other=true;f.process=true;return f;}
static bool s(F*f,char c){f->log[f->n++]=c;if(f->invalid==f->n)f->own=false;return f->fail!=f->n;}
static bool owns(void*p,MarvelOriginalRepresentativeRef l){return ((F*)p)->own&&eq(l,ref(1));}
static bool own(void*p,const MarvelOriginalLayerObjectVisibilityRef*r){return ((F*)p)->own&&eq(r->layer,ref(1))&&(eq(r->actor,ref(2))||!r->actor.object)&&(eq(r->scene,ref(3))||!r->scene.object);}
#define B(name,code,field,id) static bool name(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,ref(id)));*out=f->field;return s(f,code);}
B(hidden,'h',hidden,1) B(forced,'f',forced,1) B(tag,'T',tag,1) B(other,'O',other,2) B(editor_hidden,'H',editor_hidden,2)
static bool group(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,ref(1)));*out=f->group?ref(4+f->ng++):(MarvelOriginalRepresentativeRef){0};return s(f,'G');}
static bool type(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(eq(r,ref(5)));*out=f->type;return s(f,'Y');}
static bool members(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,ref(6)));*out=ref(7);return s(p,'M');}
static bool id(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalGroupGuid*out){assert(eq(r,ref(2)));*out=(MarvelOriginalGroupGuid){0x12345678,4,9,{1,2,3,4,5,6,7,8}};return s(p,'I');}
static bool contains(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalGroupGuid i,bool*out){F*f=p;assert(eq(r,ref(7))&&i.a==0x12345678&&i.b==4&&i.c==9&&i.d[7]==8);*out=f->contains;return s(f,'C');}
static bool filter(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,ref(1)));*out=f->filter?ref(8+f->nf++):(MarvelOriginalRepresentativeRef){0};return s(f,'F');}
static bool invoke(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef a,bool*out){F*f=p;assert(eq(r,ref(9))&&(eq(a,ref(2))||!a.object));*out=f->inv;return s(f,'V');}
static bool diff(void*p,MarvelOriginalRepresentativeRef r,bool*has,int32_t*out){F*f=p;assert(eq(r,ref(1)));*has=f->nd++==0?f->has:f->second_has;*out=f->difficulty;return s(f,'D');}
static bool difficulties(void*p,MarvelOriginalRepresentativeRef r,uint32_t*out){F*f=p;assert(eq(r,ref(2)));*out=f->flags;return s(f,'A');}
static bool process(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef a,bool*out){F*f=p;assert(eq(r,ref(3))&&eq(a,ref(2)));*out=f->process;return s(f,'P');}
#define GO(expected,trace) do{result=true;T(marvel_original_game_object_layer_should_render_object(&r,&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(result==(expected));T(!strcmp(f.log,trace));}while(0)
int main(void){
 F f=reset();bool result=false;MarvelOriginalLayerVisibilityOps l={&f,owns,hidden,forced};
 T(marvel_original_layer_should_render(ref(1),&l,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&result);T(!strcmp(f.log,"hf"));
 f=reset();f.hidden=true;T(marvel_original_layer_should_render(ref(1),&l,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!result);T(!strcmp(f.log,"h"));
 f=reset();f.forced=true;T(marvel_original_layer_should_render(ref(1),&l,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!result);T(!strcmp(f.log,"hf"));
 for(int i=1;i<=2;i++){f=reset();f.fail=i;result=true;T(marvel_original_layer_should_render(ref(1),&l,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&result&&f.n==i);}
 MarvelOriginalLayerObjectVisibilityRef r={ref(1),ref(2),ref(3)};
 MarvelOriginalLayerObjectVisibilityOps o={&f,own,group,type,tag,members,id,contains,other,filter,invoke,diff,difficulties,editor_hidden,process};
 f=reset();GO(true,"GGYTGMICOFFVDDAHP");
 const char*full=f.log;int steps=(int)strlen(full);
 for(int i=1;i<=steps;i++){f=reset();f.fail=i;result=true;T(marvel_original_game_object_layer_should_render_object(&r,&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(result&&f.n==i);f=reset();f.invalid=i;T(marvel_original_game_object_layer_should_render_object(&r,&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(result&&f.n==i);}
 f=reset();f.group=false;GO(true,"GFFVDDAHP");
 f=reset();f.type=0;GO(false,"GGY");
 f=reset();f.tag=true;GO(true,"GGYTFFVDDAHP");
 f=reset();f.contains=true;GO(true,"GGYTGMICFFVDDAHP");
 f=reset();f.other=false;GO(false,"GGYTGMICO");
 f=reset();f.filter=false;GO(true,"GGYTGMICOFDDAHP");
 f=reset();f.inv=false;GO(false,"GGYTGMICOFFV");
 f=reset();f.has=false;GO(true,"GGYTGMICOFFVDHP");
 f=reset();f.second_has=false;result=true;T(marvel_original_game_object_layer_should_render_object(&r,&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&result);
 f=reset();f.flags=8;GO(false,"GGYTGMICOFFVDDA");
 f=reset();f.flags=0;GO(true,"GGYTGMICOFFVDDAHP");
 f=reset();f.difficulty=-1;f.flags=UINT32_C(0x80000000);GO(true,"GGYTGMICOFFVDDAHP");
 f=reset();f.difficulty=34;GO(true,"GGYTGMICOFFVDDAHP");
 f=reset();f.editor_hidden=true;GO(false,"GGYTGMICOFFVDDAH");
 f=reset();f.process=false;GO(false,"GGYTGMICOFFVDDAHP");
 f=reset();r.scene=(MarvelOriginalRepresentativeRef){0};result=true;T(marvel_original_game_object_layer_should_render_object(&r,&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&result);T(!strcmp(f.log,"GGYTGMICOFFVDDAH"));r.scene=ref(3);
 f=reset();r.actor=(MarvelOriginalRepresentativeRef){0};f.type=0;GO(false,"GGY");
 f=reset();f.group=false;f.inv=false;GO(false,"GFFV");
 f=reset();f.group=false;f.has=false;result=true;T(marvel_original_game_object_layer_should_render_object(&r,&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&result);T(!strcmp(f.log,"GFFVD"));r.actor=ref(2);
 f=reset();r.layer=ref(11);T(marvel_original_game_object_layer_should_render_object(&r,&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original logical layer visibility checks\n",checks);
}
