#include "marvel_source_input_reset_atomic.h"
/* Source leaf scope only: the real InputAction provider has not been wired. */
bool source_flag_read(const atomic_bool *flag) {
    return marvel_source_input_reset_read(flag);
}
void source_flag_reset(atomic_bool *flag) {
    marvel_source_input_reset_source(flag);
}
void source_flag_tick(atomic_bool *flag) {
    marvel_source_input_tick_source(flag);
}
#ifdef MARVEL_SOURCE_INPUT_RESET_ATOMIC_HOST_TEST
#include <assert.h>
int main(void) {
    atomic_bool menu_action = ATOMIC_VAR_INIT(false);
    atomic_bool other_action = ATOMIC_VAR_INIT(false);
    source_flag_tick(&menu_action);
    assert(!source_flag_read(&menu_action));
    source_flag_reset(&menu_action);
    assert(source_flag_read(&menu_action) && !source_flag_read(&other_action));
    source_flag_reset(&other_action);
    source_flag_tick(&menu_action);
    assert(!source_flag_read(&menu_action) && source_flag_read(&other_action));
    source_flag_tick(&other_action);
    assert(!source_flag_read(&other_action));
    return 0;
}
#endif
