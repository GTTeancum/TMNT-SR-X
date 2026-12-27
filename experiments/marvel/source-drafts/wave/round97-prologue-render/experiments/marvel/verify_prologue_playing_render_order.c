/* Host source order/coordinate fixture only; no source asset or render. */
#include "marvel_product_prologue_playing_render.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {bool current,overlay,flash,preview,duplicate;unsigned step,boxes,casts,actions,sets,renders,started;
 float original[4][3],present[4][3];} Fixture;
static int ids[32];
static bool own(void*u,const MarvelProloguePlayingRenderBinding*b){Fixture*f=u;return f->current&&b->registry==ids&&b->info==ids+1&&b->context==ids+2&&b->player==ids+3&&b->cutscene==ids+4&&b->renderer==ids+5&&b->target==ids+6&&b->context_id==1&&b->ticket==2&&b->generation==3&&b->outer==4;}
static bool cut(void*u,const void**p){(void)u;*p=ids+4;return true;}
static bool context(void*u,bool*p){(void)u;*p=true;return true;}
static bool resolution(void*u,float p[2]){(void)u;p[0]=480;p[1]=270;return true;}
static bool bg(void*u,uint8_t p[4]){(void)u;memcpy(p,(uint8_t[]){0,0,0,255},4);return true;}
static bool box(void*u,const MarvelProloguePlayingRenderBinding*b,int w,int h,const uint8_t c[4],float p){Fixture*f=u;assert(own(u,b)&&w==480&&h==270&&c[3]==255&&p==0&&!f->step);++f->boxes;f->step=1;return true;}
static bool overlay(void*u,bool*out){Fixture*f=u;assert(f->step==1);*out=f->overlay;return true;}
static bool player(void*u,float p[3]){Fixture*f=u;assert(f->step==1);memcpy(p,(float[]){11,12,13},12);return true;}
static bool priority(void*u,float*out){(void)u;*out=.25f;return true;}
static bool renderoffset(void*u,float p[2]){(void)u;p[0]=2;p[1]=3;return true;}
static bool scene(void*u,const void**p){(void)u;*p=NULL;return true;}
static bool preview(void*u,const void**p){Fixture*f=u;*p=f->preview?ids:NULL;return true;}
static bool castcount(void*u,size_t*out){(void)u;*out=4;return true;}
static bool cast(void*u,size_t i,const void**out){Fixture*f=u;assert(i==f->casts++);*out=(f->duplicate&&i==1)?ids+7:ids+7+i;return true;}
static size_t ci(const void*c){return (const int*)c-ids-7;}
static bool castown(void*u,size_t i,const void*c){(void)u;return i==ci(c);}
static bool visible(void*u,const void*c,bool*out){(void)u;*out=ci(c)!=1;return true;}
static bool animator(void*u,const void*c,const void**out){(void)u;*out=ci(c)==2?NULL:ids+11+ci(c);return true;}
static bool animown(void*u,const void*c,const void*a,const MarvelProloguePlayingRenderBinding*b){return own(u,b)&&a==ids+11+ci(c);}
static bool position(void*u,const void*c,float p[3]){Fixture*f=u;memcpy(p,f->original[ci(c)],12);return true;}
static bool offset(void*u,const void*c,float p[3]){(void)u;(void)c;memcpy(p,(float[]){1,2,3},12);return true;}
static size_t ai(const void*a){return (const int*)a-ids-11;}
static bool set(void*u,const void*a,const float p[3]){Fixture*f=u;size_t i=ai(a);assert(i<4);++f->sets;memcpy(f->present[i],p,12);return true;}
static bool render(void*u,const void*a,float p,const MarvelProloguePlayingRenderBinding*b){Fixture*f=u;size_t i=ai(a);assert(own(u,b)&&p==.25f&&i<4);assert(f->present[i][0]==f->original[i][0]+14&&f->present[i][1]==f->original[i][1]+17&&f->present[i][2]==f->original[i][2]+16);++f->renders;return true;}
static bool flash(void*u,const void*c,bool*out){Fixture*f=u;(void)c;*out=f->flash;return true;}
static bool actioncount(void*u,size_t*out){Fixture*f=u;assert(f->casts==4);*out=14;return true;}
static bool action(void*u,size_t i,const void**out){Fixture*f=u;assert(i==f->actions++);*out=ids+15+i;return true;}
static bool started(void*u,const void*a,bool*out){(void)u;size_t i=(const int*)a-ids-15;*out=i==0||i==6||i==13;return true;}
static bool actionrender(void*u,size_t i,const void*a,const float p[3],float pri,const MarvelProloguePlayingRenderBinding*b){Fixture*f=u;assert(own(u,b)&&a==ids+15+i&&p[0]==13&&p[1]==15&&p[2]==13&&pri==.25f);static const unsigned order[]={0,6,13};assert(i==order[f->started++]);return true;}
static Fixture fresh(void){Fixture f={.current=true};for(unsigned i=0;i<4;i++)for(unsigned j=0;j<3;j++)f.original[i][j]=(float)(i*3+j);return f;}
int main(void){
 Fixture f=fresh();
 MarvelProloguePlayingRenderBinding b={ids,ids+1,ids+2,ids+3,ids+4,ids+5,ids+6,1,2,3,4};
 MarvelProloguePlayingRenderOps p={&f,own,cut,context,resolution,bg,box,overlay,player,priority,renderoffset,scene,preview,castcount,cast,castown,visible,animator,animown,position,offset,set,render,flash,actioncount,action,started,actionrender};
 assert(marvel_prologue_playing_render(&b,&p)&&f.boxes==1&&f.casts==4&&f.sets==4&&f.renders==2&&f.actions==14&&f.started==3);
 assert(!memcmp(f.present[0],f.original[0],12)&&!memcmp(f.present[3],f.original[3],12));
 f=fresh();f.flash=true;assert(!marvel_prologue_playing_render(&b,&p)&&f.renders==1&&f.sets==2&&!memcmp(f.present[0],f.original[0],12)&&!f.actions);
 f=fresh();f.preview=true;assert(!marvel_prologue_playing_render(&b,&p)&&!f.casts);
 f=fresh();f.overlay=true;assert(!marvel_prologue_playing_render(&b,&p)&&f.boxes==1&&!f.casts);
 f=fresh();f.duplicate=true;assert(!marvel_prologue_playing_render(&b,&p)&&f.casts==2);
 f=fresh();f.current=false;assert(!marvel_prologue_playing_render(&b,&p)&&!f.boxes);
 f=fresh();b.target=ids+30;assert(!marvel_prologue_playing_render(&b,&p)&&!f.boxes);
 puts("HOST source Prologue StatePlaying render ordering fixture PASS; no native source image");return 0;
}
