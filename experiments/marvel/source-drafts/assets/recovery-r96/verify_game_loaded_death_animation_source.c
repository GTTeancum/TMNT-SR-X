/* Real typed original source bytes, exact source math and test-only source
 * allocation/field chronology. No native process/global singleton activation. */
#include "marvel_game_loaded_death_animation.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {MarvelCookedBytes source;unsigned game,base,alloc,store;const void*p[5];size_t size[5];uint64_t id[5];const MarvelDeathAnimation*field;} Fixture;
static bool settings(void*u,const MarvelGameLoadedDeathOwner*o,const void*p,MarvelCookedBytes b,uint64_t game,uint64_t g){Fixture*f=u;(void)o;return p==&f->game&&b.data==f->source.data&&b.size==f->source.size&&game==41&&g==42;}
static bool visit(void*u,const MarvelGameLoadedDeathOwner*o,const void*p,uint64_t id){Fixture*f=u;return p==&f->game&&id==41&&!o->ops&&!f->base&&!f->alloc;}
static bool base(void*u,MarvelGameLoadedDeathOwner*o,const void*p){Fixture*f=u;assert(p==&f->game&&o->settings==p&&!f->base&&!f->alloc);f->base++;return true;}
static bool reg(void*u,MarvelGameLoadedDeathOwner*o,MarvelDeathAllocation k,const void*p,size_t n,uint64_t*out){
 Fixture*f=u;assert(f->base==1&&p&&n&&k==(MarvelDeathAllocation)(f->alloc+1)&&f->alloc<5);
 if(k==MGD_DIM_COLORS)assert(f->store==1&&f->field==o->smooth);
 if(k==MGD_APPENDED_COLORS)assert(o->smooth&&o->smooth->current==&o->smooth_colors&&o->dim&&o->dim->current==&o->dim_colors);
 for(unsigned i=0;i<f->alloc;i++)assert(f->p[i]!=p);
 f->p[f->alloc]=p;f->size[f->alloc]=n;*out=f->id[f->alloc]=(uint64_t)(100+f->alloc);f->alloc++;return true;
}
static bool owns(void*u,const MarvelGameLoadedDeathOwner*o,MarvelDeathAllocation k,const void*p,size_t n,uint64_t id){
 Fixture*f=u;(void)o;unsigned j=(unsigned)k-1;return j<f->alloc&&f->p[j]==p&&f->size[j]==n&&f->id[j]==id;
}
static bool store(void*u,MarvelGameLoadedDeathOwner*o,const void*p,const MarvelDeathAnimation*x){
 Fixture*f=u;assert(p==&f->game&&o->smooth==x&&x->current==&o->smooth_colors&&f->alloc==2&&!f->store);f->field=x;f->store++;return true;
}
static bool owns_field(void*u,const MarvelGameLoadedDeathOwner*o,const void*p,const MarvelDeathAnimation*x){Fixture*f=u;return p==&f->game&&f->store==1&&f->field==x&&o->enemy_death==x;}
static void sha(const void*p,size_t n,const char*want){uint8_t h[32];static const char x[]="0123456789abcdef";marvel_source_sha256(p,n,h);for(unsigned i=0;i<32;i++)assert(want[2*i]==x[h[i]>>4]&&want[2*i+1]==x[h[i]&15]);}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n==64595);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));sha(b,n,"e6f902e082b4c1524954fedcd81468ae4103e1d8d3d9e3c961e00dc2ac5890ef");
 Fixture t={.source={b,(size_t)n}};MarvelGameLoadedDeathSettings s={0};unsigned a=0,d=0;
 assert(marvel_game_loaded_death_settings(t.source,&s)&&marvel_game_loaded_death_counts(&s,&a,&d)&&a==61&&d==16);
 assert(s.start_time==.5f&&s.blend_time==0.f&&s.hold_time==.1f&&s.end_time==0.f&&s.dim_time==.15f&&s.start_steps==16&&s.blend_steps==16&&s.end_steps==16);
 uint8_t p[61][4],q[16][4];assert(marvel_game_loaded_death_smooth(&s,p,61)&&marvel_game_loaded_death_dim(&s,q,16));
 sha(p,sizeof p,"7d3afe5a9cca4659b83a139847ae655f81a48a4e78a25046ddefdc00055587e7");
 sha(q,sizeof q,"8baeb396dbf0843017ece44a348f3c4cbb268926dcfa17092768e0c098da8f17");
 assert(!marvel_game_loaded_death_smooth(&s,p,60)&&!marvel_game_loaded_death_dim(&s,q,15)&&!marvel_game_loaded_death_settings((MarvelCookedBytes){b,(size_t)n-1},&s));
 MarvelGameLoadedDeathOwner m={0};MarvelGameLoadedDeathOps ops={&t,settings,visit,base,reg,owns,store,owns_field};
 assert(!marvel_game_loaded_death_build(&m,NULL,&t.game,t.source,41,42));
 assert(marvel_game_loaded_death_build(&m,&ops,&t.game,t.source,41,42)&&t.base==1&&t.alloc==5&&t.store==1);
 const FlashAnim*x=marvel_game_loaded_death_get(&m);assert(x&&x->count==77&&x->mode==2&&x->delay==.01f&&m.enemy_death==m.smooth&&m.smooth!=m.dim);
 sha(x->colors,77*4,"db28002253b29126dcc7b9c30dfa29037c9aeaa3a698d30083a6c98a335efef7");
 assert(!marvel_game_loaded_death_build(&m,&ops,&t.game,t.source,41,42));m.appended_colors.colors[0][0]^=1;assert(!marvel_game_loaded_death_get(&m));m.appended_colors.colors[0][0]^=1;assert(marvel_game_loaded_death_get(&m)==x);
 printf("Actual original GameSettings death source: 61 smooth +16 dim=77 retained combined colors, mode2 delay.01; exact source math hash; 5 ordered test-only allocations + source field store before dim, same object after append. Host fixture only.\n");
 free(m.smooth_colors.colors);free(m.dim_colors.colors);free(m.appended_colors.colors);free(m.smooth);free(m.dim);free(b);
}
