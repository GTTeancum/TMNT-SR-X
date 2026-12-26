/* HOST-ONLY pure source guard; no actual input, Popup result, stage
 * selection or native runtime invocation is performed. */
#include "marvel_main_story_occurrence_guard.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
int main(void){
 assert(marvel_main_story_occurrence_visit(false,false,12,12,12));
 assert(marvel_main_story_occurrence_visit(true,true,12,11,11));
 assert(marvel_main_story_occurrence_visit(true,true,12,9,5));
 assert(!marvel_main_story_occurrence_visit(false,true,12,12,12));
 assert(!marvel_main_story_occurrence_visit(false,false,12,11,12));
 assert(!marvel_main_story_occurrence_visit(false,false,12,12,11));
 assert(!marvel_main_story_occurrence_visit(false,false,12,13,12));
 assert(!marvel_main_story_occurrence_visit(false,false,12,12,13));
 assert(!marvel_main_story_occurrence_visit(true,false,12,11,11));
 assert(!marvel_main_story_occurrence_visit(true,true,12,12,11));
 assert(!marvel_main_story_occurrence_visit(true,true,12,11,12));
 assert(!marvel_main_story_occurrence_visit(true,true,12,13,11));
 assert(!marvel_main_story_occurrence_visit(true,true,12,11,13));
 assert(!marvel_main_story_occurrence_visit(false,false,0,0,0));
 assert(!marvel_main_story_occurrence_visit(true,true,0,0,0));
 for(unsigned r=0;r<64;r++)assert(marvel_main_story_supported_result(r)==(r==1||r==8||r==32));
 assert(!marvel_main_story_supported_result(UINT_MAX));
 puts("HOST ONLY: exact current Main Accept / earlier Popup delegate fixed visit and raw typed result boundary; 12 visit negatives and 62 result negatives. No source calls, input, consent, or native guest.");
 return 0;
}
