/* HOST actual typed MissionSelect controls and original native authored
 * BG and node frame rectangles. Source pure layout path only, no actual
 * user selection, native rendering, Story context or consent. */
#include "marvel_stage01_mission_map_view.h"
#include "animdata.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);fseek(f,0,2);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
int main(int argc,char**argv)
{
 assert(argc==3);MarvelCookedBytes m=file(argv[1]),a=file(argv[2]);MarvelFrontendMenu ui={.nodes=calloc(128,sizeof *ui.nodes),.fields=calloc(4096,sizeof *ui.fields),.capacity=128,.field_capacity=4096};
 const char*k="Menu\\Project\\MissionSelect";assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},m,&ui));
 AnimSet set={0};assert(animDataParse(&set,(void*)a.data,a.size));
 const int bg=animFind(&set,"BgLevel01"),node=animFind(&set,"Nodelocked");assert(bg>=0&&node>=0);
 const TanmFrame*bgf=set.frames+set.anims[bg].firstFrame,*nf=set.frames+set.anims[node].firstFrame;
 const MarvelFrontendNode *s=NULL,*p=NULL;
 for(size_t i=0;i<ui.count;++i){if(marvel_cooked_string_equals(ui.nodes[i].base.name,"Stage01"))s=ui.nodes+i;
    if(marvel_cooked_string_equals(ui.nodes[i].base.name,"Prologue"))p=ui.nodes+i;}
 assert(s&&p&&s->base.x==269&&s->base.y==109);
 int32_t sx=(int32_t)s->base.x+nf->rectX+nf->rectW/2,px=(int32_t)p->base.x+nf->rectX+nf->rectW/2;
 float at_start,at_half,at_end;
 assert(marvel_source_mission_map_offset(px,sx,.2f,480,bgf->rectW,&at_start));
 assert(marvel_source_mission_map_offset(px,sx,.1f,480,bgf->rectW,&at_half));
 assert(marvel_source_mission_map_offset(px,sx,0,480,bgf->rectW,&at_end));
 assert(at_start>=at_half&&at_half>=at_end);
 printf("HOST actual authored MissionSelect BG width=%u Stage01/prologue node centers %d/%d source mixed Linear/Sine group X %g/%g/%g; no guest view or consent.\n",bgf->rectW,sx,px,at_start,at_half,at_end);
 animDataFree(&set);free(ui.nodes);free(ui.fields);free((void*)m.data);return 0;
}
