#include "marvel_stage_data_catalog_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <zlib.h>
int main(int argc,char **argv) {
 if (argc!=2) {fprintf(stderr,"usage: %s owned-original-StageData.zpbn\n",argv[0]);return 2;}
 const char *file=argv[1];
 FILE *f=fopen(file,"rb");assert(f);
 uint8_t input[8192],decoded[65536];size_t n=fread(input,1,sizeof input,f);assert(n==4915&&feof(f)&&!ferror(f)&&fclose(f)==0);
 z_stream z={0};assert(inflateInit2(&z,-MAX_WBITS)==Z_OK);
 z.next_in=input;z.avail_in=n;z.next_out=decoded;z.avail_out=sizeof decoded;
 assert(inflate(&z,Z_FINISH)==Z_STREAM_END&&!z.avail_in);size_t size=sizeof decoded-z.avail_out;assert(size==29166&&inflateEnd(&z)==Z_OK);
 MarvelCookedBytes source={decoded,size};
 MarvelStageDataCatalogOwner owner={0};
 MarvelStageDataObject objects[16]={0};
 uint64_t serial=100;
 assert(!marvel_stage_data_catalog_capture(&owner,(MarvelCookedBytes){decoded,size-1},objects,16,&serial));
 assert(serial==100&&!owner.live);
 assert(!marvel_stage_data_catalog_capture(&owner,source,objects,15,&serial));assert(serial==100&&!owner.live);
 assert(marvel_stage_data_catalog_capture(&owner,source,objects,16,&serial));
 assert(owner.source.data==decoded&&owner.count==16&&serial==118);
 const MarvelStageDataObject *first=marvel_stage_data_catalog_at(&owner,0);assert(first&&first->occurrence.source_ordinal==0&&first->occurrence.row.index==1&&marvel_cooked_string_equals(first->occurrence.row.name,"Stage01"));
 MarvelLevelStageOrigin origin={0};assert(marvel_stage_data_catalog_origin_at(&owner,0,&origin)&&origin.stage_list_artifact==owner.artifact&&origin.source_ordinal==0);
 MarvelStage01Id issued=first->handle;uint64_t generation=owner.generation;
 for(size_t i=0;i<owner.count;++i)assert(marvel_stage_data_catalog_at(&owner,i)->handle==owner.generation+1+i);
 MarvelStageDataLiveSelection live={0};MarvelLevelSelectionOwner callbacks=marvel_stage_data_level_selection_owner(&owner);
 assert(!marvel_stage_data_read_live_selection(&owner,&live)&&!callbacks.read_live_origin(callbacks.ctx,issued,&origin));
 assert(!marvel_stage_data_set_current(&owner,issued)&&!marvel_stage_data_entered_original_stage(&owner,77));
 assert(!marvel_stage_data_lookup_confirmed(&owner,&first->occurrence.row,&issued));
 marvel_stage_data_catalog_retire(&owner);assert(!owner.live&&!marvel_stage_data_catalog_at(&owner,0)&&!callbacks.read_live_origin(callbacks.ctx,issued,&origin));
 assert(marvel_stage_data_catalog_capture(&owner,source,objects,16,&serial));
 assert(owner.generation>generation&&marvel_stage_data_catalog_at(&owner,0)->handle!=issued&&serial==136);
 assert(marvel_stage_data_catalog_origin_at(&owner,0,&origin)&&origin.stage_list_artifact==owner.artifact);
 printf("REAL STAGEDATA CATALOG OWNER: 16 complete source objects, Stage01 raw ordinal 0/authored Index1, retired handle/generation never reused. No Story/current selection or actual Stage context owner: live origin refused.\n");
 marvel_stage_data_catalog_retire(&owner);
}
