#include "marvel_source_input_release.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Abstract identities and read/dispatch outcomes only. No controllers, game
 * runtime, input hardware, selected actor, or actual state is instantiated. */
struct MarvelSourceReleaseController { unsigned identity; };
struct MarvelSourceReleaseActionId { unsigned identity; };
struct MarvelSourceReleaseAction { unsigned identity; };
static const MarvelSourceReleaseController controller = {1};
static const MarvelSourceReleaseActionId id = {2};
static const MarvelSourceReleaseAction first_action = {3};
static const MarvelSourceReleaseAction second_action = {4};

typedef struct Fixture {
    int32_t type;
    MarvelSourceReleaseIdBody id_body;
    MarvelSourceReleaseActionBody action_body;
    const MarvelSourceReleaseAction *references[2];
    const MarvelSourceReleaseAction *expected_receiver;
    bool reset, triggered, pressed;
    unsigned reads, fail_at, calls;
    char trace[32];
} Fixture;

static bool visit(Fixture *f, char marker)
{
    assert(f->calls + 1 < sizeof f->trace);
    f->trace[f->calls++] = marker;
    f->trace[f->calls] = '\0';
    return f->fail_at != f->calls;
}
static bool type_provider(void *ctx, const MarvelSourceReleaseController *c, int32_t *type)
{
    Fixture *f = ctx;
    assert(c == &controller);
    if (!visit(f, 'T')) return false;
    *type = f->type;
    return true;
}
static bool id_provider(void *ctx, const MarvelSourceReleaseActionId *i, MarvelSourceReleaseIdBody *body)
{
    Fixture *f = ctx;
    assert(i == &id);
    if (!visit(f, 'I')) return false;
    *body = f->id_body;
    return true;
}
static bool ref_provider(void *ctx, const MarvelSourceReleaseActionId *i, const MarvelSourceReleaseAction **a)
{
    Fixture *f = ctx;
    assert(i == &id && f->reads < 2);
    if (!visit(f, 'A')) return false;
    *a = f->references[f->reads++];
    return true;
}
static bool body_provider(void *ctx, const MarvelSourceReleaseAction *a, MarvelSourceReleaseActionBody *body)
{
    Fixture *f = ctx;
    assert(a == f->expected_receiver);
    if (!visit(f, 'B')) return false;
    *body = f->action_body;
    return true;
}
static bool reset_provider(void *ctx, const MarvelSourceReleaseAction *a, bool *reset)
{
    Fixture *f = ctx;
    assert(a == f->expected_receiver);
    if (!visit(f, 'R')) return false;
    *reset = f->reset;
    return true;
}
static bool triggered_provider(void *ctx, const MarvelSourceReleaseAction *a, int32_t type, int32_t combo, bool *triggered)
{
    Fixture *f = ctx;
    assert(a == f->expected_receiver && type == f->type && combo == -1);
    if (!visit(f, 'H')) return false;
    *triggered = f->triggered;
    return true;
}
static bool pressed_provider(void *ctx, const MarvelSourceReleaseActionId *i, bool *pressed)
{
    Fixture *f = ctx;
    assert(i == &id);
    if (!visit(f, 'P')) return false;
    *pressed = f->pressed;
    return true;
}
static MarvelSourceInputReleaseOps ops_for(Fixture *f)
{
    MarvelSourceInputReleaseOps ops = {
        f, type_provider, id_provider, ref_provider, body_provider,
        reset_provider, triggered_provider, pressed_provider
    };
    return ops;
}
static Fixture fixture(int32_t type, MarvelSourceReleaseIdBody body)
{
    Fixture f = {0};
    f.type = type;
    f.id_body = body;
    f.action_body = MARVEL_SOURCE_RELEASE_ACTION_BASE;
    f.references[0] = &first_action;
    f.references[1] = &second_action;
    f.expected_receiver = &second_action;
    return f;
}
static unsigned tests;
static void check(Fixture f, const char *trace, bool completed, bool result)
{
    for (unsigned init = 0; init != 2; ++init) {
        Fixture copy = f;
        bool released = (init != 0);
        MarvelSourceInputReleaseOps ops = ops_for(&copy);
        assert(marvel_source_controller_is_released(&ops, &controller, &id, &released) == completed);
        assert(released == (completed ? result : (init != 0)));
        assert(strcmp(copy.trace, trace) == 0);
        ++tests;
    }
}
static void with_failures(Fixture f, const char *trace, bool result)
{
    check(f, trace, true, result);
    /* Every reached provider failure must stop exactly at that callback and
     * leave the result untouched irrespective of source false/true. */
    for (unsigned i = 1; trace[i-1]; ++i) {
        char prefix[32] = {0};
        assert(i < sizeof prefix);
        memcpy(prefix, trace, i);
        f.fail_at = i;
        check(f, prefix, false, false);
    }
}
int main(void)
{
    Fixture f;
    const int32_t ordinary_types[] = {0,1,2,3,4,5,6,7,10,11,12};
    for (unsigned i = 0; i < sizeof ordinary_types / sizeof ordinary_types[0]; ++i) {
        const int32_t type = ordinary_types[i];
        for (int body = MARVEL_SOURCE_RELEASE_ID_BASE; body <= MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION; ++body) {
            f = fixture(type, (MarvelSourceReleaseIdBody)body);
            with_failures(f, "TIAABRH", true);
            f.triggered = true;
            with_failures(f, "TIAABRH", false);
            f.reset = true;
            with_failures(f, "TIAABR", false);
        }
    }
    for (int type = MARVEL_SOURCE_RELEASE_NETWORK; type <= MARVEL_SOURCE_RELEASE_DEBUG; ++type) {
        for (int body = MARVEL_SOURCE_RELEASE_ID_BASE; body <= MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION; ++body) {
            f = fixture(type, (MarvelSourceReleaseIdBody)body);
            with_failures(f, "TIAABR", false);
            f.reset = true;
            with_failures(f, "TIAABR", false);
        }
    }
    /* Base class uses base path even for type 13, regardless of pressed. */
    f = fixture(MARVEL_SOURCE_RELEASE_CUSTOM_PLATFORM, MARVEL_SOURCE_RELEASE_ID_BASE);
    f.pressed = true;
    with_failures(f, "TIAABRH", true);
    f.references[0] = 0;
    with_failures(f, "TIA", false);
    f = fixture(0, MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION);
    f.references[0] = 0;
    with_failures(f, "TIA", false);

    /* Original specialized type 13 deliberately permits null Action; it
     * then uses actual specialized _currentPressed, not a generic held hit. */
    f = fixture(MARVEL_SOURCE_RELEASE_CUSTOM_PLATFORM, MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION);
    with_failures(f, "TIAARP", true);
    f.pressed = true;
    with_failures(f, "TIAARP", false);
    f.reset = true;
    with_failures(f, "TIAAR", false);
    f.references[0] = 0;
    with_failures(f, "TIAP", false);
    f.pressed = false;
    with_failures(f, "TIAP", true);

    /* Source null on the second reached callvirt is operational failure. */
    f = fixture(0, MARVEL_SOURCE_RELEASE_ID_BASE);
    f.references[1] = 0;
    check(f, "TIAA", false, false);
    f = fixture(MARVEL_SOURCE_RELEASE_CUSTOM_PLATFORM, MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION);
    f.references[1] = 0;
    check(f, "TIAA", false, false);
    f = fixture(0, (MarvelSourceReleaseIdBody)0);
    check(f, "TI", false, false);
    f = fixture(0, MARVEL_SOURCE_RELEASE_ID_BASE);
    f.action_body = (MarvelSourceReleaseActionBody)0;
    check(f, "TIAAB", false, false);

    /* No extra providers are demanded on original short-circuit branches. */
    {
        bool released = true;
        f = fixture(0, MARVEL_SOURCE_RELEASE_ID_BASE);
        f.references[0] = 0;
        MarvelSourceInputReleaseOps ops = ops_for(&f);
        ops.resolve_action_body = 0;
        ops.get_was_just_reset = 0;
        ops.action_is_triggered = 0;
        ops.read_id_current_pressed = 0;
        assert(marvel_source_controller_is_released(&ops, &controller, &id, &released));
        assert(!released && !strcmp(f.trace, "TIA"));
        ++tests;
    }
    {
        bool released = true;
        f = fixture(0, MARVEL_SOURCE_RELEASE_ID_BASE);
        f.reset = true;
        MarvelSourceInputReleaseOps ops = ops_for(&f);
        ops.action_is_triggered = 0;
        ops.read_id_current_pressed = 0;
        assert(marvel_source_controller_is_released(&ops, &controller, &id, &released));
        assert(!released && !strcmp(f.trace, "TIAABR"));
        ++tests;
    }
    {
        bool released = false;
        f = fixture(MARVEL_SOURCE_RELEASE_CUSTOM_PLATFORM, MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION);
        f.references[0] = 0;
        MarvelSourceInputReleaseOps ops = ops_for(&f);
        ops.resolve_action_body = 0;
        ops.get_was_just_reset = 0;
        ops.action_is_triggered = 0;
        assert(marvel_source_controller_is_released(&ops, &controller, &id, &released));
        assert(released && !strcmp(f.trace, "TIAP"));
        ++tests;
    }
    {
        bool released = true;
        f = fixture(0, MARVEL_SOURCE_RELEASE_ID_BASE);
        MarvelSourceInputReleaseOps ops = ops_for(&f);
        ops.get_controller_type = 0;
        assert(!marvel_source_controller_is_released(&ops, &controller, &id, &released));
        assert(released && !f.calls);
        assert(!marvel_source_controller_is_released(&ops, 0, &id, &released));
        assert(!marvel_source_controller_is_released(&ops, &controller, 0, &released));
        assert(!marvel_source_controller_is_released(&ops, &controller, &id, 0));
        assert(released && !f.calls);
        tests += 4;
    }
    printf("PASS %u abstract release branch/order/failure checks\n", tests);
    return 0;
}
