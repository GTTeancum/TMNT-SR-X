#include "marvel_input_action_catalog.h"

static bool catalog_available(const MarvelInputActionCatalog *catalog)
{
    return catalog && (!catalog->set_count || catalog->sets) &&
           catalog->set_count <= SIZE_MAX/sizeof(*catalog->sets);
}

static bool set_available(const MarvelInputSetRow *set)
{
    return set->set.value && (!set->action_count || set->actions) &&
           set->action_count <= SIZE_MAX/sizeof(*set->actions);
}

bool marvel_input_catalog_find_action(const MarvelInputActionCatalog *catalog,
    MarvelInputNameObject id, MarvelInputNameEqual equal, void *ctx,
    MarvelInputActionObject *out)
{
    if (!catalog_available(catalog) || !out)
        return false;
    for (size_t i=0; i<catalog->set_count; ++i) {
        const MarvelInputSetRow *set=&catalog->sets[i];
        if (!set_available(set))
            return false;
        for (size_t j=0; j<set->action_count; ++j) {
            const MarvelInputActionRow *row=&set->actions[j];
            bool match;
            if (!row->action.value || !equal || !equal(ctx, row->live_name, id, &match))
                return false;
            if (match) {
                *out=row->action;
                return true;
            }
        }
    }
    *out=(MarvelInputActionObject){0};
    return true;
}

bool marvel_input_catalog_find_action_owner(const MarvelInputActionCatalog *catalog,
    MarvelInputActionObject action, MarvelInputSetObject *out)
{
    if (!catalog_available(catalog) || !out)
        return false;
    for (size_t i=0; i<catalog->set_count; ++i) {
        const MarvelInputSetRow *set=&catalog->sets[i];
        if (!set_available(set))
            return false;
        for (size_t j=0; j<set->action_count; ++j) {
            const MarvelInputActionObject candidate=set->actions[j].action;
            if (!candidate.value)
                return false;
            if (candidate.value==action.value) {
                *out=set->set;
                return true;
            }
        }
    }
    *out=(MarvelInputSetObject){0};
    return true;
}

bool marvel_input_catalog_find_direction(const MarvelInputActionCatalog *catalog,
    MarvelInputNameObject id, MarvelInputFindDirectionInSet find, void *ctx,
    MarvelInputDirectionObject *out)
{
    if (!catalog_available(catalog) || !out)
        return false;
    for (size_t i=0; i<catalog->set_count; ++i) {
        const MarvelInputSetObject set=catalog->sets[i].set;
        MarvelInputDirectionObject found;
        if (!set.value || !find || !find(ctx,set,id,&found))
            return false;
        if (found.value) {
            *out=found;
            return true;
        }
    }
    *out=(MarvelInputDirectionObject){0};
    return true;
}
