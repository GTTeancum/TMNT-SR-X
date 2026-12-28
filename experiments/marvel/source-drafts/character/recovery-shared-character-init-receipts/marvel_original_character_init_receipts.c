#include "marvel_original_character_init_receipts.h"
static bool same(const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalAnimatedObjectCall*b){return a->object==b->object&&a->source_visit==b->source_visit;}
bool marvel_original_character_init_boundary(MarvelCharacterInitPhase phase,unsigned*entry,unsigned*exit){
 static const unsigned edges[]={0x0000,0x0006,0x0041,0x0194,0x02e4,0x0314,0x0383,0x0443,0x0476};
 if(!entry||!exit||(unsigned)phase>=MARVEL_CHAR_INIT_PHASE_COUNT)return false;
 *entry=edges[(unsigned)phase];*exit=edges[(unsigned)phase+1u];return true;
}
bool marvel_original_character_init_chain_begin(MarvelCharacterInitReceiptChain*c,const MarvelOriginalAnimatedObjectCall*root){
 if(!c||!root||!root->object||!root->source_visit)return false;
 MarvelOriginalAnimatedObjectCall retained=*root;*c=(MarvelCharacterInitReceiptChain){0};c->root=retained;c->initialized=true;return true;
}
bool marvel_original_character_init_chain_admit(MarvelCharacterInitReceiptChain*c,const MarvelCharacterInitAdmission*a){
 unsigned i,entry,exit;
 if(!c||!a||!c->initialized||c->pending||c->next>=MARVEL_CHAR_INIT_PHASE_COUNT||(unsigned)a->phase!=c->next||!same(&a->root,&c->root)||a->source.object!=c->root.object||!a->source.source_visit||a->source.source_visit==c->root.source_visit||!a->admission_identity||a->previous_completion!=c->previous_completion||!marvel_original_character_init_boundary(a->phase,&entry,&exit)||entry!=a->entry||exit!=a->exit)return false;
 for(i=0;i<c->next;++i)if(a->source.source_visit==c->source_visits[i]||a->admission_identity==c->admissions[i])return false;
 c->active=*a;c->pending=true;return true;
}
bool marvel_original_character_init_chain_complete(MarvelCharacterInitReceiptChain*c,const MarvelCharacterInitCompletion*r){
 unsigned i;
 if(!c||!r||!c->initialized||!c->pending||c->next>=MARVEL_CHAR_INIT_PHASE_COUNT||(unsigned)r->phase!=c->next||!same(&r->root,&c->root)||!same(&r->source,&c->active.source)||r->admission_identity!=c->active.admission_identity||!r->completion_identity)return false;
 for(i=0;i<c->next;++i)if(r->completion_identity==c->completions[i])return false;
 i=c->next;c->source_visits[i]=c->active.source.source_visit;c->admissions[i]=c->active.admission_identity;c->completions[i]=r->completion_identity;c->previous_completion=r->completion_identity;c->pending=false;++c->next;return true;
}
bool marvel_original_character_init_chain_ready(const MarvelCharacterInitReceiptChain*c){return c&&c->initialized&&!c->pending&&c->next==MARVEL_CHAR_INIT_PHASE_COUNT&&c->previous_completion&&c->previous_completion==c->completions[MARVEL_CHAR_INIT_PHASE_COUNT-1];}
