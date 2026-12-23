/* HOST ONLY: authentic typed illustrated program and actual native art
 * data. No live context entry, sound delivery, texture residency, user
 * consent, or game launch is certified. */
#include "cooked_cutscene_actions_live.h"
#include "animdata.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes read_file(const char*p)
{FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv)
{
    assert(argc==3);
    MarvelCookedBytes source=read_file(argv[1]),native=read_file(argv[2]);
    MarvelNYCutCast casts[6];MarvelNYCutChapter chapters[1];MarvelNYCutAction actions[35];
    MarvelNYCutBuffers buffers={casts,chapters,actions,6,1,35};MarvelNYCutProgram p={0};
    assert(marvel_ny_cut_program_read(source,&buffers,&p,NULL)&&p.cast_count==6&&p.chapter_count==1&&p.action_count==35);
    assert(marvel_cooked_string_equals(p.chapters[0].name,"Panel1"));
    AnimSet art={0};assert(animDataParse(&art,(void*)native.data,native.size));assert(art.hdr->animCount==7&&art.hdr->paletteRows==0);
    const char*start[]={"Bg2","Watcher","Annihilusblue","Annihilus","Earth","Frame"};
    for(size_t i=0;i<6;++i){
        const MarvelCookedCutsceneCast*c=&p.casts[i].authored;
        assert(c->kind==MARVEL_COOKED_CAST_ANIMATION&&!c->render_flash_texture&&
         marvel_cooked_string_equals(c->animation_set,"Animations\\CutsceneIllustrated\\Stage01Intro\\Stage01Intro"));
        assert(marvel_cooked_string_equals(c->start_animation,start[i]));
        Animator a;animatorInit(&a,&art);animatorReset(&a);
        int ix=animFind(&art,start[i]);assert(ix>=0);
        assert(animatorRequireMarvelClip(&a,(unsigned)ix));
        animatorSetAnim(&a,ix);assert(a.anim==ix);
    }
    static const unsigned original[]={12,7,13,14,3,3,3,1,1,10,15,14,3,4,11,1,4,7,15,1,10,4,7,11,4,7,4,7,10,4,7,4,7,4,13};
    for(size_t i=0;i<35;++i)assert((unsigned)p.actions[i].authored.kind==original[i]);
    assert(p.actions[34].authored.blocking);
    assert(!marvel_ny_cut_program_read((MarvelCookedBytes){source.data,source.size-1},&buffers,&p,NULL));
    printf("HOST actual illustrated Intro typed EOF %zu, 6/35/1, original action order, 7 clips, all actual AnimationIDs including first Bg2 resolve exact native index; truncated rejected; no playback/context/consent\n",source.size);
    animDataFree(&art);free((void*)source.data);return 0;
}
