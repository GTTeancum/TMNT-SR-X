#include "marvel_cgr_char_init_fields.h"
#include <limits.h>
#include <math.h>
#include <string.h>

enum {
    CGR_INIT_BOX = 1, CGR_INIT_MAX_HP = 2, CGR_INIT_PUSHBACK = 4,
    CGR_INIT_FACING = 8, CGR_INIT_VULN_DEPTH = 16
};

typedef struct {
    BodyBox box;
    Range vulnerability_depth;
    int max_hp;
    float pushback;
    bool face_right_on_start;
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
    } else if (!strcmp(f->owner,"Character") && !strcmp(f->name,"VulnerabilityBoxDepth")) {
        if ((at->seen & CGR_INIT_VULN_DEPTH) || f->kind != MARVEL_ROLE_F32 || f->width != 2 ||
            !isfinite(f->value.floatv[0]) || !isfinite(f->value.floatv[1]))
            return false;
        /* Copy authored endpoints, not a symmetric or sorted replacement. */
        at->vulnerability_depth = (Range){.min=f->value.floatv[0],.max=f->value.floatv[1]};
        at->seen |= CGR_INIT_VULN_DEPTH;
    } else if (!strcmp(f->owner,"AnimatedGameObject") && !strcmp(f->name,"FaceRightOnStart")) {
        if ((at->seen & CGR_INIT_FACING) || f->kind != MARVEL_ROLE_BOOL || f->width != 1)
            return false;
        at->face_right_on_start = f->value.flag;
        at->seen |= CGR_INIT_FACING;
    }
    return true;
}

bool marvel_cgr_project_char_init_fields_with_facing(MarvelCookedBytes bytes,
                                                      CharClass *cls, bool *face_right_on_start)
{
    Fields fields = {0};
    MarvelCookedObjectPrefix prefix;
    const unsigned class_fields = CGR_INIT_BOX|CGR_INIT_MAX_HP|CGR_INIT_PUSHBACK|CGR_INIT_VULN_DEPTH;
    const unsigned needed = class_fields | (face_right_on_start ? CGR_INIT_FACING : 0);
    if (!cls || !marvel_cooked_cosmic_ghost_rider_template_read(bytes,&prefix,project,&fields) ||
        (fields.seen & needed) != needed)
        return false;

    cls->collisionBox = fields.box;
    cls->vulnerabilityBoxDepth = fields.vulnerability_depth;
    cls->maxHP = fields.max_hp;
    cls->pushbackSpeedFactor = fields.pushback;
    if (face_right_on_start) *face_right_on_start = fields.face_right_on_start;
    return true;
}

bool marvel_cgr_project_char_init_fields(MarvelCookedBytes bytes, CharClass *cls)
{
    return marvel_cgr_project_char_init_fields_with_facing(bytes,cls,NULL);
}
