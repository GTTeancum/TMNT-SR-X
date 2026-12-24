/* Actual source-produced native ANM data-only parse, explicit structural
 * paged metadata test; does not fake GPU/source owner proof or BodyLease. */
#include "marvel_stage01_body_native_resources.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){assert(argc==16);size_t name_index=0,attack_reach=0;for(int i=1;i<argc;i++){
 FILE*f=fopen(argv[i],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 AnimSet s={0};assert(animDataParse(&s,b,(size_t)n));
 /* Real data-only parsed artifact with explicitly unresident metadata
  * state arrays; no C3D texture allocation or live sheet proof. */
 size_t sheets=s.hdr->sheetCount;uint8_t *metadata=calloc(sheets,1),*state=calloc(sheets,1);uint32_t*used=calloc(sheets,sizeof *used);assert(metadata&&state&&used);s.sheets=metadata;s.sheetState=state;s.sheetUsed=used;
 assert(marvel_stage01_body_native_anim_metadata_structure(&s,(size_t)n));assert(!marvel_stage01_body_native_anim_structure(&s,(size_t)n));
 for(size_t j=0;j<s.hdr->animCount;j++)assert(animFind(&s,animString(&s,s.anims[j].name))==(int)j);
 state[0]=2;assert(!marvel_stage01_body_native_anim_metadata_structure(&s,(size_t)n));state[0]=0;
 assert(!marvel_stage01_body_native_anim_metadata_structure(&s,1));
 if(s.nameIndex)name_index+=(s.nameIndexMask+1u)*sizeof(uint16_t);
 if(s.attackReach)attack_reach+=s.hdr->animCount*4u*sizeof(int32_t);
 printf("Actual native source data-only %s clips=%u sheets=%u no texture resident\n",argv[i],s.hdr->animCount,s.hdr->sheetCount);
 free(metadata);free(state);free(used);s.sheets=NULL;s.sheetState=NULL;s.sheetUsed=NULL;animDataFree(&s);
 } printf("All15 actual parsed native metadata structure PASS, strict resident rejects; name index %zuB, attack reach %zuB, no GPU/source body lease\n",name_index,attack_reach);}
