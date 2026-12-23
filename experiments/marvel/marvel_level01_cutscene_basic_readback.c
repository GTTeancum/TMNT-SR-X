/* Host-only exact typed source cutscene cast/action receipt.
 * Uses original bounded native source decoder; publish only at complete EOF.
 * Private input member key is assigned by the caller's actual CutscenePlayer.
 * Hex text/GUID records avoid ambiguous delimiter interpretation. */
#include "cooked_cutscene_actions_live.h"
#include <stdio.h>

static MarvelNYCutCast casts[256];
static MarvelNYCutChapter chapters[256];
static MarvelNYCutAction actions[2048];
static uint8_t source_bytes[8*1024*1024];

static void bytes_hex(MarvelCookedBytes b) {
    for (size_t k=0;k<b.size;k++) printf("%02x",(unsigned)b.data[k]);
}
static void guid_hex(MarvelCookedGuid b) {
    bytes_hex((MarvelCookedBytes){b.identity,sizeof b.identity});
}
int main(void) {
    const size_t n = fread(source_bytes,1,sizeof source_bytes,stdin);
    if (!feof(stdin) || ferror(stdin)) return 2;
    MarvelNYCutBuffers b = {casts,chapters,actions,256,256,2048};
    MarvelNYCutProgram program = {0};
    MarvelCookedActionIssue issue = {0};
    if (!marvel_ny_cut_program_read((MarvelCookedBytes){source_bytes,n}, &b, &program, &issue)) {
        fprintf(stderr,"unaccepted complete authored cutscene at %zu\n",issue.at);
        return 3;
    }
    printf("CUT\t%zu\t%zu\t%zu\t%zu\t%d\n",n,program.cast_count,program.chapter_count,
           program.action_count,program.stored_wait);
    for (size_t i=0;i<program.cast_count;i++) {
        const MarvelCookedCutsceneCast *c=&program.casts[i].authored;
        printf("CAST\t%zu\t%u\t",i,(unsigned)c->kind);guid_hex(c->id);
        putchar('\t');bytes_hex(c->name);
        putchar('\t');bytes_hex(c->game_object_name);
        putchar('\t');bytes_hex(c->animation_set);
        putchar('\t');bytes_hex(c->start_animation);
        putchar('\n');
    }
    for (size_t i=0;i<program.action_count;i++) {
        const MarvelCookedCutsceneAction *a=&program.actions[i].authored;
        printf("ACT\t%zu\t%u\t",i,(unsigned)a->kind);guid_hex(a->base_cast);
        if (a->kind==MARVEL_COOKED_CUT_PLAY_ANIMATION) {
            putchar('\t');guid_hex(a->u.animation.animation_cast);
            putchar('\t');bytes_hex(a->u.animation.id);
            putchar('\t');bytes_hex(a->u.animation.fallback_name);
            printf("\t%d",a->u.animation.loop);
        } else if (a->kind==MARVEL_COOKED_CUT_SET_ACTIVE || a->kind==MARVEL_COOKED_CUT_SET_VISIBLE) {
            printf("\t%d",a->u.flag);
        } else if (a->kind==MARVEL_COOKED_CUT_SET_ANIM_COLOR) {
            putchar('\t');bytes_hex((MarvelCookedBytes){a->u.rgba,4});
        }
        putchar('\n');
    }
    return 0;
}

