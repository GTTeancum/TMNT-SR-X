#include "marvel_original_character_init_composition.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    const MarvelOriginalAnimatedObjectCall root={1,10};
    MarvelCharacterInitCompositionOps absent={0};
    assert(!marvel_original_character_init_providers_ready(0));
    assert(!marvel_original_character_init_providers_ready(&absent));
    assert(marvel_original_character_init_composition(&absent,0,&root)==MARVEL_CHARACTER_INIT_NOT_STARTED);
    puts("PASS three Character.Init unavailable-provider structural checks (no phase invoked)");
    return 0;
}
