/* Host-only cast projection check against privately decoded actual
 * Cutscenes/Level01/Level01_IntroCutscene.zpbn bytes on stdin. This
 * exercises typed metadata projection, not Stage/Scene rendering or act. */
#include "marvel_stage01_native_intro_casts.h"
#include <stdio.h>
#include <string.h>

static uint8_t payload[65536];
static MarvelNYCutCast casts[128];
static MarvelNYCutChapter chapters[32];
static MarvelNYCutAction actions[256];
static LvlCutsceneCast native[128];

int main(void)
{
    size_t n=fread(payload,1,sizeof payload,stdin);
    MarvelNYCutProgram p={0};
    MarvelCookedActionIssue issue;
    const MarvelNYCutBuffers buffers={casts,chapters,actions,128,32,256};
    if (!n||!feof(stdin)||!marvel_ny_cut_program_read((MarvelCookedBytes){payload,n},
            &buffers,&p,&issue)||p.cast_count!=21||p.action_count!=29||
        !marvel_stage01_project_intro_native_casts(&p,native,128))
        return 1;
    if (native[9].kind!=CS_CAST_GAMEOBJECT||strcmp(native[9].objectName,"Player0Spawn")||
        casts[9].authored.position[0]!=272.f||casts[9].authored.position[1]!=746.f||
        native[4].kind!=CS_CAST_PLAYER||native[4].playerId!=0)
        return 2;
    printf("Actual Intro projection accepted %zu cast descriptors; Player0Spawn cast snapshot=(%g,%g,%g)\n",
        p.cast_count,casts[9].authored.position[0],casts[9].authored.position[1],casts[9].authored.position[2]);
    puts("The live marker Source SetGameObject binding must capture its actual (different) room position");
    /* A new unsupported standalone animation cast must not be silently
     * coerced to native GameObject/Player metadata. */
    casts[0].authored.kind=MARVEL_COOKED_CAST_ANIMATION;
    if (marvel_stage01_project_intro_native_casts(&p,native,128)) return 3;
    puts("Unsupported variant rejected");
    return 0;
}
