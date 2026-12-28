#include "marvel_original_character_init_receipts.h"
#include <assert.h>
#include <stdio.h>
static const MarvelOriginalAnimatedObjectCall root={1,10};
static MarvelCharacterSourceAdmission admission(unsigned p,uint64_t visit,uint64_t previous,uint64_t id){MarvelCharacterSourceAdmission a={0};a.root=root;a.source=(MarvelOriginalAnimatedObjectCall){root.object,visit};a.phase=p;a.previous_completion=previous;a.admission_identity=id;assert(marvel_original_character_ctor_boundary((MarvelCharacterCtorPhase)p,&a.entry,&a.exit));return a;}
static MarvelCharacterSourceCompletion seal(const MarvelCharacterSourceAdmission*a,uint64_t id){return (MarvelCharacterSourceCompletion){a->root,a->source,a->phase,a->admission_identity,id};}
#define CK(p) do{assert(p);++count;}while(0)
int main(void){unsigned count=0,p,entry,exit;MarvelCharacterSourceReceiptChain c={0};MarvelCharacterSourceAdmission a,b;MarvelCharacterSourceCompletion r;
 static const unsigned edges[]={0,0xd7,0x2cc,0x3b9,0x400};bool edges_ok=true;for(p=0;p<4;++p){edges_ok=edges_ok&&marvel_original_character_ctor_boundary((MarvelCharacterCtorPhase)p,&entry,&exit)&&entry==edges[p]&&exit==edges[p+1];}CK(edges_ok);
 CK(!marvel_original_character_ctor_boundary((MarvelCharacterCtorPhase)4,&entry,&exit));
 CK(marvel_original_character_ctor_chain_begin(&c,&root)&&c.sequence==MARVEL_CHAR_RECEIPTS_CTOR&&!marvel_original_character_source_chain_ready(&c));
 a=admission(0,100,0,200);CK(!marvel_original_character_init_chain_admit(&c,&a));
 a.exit=6;CK(!marvel_original_character_source_chain_admit(&c,&a));
 a=admission(0,100,300,200);CK(!marvel_original_character_source_chain_admit(&c,&a));
 a=admission(0,100,0,200);a.source.object=2;CK(!marvel_original_character_source_chain_admit(&c,&a));
 a=admission(0,100,0,200);CK(marvel_original_character_source_chain_admit(&c,&a)&&c.pending&&!marvel_original_character_source_chain_admit(&c,&a));
 r=seal(&a,300);r.phase=1;CK(!marvel_original_character_source_chain_complete(&c,&r)&&c.pending);
 r=seal(&a,300);CK(marvel_original_character_source_chain_complete(&c,&r)&&c.next==1&&!c.pending);
 b=admission(1,100,300,201);CK(!marvel_original_character_source_chain_admit(&c,&b));
 b=admission(1,98,300,200);CK(!marvel_original_character_source_chain_admit(&c,&b));
 b=admission(1,98,300,201);CK(marvel_original_character_source_chain_admit(&c,&b)&&c.pending);
 r=seal(&b,300);CK(!marvel_original_character_source_chain_complete(&c,&r)&&c.pending);
 r=seal(&b,301);CK(marvel_original_character_source_chain_complete(&c,&r)&&c.next==2);
 for(p=2;p<4;++p){a=admission(p,1000-p,c.previous_completion,200+p);assert(marvel_original_character_source_chain_admit(&c,&a));r=seal(&a,300+p);assert(marvel_original_character_source_chain_complete(&c,&r));}
 CK(marvel_original_character_source_chain_ready(&c)&&c.next==4&&c.previous_completion==303&&!marvel_original_character_init_chain_ready(&c));
 a=admission(0,999,303,999);CK(!marvel_original_character_source_chain_admit(&c,&a)&&marvel_original_character_source_chain_ready(&c));
 printf("PASS %u original Character ctor receipt validator checks (no source execution)\n",count);return 0;}
