/* Host authentic source census, not live Scene/actor state execution. */
#include "marvel_stage01_breakable_initial.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
int main(int argc,char**argv)
{
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);
 c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);MarvelCookedSceneData s;
 assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,n},&s));
 size_t count=0,cubes=0;
 for(size_t i=0;i<c.object_count;++i){const MarvelStage01TypedActor*a=c.objects+i;
   if(a->type!=MARVEL_COOKED_STAGE_BREAKABLE&&a->type!=MARVEL_COOKED_STAGE_CUBE_BREAKABLE)continue;
   MarvelStage01BreakableInitial p;
   if(!marvel_stage01_breakable_initial_source(&c,i,&p)){fprintf(stderr,"source failure %zu\n",i);return 1;}
   assert(p.source==a&&p.hurt_mode==0&&p.hurt_delay==.01f&&p.hurt_count==20&&p.hurt_frames[0][0]==255&&p.hurt_frames[0][3]==178&&p.hurt_frames[19][0]==12&&p.hurt_frames[19][3]==8);
   count++;if(a->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE)cubes++;
 }
 assert(count==13&&cubes==1);printf("%zu authentic Breakable source initial state/flash plans (%zu cube with separate save-provider gate), %zu exact hurt frames\n",count,cubes,count*20);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
