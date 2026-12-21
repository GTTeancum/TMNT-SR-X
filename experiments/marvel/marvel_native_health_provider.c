#include "marvel_native_health_provider.h"

bool marvel_native_health_get_attached(void *provider, MarvelHeroIdentity actor, MarvelHealthStatIdentity *out)
{
    const MarvelNativeHealthProvider *ops = provider;
    const MarvelHealthAttachment *installed = NULL;
    uint64_t lifetime = 0;
    return ops && actor && out && ops->lookup_actor_attachment &&
           ops->lookup_actor_attachment(ops->ctx, actor, &lifetime, &installed) &&
           marvel_health_read_attachment(installed, lifetime, out);
}

static bool fixed_hp_reader(const MarvelNativeHealthProvider *ops, MarvelHeroSlotRef fixed_slot,
                            int32_t *out)
{
    MarvelHeroIdentity record = 0;
    return ops->resolve_fixed_hero_record(ops->ctx, fixed_slot, &record) && record &&
           ops->read_raw_hero_hp(ops->ctx, record, out);
}

bool marvel_native_health_read_hp(void *provider, MarvelHealthStatIdentity receiver, int32_t *out)
{
    const MarvelNativeHealthProvider *ops = provider;
    MarvelNativeHealthView view;
    if (!ops || !receiver || !out || !ops->resolve_stat ||
        !ops->resolve_stat(ops->ctx, receiver, &view))
        return false;
    if (view.kind == MARVEL_HEALTH_REAL_DEFAULT) {
        const Character *c = view.owner.default_actor_cells;
        if (!c || c->obj.kind != OBJ_PLAYER)
            return false;
        *out = c->hp;
        return true;
    }
    int32_t hp;
    if (view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat ||
        !ops->resolve_fixed_hero_record || !ops->read_raw_hero_hp ||
        !fixed_hp_reader(ops, view.owner.fixed_slot, &hp))
        return false;
    *out = hp;
    return true;
}

bool marvel_native_health_read_installed_hp(void *provider, MarvelHeroIdentity actor, int32_t *out)
{
    MarvelHealthStatIdentity installed = 0;
    return out && marvel_native_health_get_attached(provider, actor, &installed) &&
           marvel_native_health_read_hp(provider, installed, out);
}

static bool fixed_hp_writer(const MarvelNativeHealthProvider *ops, MarvelHeroSlotRef fixed_slot,
                            MarvelHealthStatIdentity installed, const int32_t *pending_minimum,
                            int32_t requested)
{
    void *context = ops->ctx;
    MarvelHeroIdentity record = 0;
    uint64_t stage = 0;
    int32_t applied_min = 0, max_hp;
    if (!ops->resolve_fixed_hero_record(context, fixed_slot, &record) || !record ||
        !ops->read_current_stage(context, &stage))
        return false;
    const bool has_stage = stage != 0;
    bool prologue = false;
    if (has_stage) {
        /* Retail reads CurrentStageData afresh before calling IsPrologue.
           Do not reuse the first result or fall back on a failed second read. */
        stage = 0;
        if (!ops->read_current_stage(context, &stage) || !stage ||
            !ops->read_stage_is_prologue(context, stage, &prologue))
            return false;
    }
    if (!(has_stage && prologue)) {
        if (pending_minimum)
            applied_min = *pending_minimum;
        else if (!ops->read_fixed_minimum(context, installed, &applied_min))
            return false;
    }
    if (!ops->read_raw_hero_maximum(context, record, &max_hp))
        return false;
    const int32_t floor = marvel_fixed_hero_hp_floor(applied_min, has_stage, prologue);
    const int32_t capped = marvel_health_slot_clamp(requested, floor, max_hp);
    return ops->write_raw_hero_hp(context, record, capped);
}

bool marvel_native_health_set_fixed_hp(void *provider, MarvelHealthStatIdentity receiver,
                                       int32_t requested)
{
    const MarvelNativeHealthProvider *ops = provider;
    MarvelNativeHealthView view;
    if (!ops || !receiver || !ops->resolve_stat || !ops->resolve_fixed_hero_record ||
        !ops->read_fixed_minimum || !ops->read_raw_hero_maximum || !ops->write_raw_hero_hp ||
        !ops->read_current_stage || !ops->read_stage_is_prologue ||
        !ops->resolve_stat(ops->ctx, receiver, &view) ||
        view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat)
        return false;
    return fixed_hp_writer(ops, view.owner.fixed_slot, receiver, NULL, requested);
}

bool marvel_native_health_prepare_pending_fixed_hp(const MarvelNativeHealthProvider *ops,
                                                   MarvelHeroSlotRef fixed_slot,
                                                   int32_t *pending_minimum)
{
    if (!ops || !fixed_slot.seat || !pending_minimum || !ops->resolve_fixed_hero_record ||
        !ops->read_raw_hero_hp || !ops->read_raw_hero_maximum || !ops->write_raw_hero_hp ||
        !ops->read_current_stage || !ops->read_stage_is_prologue)
        return false;

    /* The fresh managed adapter's local min is zero; the base constructor
       only seeds its own HP/max cells, not this field or the fixed roster. */
    *pending_minimum = 0;
    int32_t current_hp;
    /* Constructor reads the fixed slot, then invokes HP.set which resolves
       that slot afresh. The current installed HealthStat is unaffected. */
    return fixed_hp_reader(ops, fixed_slot, &current_hp) &&
           fixed_hp_writer(ops, fixed_slot, 0, pending_minimum, current_hp);
}

bool marvel_native_health_set_minimum(void *provider, MarvelHealthStatIdentity stat, int32_t minimum)
{
    const MarvelNativeHealthProvider *ops = provider;
    MarvelNativeHealthView view;
    if (!ops || !stat || !ops->resolve_stat || !ops->resolve_stat(ops->ctx, stat, &view))
        return false;

    const int32_t raw_min = minimum < 0 ? 0 : minimum;
    if (view.kind == MARVEL_HEALTH_REAL_DEFAULT) {
        Character *c = view.owner.default_actor_cells;
        if (!c || c->obj.kind != OBJ_PLAYER)
            return false;
        c->minHP = raw_min;
        c->hp = marvel_health_slot_clamp(c->hp, c->minHP, c->maxHP);
        return true;
    }
    if (view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat ||
        !ops->write_fixed_minimum || !ops->read_fixed_minimum || !ops->resolve_fixed_hero_record ||
        !ops->read_raw_hero_hp || !ops->read_raw_hero_maximum || !ops->write_raw_hero_hp ||
        !ops->read_current_stage || !ops->read_stage_is_prologue)
        return false;

    int32_t unchanged_hp;
    /* MinHP.set stores its own field then rereads HP before HP.set. */
    return ops->write_fixed_minimum(ops->ctx, stat, raw_min) &&
           fixed_hp_reader(ops, view.owner.fixed_slot, &unchanged_hp) &&
           fixed_hp_writer(ops, view.owner.fixed_slot, stat, NULL, unchanged_hp);
}

bool marvel_native_health_read_maximum(void *provider, MarvelHealthStatIdentity receiver,
                                        int32_t *out)
{
    const MarvelNativeHealthProvider *ops = provider;
    MarvelNativeHealthView view;
    if (!ops || !receiver || !out || !ops->resolve_stat ||
        !ops->resolve_stat(ops->ctx, receiver, &view))
        return false;
    if (view.kind == MARVEL_HEALTH_REAL_DEFAULT) {
        const Character *c = view.owner.default_actor_cells;
        if (!c || c->obj.kind != OBJ_PLAYER)
            return false;
        *out = c->maxHP;
        return true;
    }
    MarvelHeroIdentity record = 0;
    int32_t maximum;
    if (view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat ||
        !ops->resolve_fixed_hero_record || !ops->read_raw_hero_maximum ||
        !ops->resolve_fixed_hero_record(ops->ctx, view.owner.fixed_slot, &record) || !record ||
        !ops->read_raw_hero_maximum(ops->ctx, record, &maximum))
        return false;
    *out = maximum;
    return true;
}

bool marvel_native_health_read_installed_maximum(void *provider, MarvelHeroIdentity actor,
                                                  int32_t *out)
{
    MarvelHealthStatIdentity installed = 0;
    return out && marvel_native_health_get_attached(provider, actor, &installed) &&
           marvel_native_health_read_maximum(provider, installed, out);
}

bool marvel_native_health_set_fixed_maximum(void *provider, MarvelHealthStatIdentity receiver,
                                             int32_t requested)
{
    const MarvelNativeHealthProvider *ops = provider;
    MarvelNativeHealthView view;
    if (!ops || !receiver || !ops->resolve_stat || !ops->resolve_fixed_hero_record ||
        !ops->write_raw_hero_maximum || !ops->read_raw_hero_hp ||
        !ops->read_fixed_minimum || !ops->read_raw_hero_maximum || !ops->write_raw_hero_hp ||
        !ops->read_current_stage || !ops->read_stage_is_prologue ||
        !ops->resolve_stat(ops->ctx, receiver, &view) ||
        view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat)
        return false;

    const MarvelHeroSlotRef fixed_slot = view.owner.fixed_slot;
    MarvelHeroIdentity maximum_record = 0;
    int32_t unchanged_hp;
    /* HeroInfo.MaxHP stores the supplied signed value unchanged. Only then
       do HP.get and HP.set run, acquiring the fixed roster record separately. */
    return ops->resolve_fixed_hero_record(ops->ctx, fixed_slot, &maximum_record) &&
           maximum_record && ops->write_raw_hero_maximum(ops->ctx, maximum_record, requested) &&
           fixed_hp_reader(ops, fixed_slot, &unchanged_hp) &&
           fixed_hp_writer(ops, fixed_slot, receiver, NULL, unchanged_hp);
}
