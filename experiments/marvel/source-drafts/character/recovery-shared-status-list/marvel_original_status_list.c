#include "marvel_original_status_list.h"
#include <stddef.h>
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
static bool qual(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, MarvelStatusListMethod m) {
    return o && l && o->qualify && o->qualify(c,l,m);
}
static bool count(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, int32_t *n) {
    return o->count && o->count(c,l,n) && *n>=0;
}
static bool item(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, int32_t i, MarvelOriginalStatusRow **r) {
    return o->item && o->item(c,l,i,r) && *r;
}
static bool type(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusRow *r, int32_t *t) {
    return o->virtual_type && o->virtual_type(c,r,t);
}
static bool find(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, int32_t target, MarvelOriginalStatusRow **out) {
    int32_t i=0,n,t; MarvelOriginalStatusRow *r;
    for (;;) {
        if (!count(o,c,l,&n)) return false;
        if (i>=n) { *out=NULL; return true; }
        if (!item(o,c,l,i,&r) || !type(o,c,r,&t)) return false;
        if (t==target) { *out=r; return true; }
        ++i;
    }
}
static bool remove_type(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, int32_t target, bool *out) {
    MarvelOriginalStatusRow *r; MarvelOriginalStatusOwner *owner; bool removed;
    if (!find(o,c,l,target,&r)) return false;
    if (!r) { *out=false; return true; }
    if (!o->owner || !o->owner(c,l,&owner) || !owner) return false;
    if (!o->virtual_on_ended || !o->virtual_on_ended(c,owner,r)) return false;
    if (!o->remove || !o->remove(c,l,r,&removed)) return false;
    *out=removed; return true;
}
MarvelStatusListResult marvel_original_status_list_reset(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l) {
    if (!qual(o,c,l,MARVEL_STATUS_LIST_RESET)) return NS;
    return o->clear_storage && o->clear_storage(c,l)?DONE:INC;
}
MarvelStatusListResult marvel_original_status_list_find(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, int32_t t, MarvelOriginalStatusRow **out) {
    MarvelOriginalStatusRow *r;
    if (!out || !qual(o,c,l,MARVEL_STATUS_LIST_FIND)) return NS;
    if (!find(o,c,l,t,&r)) return INC;
    *out=r; return DONE;
}
MarvelStatusListResult marvel_original_status_list_has(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, int32_t t, bool *out) {
    MarvelOriginalStatusRow *r;
    if (!out || !qual(o,c,l,MARVEL_STATUS_LIST_HAS)) return NS;
    if (!find(o,c,l,t,&r)) return INC;
    *out=r!=NULL; return DONE;
}
MarvelStatusListResult marvel_original_status_list_remove(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, int32_t t, bool *out) {
    bool removed;
    if (!out || !qual(o,c,l,MARVEL_STATUS_LIST_REMOVE)) return NS;
    if (!remove_type(o,c,l,t,&removed)) return INC;
    *out=removed; return DONE;
}
MarvelStatusListResult marvel_original_status_list_clear(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, const MarvelOriginalStatusExclusions *ex) {
    int32_t n,i,t; MarvelOriginalStatusRow *r; bool keep,ignored;
    if (!qual(o,c,l,MARVEL_STATUS_LIST_CLEAR)) return NS;
    if (!count(o,c,l,&n)) return INC;
    for (i=n-1;i>=0;--i) {
        if (!item(o,c,l,i,&r)) return INC;
        keep=false;
        if (ex) {
            if (!type(o,c,r,&t) || !o->contains || !o->contains(c,ex,t,&keep)) return INC;
        }
        if (!keep) {
            if (!type(o,c,r,&t) || !remove_type(o,c,l,t,&ignored)) return INC;
        }
    }
    return DONE;
}
MarvelStatusListResult marvel_original_status_list_tick(const MarvelStatusListOps *o, void *c, MarvelOriginalStatusList *l, float dt) {
    int32_t n,i; MarvelOriginalStatusRow *r;
    if (!qual(o,c,l,MARVEL_STATUS_LIST_TICK)) return NS;
    if (!count(o,c,l,&n)) return INC;
    for (i=n-1;i>=0;--i) {
        if (!count(o,c,l,&n)) return INC;
        if (i>=n) continue;
        if (!item(o,c,l,i,&r) || !o->virtual_tick || !o->virtual_tick(c,r,dt)) return INC;
    }
    return DONE;
}
