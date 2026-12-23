#include "marvel_stage01_native_pool_registry.h"
#include <string.h>

static bool valid_registry(const MarvelStage01NativePoolRegistry *r)
{
    return r && r->proof && r->templates && r->bodies &&
        r->template_capacity && r->body_capacity &&
        r->template_capacity<=SIZE_MAX/sizeof *r->templates &&
        r->body_capacity<=SIZE_MAX/sizeof *r->bodies;
}
static bool same_key(MarvelCookedBytes a, MarvelCookedBytes b)
{
    return a.data && b.data && a.size && a.size==b.size &&
           !memcmp(a.data,b.data,a.size);
}
static bool valid_template(const MarvelStage01PoolTemplateRow *t)
{
    return t && t->template_id && t->template_lease && t->typed_input &&
        t->actor_template_key.data && t->actor_template_key.size;
}
static bool same_template(const MarvelStage01PoolTemplateRow *a,
                          const MarvelStage01PoolTemplateRow *b)
{
    return valid_template(a) && valid_template(b) && a->template_id==b->template_id &&
        a->template_lease==b->template_lease && a->typed_input==b->typed_input &&
        a->actor_template_key.data==b->actor_template_key.data &&
        a->actor_template_key.size==b->actor_template_key.size &&
        a->native_pool==b->native_pool;
}
static bool source_template_matches(const MarvelStage01NativePoolRegistry *r,
                                     const MarvelStage01PoolTemplateRow *row)
{
    const MarvelStage01NativePoolProofOps *p=r->proof;
    const ScenePool *actual=NULL;
    return valid_template(row) && p->owns_template_input && p->read_original_pool &&
        p->owns_template_input(p->ctx,row) &&
        !memchr(row->actor_template_key.data,0,row->actor_template_key.size) &&
        p->read_original_pool(p->ctx,row->template_id,&actual) && actual==row->native_pool;
}

/* Reject duplicate rows instead of using first matching ambiguous record. */
static bool find_template(MarvelStage01NativePoolRegistry *r, MarvelSceneIdentity id,
    MarvelStage01PoolTemplateRow **out, MarvelStage01PoolTemplateRow **open)
{
    if (!valid_registry(r) || !id || !out || !open) return false;
    MarvelStage01PoolTemplateRow *row=NULL,*empty=NULL;
    for (size_t i=0;i<r->template_capacity;++i) {
        MarvelStage01PoolTemplateRow *t=r->templates+i;
        if (!t->template_id) { if (!empty) empty=t; continue; }
        if (t->template_id==id) {
            if (row) return false;
            row=t;
        }
    }
    *out=row; *open=empty; return true;
}
static bool find_body(MarvelStage01NativePoolRegistry *r, const Player *body,
    MarvelStage01PoolBodyRow **out, MarvelStage01PoolBodyRow **open)
{
    if (!valid_registry(r) || !body || !out || !open) return false;
    MarvelStage01PoolBodyRow *row=NULL,*empty=NULL;
    for (size_t i=0;i<r->body_capacity;++i) {
        MarvelStage01PoolBodyRow *b=r->bodies+i;
        if (!b->body) { if (!empty) empty=b; continue; }
        if (b->body==body) {
            if (row) return false;
            row=b;
        }
    }
    *out=row; *open=empty; return true;
}
static bool pool_member(const ScenePool *p, const Player *body)
{
    if (!p || !body || p->count<0 || (p->count && !p->objects)) return false;
    unsigned count=0;
    /* Player/Character/SceneObject share the same initial native address.
     * Caller authenticates allocation lifetime first. */
    const SceneObject *o=&body->c.obj;
    for (int i=0;i<p->count;++i) if (p->objects[i]==o) ++count;
    return count==1;
}

static bool current_template(MarvelStage01NativePoolRegistry *, MarvelSceneIdentity,
                             MarvelStage01PoolTemplateRow *);

bool marvel_stage01_native_pool_publish_template(MarvelStage01NativePoolRegistry *r,
    const MarvelStage01PoolTemplateRow *source)
{
    MarvelStage01PoolTemplateRow *row,*open;
    if (!valid_registry(r) || !valid_template(source)) return false;
    const MarvelStage01PoolTemplateRow captured=*source;
    if (!source_template_matches(r,&captured) ||
        !find_template(r,captured.template_id,&row,&open))
        return false;
    if (row) {
        if (row->template_lease!=captured.template_lease ||
            row->typed_input!=captured.typed_input ||
            row->actor_template_key.data!=captured.actor_template_key.data ||
            row->actor_template_key.size!=captured.actor_template_key.size)
            return false; // old allocation/lease must be retired first
        row->native_pool=captured.native_pool; // exact owner-confirmed growth
        return true;
    }
    if (!open) return false;
    for (size_t i=0;i<r->template_capacity;++i) {
        const MarvelSceneIdentity id=r->templates[i].template_id;
        if (!id) continue;
        MarvelStage01PoolTemplateRow other;
        if (!current_template(r,id,&other) ||
            same_key(other.actor_template_key,captured.actor_template_key))
            return false;
    }
    /* Recheck target and empty row after other owner visits. */
    if (!source_template_matches(r,&captured) ||
        !find_template(r,captured.template_id,&row,&open) || row || !open)
        return false;
    *open=captured;
    return true;
}

static bool current_template(MarvelStage01NativePoolRegistry *r, MarvelSceneIdentity id,
                             MarvelStage01PoolTemplateRow *out)
{
    MarvelStage01PoolTemplateRow *row,*open;
    if (!out || !find_template(r,id,&row,&open) || !row) return false;
    const MarvelStage01PoolTemplateRow captured=*row;
    if (!source_template_matches(r,&captured) ||
        !find_template(r,id,&row,&open) || !row || !same_template(row,&captured))
        return false;
    *out=captured; return true;
}

static bool native_allocation_live(const MarvelStage01NativePoolRegistry *r,
    const MarvelStage01PoolTemplateRow *t, const Player *body, uint64_t generation)
{
    const MarvelStage01NativePoolProofOps *p=r->proof;
    uint64_t live=0;
    return generation && body && t->native_pool && p->read_native_allocation_generation &&
        p->owns_materialized_body &&
        p->read_native_allocation_generation(p->ctx,body,&live) && live==generation &&
        p->owns_materialized_body(p->ctx,t,body,generation) &&
        source_template_matches(r,t) &&
        p->read_native_allocation_generation(p->ctx,body,&live) && live==generation &&
        pool_member(t->native_pool,body) && body->c.obj.kind==OBJ_PLAYER &&
        body->c.obj.pooled && body->c.obj.initialized;
}
static bool read_disposed_time(const MarvelStage01NativePoolRegistry *r,
    const MarvelStage01PoolTemplateRow *t,const Player *body,uint64_t generation,int64_t *out)
{
    const MarvelStage01NativePoolProofOps *p=r->proof;
    int64_t time;
    if (!out || !native_allocation_live(r,t,body,generation) ||
        !body->c.obj.disposed || body->c.obj.active || !p->read_original_disposed_time ||
        !p->read_original_disposed_time(p->ctx,body,&time) ||
        !native_allocation_live(r,t,body,generation) ||
        !body->c.obj.disposed || body->c.obj.active)
        return false;
    *out=time;
    return true;
}

bool marvel_stage01_native_pool_publish_body(MarvelStage01NativePoolRegistry *r,
    MarvelSceneIdentity template_id,const Player *body,uint64_t generation)
{
    MarvelStage01PoolTemplateRow t,now;
    MarvelStage01PoolBodyRow *row,*open;
    int64_t disposed_time;
    if (!current_template(r,template_id,&t) ||
        !find_body(r,body,&row,&open) || row || !open ||
        !read_disposed_time(r,&t,body,generation,&disposed_time) ||
        !current_template(r,template_id,&now) || !same_template(&t,&now) ||
        !find_body(r,body,&row,&open) || row || !open)
        return false;
    *open=(MarvelStage01PoolBodyRow){body,generation,t.template_id,t.template_lease,
        t.typed_input,disposed_time};
    return true;
}

static bool body_row_matches(const MarvelStage01PoolBodyRow *a,
                             const MarvelStage01PoolBodyRow *b)
{
    return a && b && a->body && a->body==b->body &&
        a->allocation_generation==b->allocation_generation &&
        a->template_id==b->template_id && a->template_lease==b->template_lease &&
        a->typed_input==b->typed_input && a->disposed_time==b->disposed_time;
}
static bool body_template_matches(const MarvelStage01PoolBodyRow *b,
                                  const MarvelStage01PoolTemplateRow *t)
{
    return b->template_id==t->template_id && b->template_lease==t->template_lease &&
        b->typed_input==t->typed_input;
}
static bool current_body(MarvelStage01NativePoolRegistry *r,const Player *body,
    MarvelStage01PoolBodyRow *out,MarvelStage01PoolTemplateRow *template_out)
{
    MarvelStage01PoolBodyRow *row,*open;
    MarvelStage01PoolTemplateRow t,now;
    if (!out || !template_out || !find_body(r,body,&row,&open) || !row)
        return false;
    const MarvelStage01PoolBodyRow captured=*row;
    if (!current_template(r,captured.template_id,&t) ||
        !body_template_matches(&captured,&t) ||
        !native_allocation_live(r,&t,body,captured.allocation_generation) ||
        !current_template(r,captured.template_id,&now) || !same_template(&t,&now) ||
        !find_body(r,body,&row,&open) || !body_row_matches(row,&captured))
        return false;
    *out=captured; *template_out=t; return true;
}

bool marvel_stage01_native_pool_note_disposed(MarvelStage01NativePoolRegistry *r,
    const Player *body,uint64_t generation)
{
    MarvelStage01PoolBodyRow b,*row,*open;
    MarvelStage01PoolTemplateRow t,now;
    int64_t time;
    if (!current_body(r,body,&b,&t) || b.allocation_generation!=generation ||
        !read_disposed_time(r,&t,body,generation,&time) ||
        !current_template(r,t.template_id,&now) || !same_template(&t,&now) ||
        !find_body(r,body,&row,&open) || !body_row_matches(row,&b))
        return false;
    row->disposed_time=time; // exact source value even if it decreases
    return true;
}

bool marvel_stage01_native_pool_retire_body(MarvelStage01NativePoolRegistry *r,
    const Player *body,uint64_t generation)
{
    MarvelStage01PoolBodyRow *row,*open;
    if (!generation || !find_body(r,body,&row,&open) || !row ||
        row->allocation_generation!=generation)
        return false;
    *row=(MarvelStage01PoolBodyRow){0};
    return true;
}
bool marvel_stage01_native_pool_retire_template(MarvelStage01NativePoolRegistry *r,
    MarvelSceneIdentity template_id, MarvelSceneIdentity lease)
{
    MarvelStage01PoolTemplateRow *row,*open;
    if (!lease || !find_template(r,template_id,&row,&open) || !row ||
        row->template_lease!=lease)
        return false;
    for (size_t i=0;i<r->body_capacity;++i)
        if (r->bodies[i].body && r->bodies[i].template_id==template_id)
            return false;
    *row=(MarvelStage01PoolTemplateRow){0};
    return true;
}

bool marvel_stage01_native_pool_view(void *ctx, MarvelSceneIdentity id,
                                    MarvelStage01PlacementPool *out)
{
    MarvelStage01NativePoolRegistry *r=ctx;
    MarvelStage01PoolTemplateRow t;
    if (!out || !current_template(r,id,&t)) return false;
    *out=(MarvelStage01PlacementPool){t.template_id,t.native_pool,t.template_lease};
    return true;
}
bool marvel_stage01_native_pool_owns_body(void *ctx,
    const MarvelStage01PlacementPool *pool,const Player *body)
{
    MarvelStage01NativePoolRegistry *r=ctx;
    MarvelStage01PoolTemplateRow t;
    MarvelStage01PoolBodyRow b;
    return pool && current_body(r,body,&b,&t) && pool->template_id==t.template_id &&
        pool->template_lease==t.template_lease && pool->native_pool==t.native_pool &&
        body->c.obj.disposed && !body->c.obj.active;
}
bool marvel_stage01_native_pool_disposed_time(void *ctx,const Player *body,int64_t *out)
{
    MarvelStage01NativePoolRegistry *r=ctx;
    MarvelStage01PoolTemplateRow t,now;
    MarvelStage01PoolBodyRow b,*row,*open;
    int64_t actual;
    if (!out || !current_body(r,body,&b,&t) ||
        !read_disposed_time(r,&t,body,b.allocation_generation,&actual) ||
        actual!=b.disposed_time ||
        !current_template(r,t.template_id,&now) || !same_template(&t,&now) ||
        !find_body(r,body,&row,&open) || !body_row_matches(row,&b))
        return false;
    *out=actual;
    return true;
}
bool marvel_stage01_native_pool_resolve_selected_template(void *ctx,MarvelSceneIdentity character,
    MarvelCookedBytes key,bool beyond,MarvelSceneIdentity *out)
{
    MarvelStage01NativePoolRegistry *r=ctx;
    if (!out || !valid_registry(r) || !r->proof->owns_selected_template_key ||
        (beyond?character!=0:character==0) || !key.data || !key.size)
        return false;
    MarvelSceneIdentity found=0;
    for (size_t i=0;i<r->template_capacity;++i) {
        const MarvelSceneIdentity id=r->templates[i].template_id;
        if (!id) continue;
        MarvelStage01PoolTemplateRow candidate;
        if (!current_template(r,id,&candidate)) return false;
        if (same_key(candidate.actor_template_key,key)) {
            if (found) return false;
            found=candidate.template_id;
        }
    }
    MarvelStage01PoolTemplateRow t,now;
    if (!found || !current_template(r,found,&t) ||
        !r->proof->owns_selected_template_key(r->proof->ctx,character,key,beyond,&t) ||
        !current_template(r,found,&now) || !same_template(&t,&now))
        return false;
    *out=found;
    return true;
}
