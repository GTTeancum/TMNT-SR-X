#include "marvel_stage01_camera_group_writer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);unsigned char *data=malloc(n);assert(fread(data,1,n,f)==(size_t)n);fclose(f);
MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);MarvelCookedSceneData scene;assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){data,n},&scene));size_t owner=SIZE_MAX;
for(size_t i=0;i<c.object_count;++i)if(!c.objects[i].is_texture&&c.objects[i].type==MARVEL_COOKED_STAGE_WAYPOINTS){assert(owner==SIZE_MAX);owner=i;}
MarvelStage01AuthoredWaypoint path[32];size_t count;float origin[2];bool go;assert(marvel_stage01_write_waypoint_source(&c,owner,path,32,&count,origin,&go));printf("original waypoint container %zu origin %g,%g count %zu go=%d\n",owner,origin[0],origin[1],count,go);for(size_t i=0;i<count;++i)printf("path[%zu] %g,%g tolerance %g\n",i,path[i].xy[0],path[i].xy[1],path[i].tolerance);
size_t rows[4096],members;assert(marvel_stage01_group_source_members(&c,rows,4096,&members));printf("%zu original groups, %zu exact GUID member references resolved to genuine source rows (not emitted native indexes)\n",c.group_count,members);
size_t blocks=0,waves=0,end=0,missing=0;
for(size_t i=0;i<c.object_count;++i)if(!c.objects[i].is_texture&&c.objects[i].type==MARVEL_COOKED_STAGE_CAMERA_BLOCK){MarvelStage01AuthoredWave w[64];size_t n;assert(marvel_stage01_wave_source(&c,i,false,w,64,&n));++blocks;waves+=n;for(size_t j=0;j<n;++j)if(w[j].group_ordinal==SIZE_MAX)++missing;
assert(marvel_stage01_wave_source(&c,i,true,w,64,&n));end+=n;for(size_t j=0;j<n;++j)if(w[j].group_ordinal==SIZE_MAX)++missing;}
printf("%zu authored CameraBlock rows, %zu ordered real normal WaveInfo, %zu EndBlockInfo, %zu group refs with no match\n",blocks,waves,end,missing);
free(c.objects);free(c.fields);free(c.groups);free(c.members);free(data);}
