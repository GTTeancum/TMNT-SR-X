/* Host synthetic typed decoder test, not real original actor dispatch. */
#include <assert.h>
#include <stdio.h>
#include "marvel_typed_animation_messages.h"
int main(void){
    MarvelTypedAnimationValue m;
    assert(marvel_decode_typed_animation_value(MARVEL_CUSTOM_COMBAT_REACTION,"EndOfAntic",&m));
    assert(m.decoded&&m.value.combat.state==MARVEL_REACTION_END_OF_ANTIC&&!m.value.combat.anchor.data);
    assert(marvel_decode_typed_animation_value(MARVEL_CUSTOM_COMBAT_REACTION,"StartOfRecovery:",&m));
    assert(m.value.combat.state==MARVEL_REACTION_START_OF_RECOVERY&&m.value.combat.anchor.data&&!m.value.combat.anchor.size);
    assert(marvel_decode_typed_animation_value(MARVEL_CUSTOM_COMBAT_REACTION,"Shoot:ExampleAnchor",&m));
    assert(m.value.combat.state==MARVEL_REACTION_SHOOT&&marvel_animation_text_eq(m.value.combat.anchor,"ExampleAnchor"));
    assert(!marvel_decode_typed_animation_value(MARVEL_CUSTOM_COMBAT_REACTION,"Unknown:ExampleAnchor",&m));
    assert(marvel_decode_typed_animation_value(MARVEL_CUSTOM_SPAWN,"FX\\Example:Motion:InvertParent:Anchor:True",&m));
    assert(m.value.spawn.linked&&m.value.spawn.flip==MARVEL_SPAWN_INVERT_PARENT&&marvel_animation_text_eq(m.value.spawn.path,"FX\\Example"));
    assert(!marvel_decode_typed_animation_value(MARVEL_CUSTOM_SPAWN,"FX\\Example:Motion:Guess:Anchor:True",&m));
    assert(marvel_decode_typed_animation_value(MARVEL_CUSTOM_THROW_REACTION,"True:False:0:Anchor:NoChange:-0.001:0",&m));
    assert(m.value.thrown.horizontal&&!m.value.thrown.vertical&&m.value.thrown.offset_y<0&&marvel_animation_text_eq(m.value.thrown.animation_to_play,"NoChange"));
    assert(marvel_decode_typed_animation_value(MARVEL_CUSTOM_ACTIVATE_SPAWNER,"Anchor",&m));
    assert(marvel_animation_text_eq(m.value.spawner.anchor,"Anchor"));
    assert(marvel_original_exact_basic_noop(TANM_MSG_EVENT,0));
    assert(marvel_original_exact_basic_noop(TANM_MSG_MARVEL_CUSTOM,MARVEL_CUSTOM_COMBAT_REACTION));
    assert(!marvel_original_exact_basic_noop(TANM_MSG_MARVEL_CUSTOM,MARVEL_CUSTOM_SPAWN));
    puts("typed exact custom enum/anchor/spawn/throw/no-op checks PASS");return 0;
}
