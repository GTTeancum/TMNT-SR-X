#include "marvel_original_character_init_receipts.h"
#include <assert.h>
#include <stdio.h>
static const MarvelOriginalAnimatedObjectCall root={1,10};
static MarvelCharacterInitAdmission admission(unsigned p,uint64_t source,uint64_t before,uint64_t id){
 MarvelCharacterInitAdmission a={0};a.root=root;a.source=(MarvelOriginalAnimatedObjectCall){root.object,source};a.phase=(MarvelCharacterInitPhase)p;a.previous_completion=before;a.admission_identity=id;assert(marvel_original_character_init_boundary(a.phase,&a.entry,&a.exit));return a;
}
static MarvelCharacterInitCompletion completed(const MarvelCharacterInitAdmission*a,uint64_t id){return (MarvelCharacterInitCompletion){a->root,a->source,a->phase,a->admission_identity,id};}
#define CK(x) do{assert(x);++count;}while(0)
int main(void){unsigned count=0,p;MarvelCharacterInitReceiptChain c={0};MarvelCharacterInitAdmission a,b;MarvelCharacterInitCompletion r;unsigned entry=99,exit=99;
 CK(!marvel_original_character_init_boundary((MarvelCharacterInitPhase)8,&entry,&exit)&&entry==99&&exit==99);
 CK(!marvel_original_character_init_chain_begin(&c,0)&&!marvel_original_character_init_chain_ready(&c));
 CK(marvel_original_character_init_chain_begin(&c,&root)&&c.next==0&&!c.pending&&!marvel_original_character_init_chain_ready(&c));
 a=admission(1,100,0,200);CK(!marvel_original_character_init_chain_admit(&c,&a));
 a=admission(0,100,0,200);a.exit=0x41;CK(!marvel_original_character_init_chain_admit(&c,&a));
 a=admission(0,100,300,200);CK(!marvel_original_character_init_chain_admit(&c,&a));
 a=admission(0,100,0,200);a.root.source_visit=11;CK(!marvel_original_character_init_chain_admit(&c,&a));
 a=admission(0,100,0,200);a.source.object=2;CK(!marvel_original_character_init_chain_admit(&c,&a));
 a=admission(0,10,0,200);CK(!marvel_original_character_init_chain_admit(&c,&a));
 a=admission(0,100,0,0);CK(!marvel_original_character_init_chain_admit(&c,&a));
 a=admission(0,100,0,200);CK(marvel_original_character_init_chain_admit(&c,&a)&&c.pending&&!marvel_original_character_init_chain_admit(&c,&a));
 r=completed(&a,300);r.source.source_visit=101;CK(!marvel_original_character_init_chain_complete(&c,&r)&&c.pending);
 r=completed(&a,300);r.admission_identity=201;CK(!marvel_original_character_init_chain_complete(&c,&r)&&c.pending);
 r=completed(&a,0);CK(!marvel_original_character_init_chain_complete(&c,&r)&&c.pending);
 r=completed(&a,300);CK(marvel_original_character_init_chain_complete(&c,&r)&&c.next==1&&!c.pending&&c.previous_completion==300);
 b=admission(1,98,0,201);CK(!marvel_original_character_init_chain_admit(&c,&b));
 b=admission(1,100,300,201);CK(!marvel_original_character_init_chain_admit(&c,&b));
 b=admission(1,98,300,200);CK(!marvel_original_character_init_chain_admit(&c,&b));
 b=admission(1,98,300,201);CK(marvel_original_character_init_chain_admit(&c,&b)&&c.pending);
 r=completed(&b,300);CK(!marvel_original_character_init_chain_complete(&c,&r)&&c.pending);
 r=completed(&b,301);CK(marvel_original_character_init_chain_complete(&c,&r)&&c.next==2&&!c.pending);
 for(p=2;p<MARVEL_CHAR_INIT_PHASE_COUNT;++p){a=admission(p,1000-p,c.previous_completion,200+p);assert(marvel_original_character_init_chain_admit(&c,&a));r=completed(&a,300+p);assert(marvel_original_character_init_chain_complete(&c,&r));}
 CK(marvel_original_character_init_chain_ready(&c)&&c.next==8&&c.previous_completion==307&&c.source_visits[0]==100&&c.source_visits[1]==98);
 a=admission(0,999,307,999);CK(!marvel_original_character_init_chain_admit(&c,&a)&&marvel_original_character_init_chain_ready(&c));
 printf("PASS %u original Character.Init receipt validation checks (no source execution)\n",count);return 0;}
