#ifndef MARVEL_ATTACK_AUTHORED_VERTICAL_H
#define MARVEL_ATTACK_AUTHORED_VERTICAL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ATTACK_VERTICAL_SPEED,
    MARVEL_ATTACK_VERTICAL_ACCELERATION,
    MARVEL_ATTACK_VERTICAL_MAX_SPEED
} MarvelAttackVerticalField;

typedef enum {
    MARVEL_ATTACK_VERTICAL_UNAVAILABLE,
    MARVEL_ATTACK_VERTICAL_ABSENT,
    MARVEL_ATTACK_VERTICAL_INCOMPLETE,
    MARVEL_ATTACK_VERTICAL_APPLIED
} MarvelAttackVerticalResult;

typedef struct {
    void *ctx;
    /* Called at the actual Character #5453 phase.
     * True/zero is the actual null CurrentAttack, not an unknown mount. */
    bool (*read_current_attack)(void *, uint64_t *);
    /* Follow the actual actor BodyComponent and its Displacement for each
     * call, without caching across paired reads. Hold a nonnull target
     * through its corresponding setter, even when a later read differs. */
    bool (*read_displacement)(void *, uint64_t *);
    /* Success initializes all three f32 components of the actual value. */
    bool (*read_vector)(void *, uint64_t, MarvelAttackVerticalField, float out_xyz[3]);
    bool (*read_attack_speed_z)(void *, uint64_t, float *);
    bool (*read_settings_gravity)(void *, MarvelAttackVerticalField, float *);
    bool (*read_attack_gravity_factor)(void *, uint64_t, float *);
    bool (*write_vector)(void *, uint64_t, MarvelAttackVerticalField, const float xyz[3]);
} MarvelAttackVerticalOps;

/* Original Character #5453 only. The caller retains the actual actor and
 * captured attack through this invocation, after its real authored phase
 * gate. No integrator-factor write, actor gravity fallback, finite check,
 * or old-motion smoothing. INCOMPLETE may follow real writes; no replay. */
static inline MarvelAttackVerticalResult marvel_attack_apply_authored_vertical(
    const MarvelAttackVerticalOps *o)
{
    if (!o || !o->read_current_attack)
        return MARVEL_ATTACK_VERTICAL_UNAVAILABLE;
    uint64_t attack = 0;
    if (!o->read_current_attack(o->ctx, &attack))
        return MARVEL_ATTACK_VERTICAL_UNAVAILABLE;
    if (!attack)
        return MARVEL_ATTACK_VERTICAL_ABSENT;
    if (!o->read_displacement || !o->read_vector || !o->read_attack_speed_z ||
        !o->read_settings_gravity || !o->read_attack_gravity_factor || !o->write_vector)
        return MARVEL_ATTACK_VERTICAL_UNAVAILABLE;

    for (int i = MARVEL_ATTACK_VERTICAL_SPEED; i <= MARVEL_ATTACK_VERTICAL_MAX_SPEED; ++i) {
        const MarvelAttackVerticalField field = (MarvelAttackVerticalField)i;
        uint64_t destination = 0, source = 0;
        float xyz[3], z;
        if (!o->read_displacement(o->ctx, &destination) ||
            !o->read_displacement(o->ctx, &source) || !source ||
            !o->read_vector(o->ctx, source, field, xyz))
            return MARVEL_ATTACK_VERTICAL_INCOMPLETE;
        if (field == MARVEL_ATTACK_VERTICAL_SPEED) {
            if (!o->read_attack_speed_z(o->ctx, attack, &z))
                return MARVEL_ATTACK_VERTICAL_INCOMPLETE;
        } else {
            float gravity, factor;
            if (!o->read_settings_gravity(o->ctx, field, &gravity) ||
                !o->read_attack_gravity_factor(o->ctx, attack, &factor))
                return MARVEL_ATTACK_VERTICAL_INCOMPLETE;
            z = gravity * factor;
        }
        xyz[2] = z;
        if (!destination || !o->write_vector(o->ctx, destination, field, xyz))
            return MARVEL_ATTACK_VERTICAL_INCOMPLETE;
    }
    return MARVEL_ATTACK_VERTICAL_APPLIED;
}

#endif
