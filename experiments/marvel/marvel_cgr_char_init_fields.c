#include "marvel_cgr_char_init_fields.h"
#include <limits.h>
#include <math.h>
#include <string.h>

enum { CGR_INIT_BOX = 1, CGR_INIT_MAX_HP = 2, CGR_INIT_PUSHBACK = 4 };

typedef struct {
    BodyBox box;
    int max_hp;
    float pushback;
    unsigned seen;
} Fields;

static bool native_int(int64_t value, int *out)
{
    if (value < INT_MIN || value > INT_MAX) return false;
    *out = (int)value;
    return true;
}

static bool project(void *ctx, const MarvelCookedRoleField *f)
{
    Fields *at = ctx;
    if (f->depth) return true;
    if (!strcmp(f->owner,"Actor2d") && !strcmp(f->name,"CollisionBox")) {
        if ((at->seen & CGR_INIT_BOX) || f->kind != MARVEL_ROLE_I32 || f->width != 4 ||
            !native_int(f->value.intv[0],&at->box.x) || !native_int(f->value.intv[1],&at->box.y) ||
            !native_int(f->value.intv[2],&at->box.w) || !native_int(f->value.intv[3],&at->box.h) ||
            at->box.w <= 0 || at->box.h <= 0)
            return false;
        at->seen |= CGR_INIT_BOX;
    } else if (!strcmp(f->owner,"Character") && !strcmp(f->name,"MaxHP")) {
        if ((at->seen & CGR_INIT_MAX_HP) || f->kind != MARVEL_ROLE_I32 || f->width != 1 ||
            !native_int(f->value.intv[0],&at->max_hp) || at->max_hp <= 0)
            return false;
        at->seen |= CGR_INIT_MAX_HP;
    } else if (!strcmp(f->owner,"Character") && !strcmp(f->name,"PushbackSpeedFactor")) {
        if ((at->seen & CGR_INIT_PUSHBACK) || f->kind != MARVEL_ROLE_F32 || f->width != 1 ||
            !isfinite(f->value.floatv[0]))
            return false;
        at->pushback = f->value.floatv[0];
        at->seen |= CGR_INIT_PUSHBACK;
    }
    return true;
}

bool marvel_cgr_project_char_init_fields(MarvelCookedBytes bytes, CharClass *cls)
{
    Fields fields = {0};
    MarvelCookedObjectPrefix prefix;
    if (!cls || !marvel_cooked_cosmic_ghost_rider_template_read(bytes,&prefix,project,&fields) ||
        fields.seen != (CGR_INIT_BOX|CGR_INIT_MAX_HP|CGR_INIT_PUSHBACK))
        return false;

    cls->collisionBox = fields.box;
    cls->maxHP = fields.max_hp;
    cls->pushbackSpeedFactor = fields.pushback;
    return true;
}
