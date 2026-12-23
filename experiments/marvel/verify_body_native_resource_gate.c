/* Host-only negative lease gate check for actual independently converted
 * original shared body animator artifacts. Run only after their exact
 * full table/texture native readback passes: animDataParse trusts the
 * canonical source writer's internal table offsets. No fake native
 * material backing, allocation generations, or resource owner proof. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "marvel_stage01_body_native_resources.h"
static int check(const char *root,const char *rel,const char *clip)
{
    size_t npath=strlen(root)+strlen(rel)+2;
    char *path=malloc(npath);assert(path);
    snprintf(path,npath,"%s/%s",root,rel);FILE *f=fopen(path,"rb");free(path);
    if(!f)return 1;
    fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);
    if(n<=0){fclose(f);return 1;}
    void *b=malloc((size_t)n);assert(b);
    if(fread(b,1,(size_t)n,f)!=(size_t)n||fgetc(f)!=EOF){fclose(f);free(b);return 1;}
    fclose(f);AnimSet a={0};
    if(!animDataParse(&a,b,(size_t)n))return 1;
    int ix=animFind(&a,clip);
    if(ix<0){animDataFree(&a);return 1;}
    printf("%s real host parsed clip %s native index %d; sheets=%u data-only, live structure=%d\n",
        rel,clip,ix,a.hdr->sheetCount,marvel_stage01_body_native_anim_structure(&a,(size_t)n));
    assert(!a.sheets&&!a.sheetState);
    assert(!marvel_stage01_body_native_anim_structure(&a,(size_t)n));
    animDataFree(&a);return 0;
}
int main(int argc,char **argv)
{
    if(argc!=2&&argc!=3)return 2;
    if(check(argv[1],"anim/Animations/HUD/Special/Special.anm","Teamattack1")||
       check(argv[1],"anim/Animations/HUD/Players/Players.anm","Activebarhp")||
       check(argv[1],"anim/Animations/FX/Swap/Swap.anm","SparkSwap")||
       check(argv[1],"anim/Animations/Players/Spiderman/WebPull/WebPull.anm","Webtip"))
       return 1;
    /* Optional protected primary output requires actual accepted v4 parser.
     * This proves data-only refusal even when every typed source clip and
     * sheet has already passed independent host decoder verification. */
    if(argc==3&&(check(argv[2],"anim/Animations/Players/Nova/Nova.anm","Sprint")||
                 check(argv[2],"anim/Animations/Players/Spiderman/Spiderman.anm","Sprintend")))return 1;
    return 0;
}
