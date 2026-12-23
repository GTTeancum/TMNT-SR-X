#include "marvel_stage01_product_read_receipts.h"
#include <string.h>
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{ return a.data==b.data&&a.size==b.size&&a.data&&a.size; }
static bool row_matches(const MarvelStage01TypedActor *a,const MarvelProductActorJoin *j,const LvlObject *o)
{
    if(!a||a->is_texture||a->type!=j->source_type||a->field_count!=j->field_count||
       memcmp(a->common.id.identity,j->guid,16)||!memchr(o->name,0,sizeof o->name)||
       !marvel_cooked_string_equals(a->common.name,o->name)||o->pos[0]!=a->common.x||
       o->pos[1]!=a->common.y||o->pos[2]!=a->common.z||o->startActive!=(int)a->common.starts_active)return false;
    const MarvelCookedBytes r=a->common.reader_name;
    static const char prefix[]="ParisSerializer.",suffix[]="ReadWriter";
    const size_t n0=sizeof prefix-1,n1=sizeof suffix-1;
    const char *end=memchr(o->type,0,sizeof o->type);
    return end&&r.size>n0+n1&&r.data&&!memcmp(r.data,prefix,n0)&&!memcmp(r.data+r.size-n1,suffix,n1)&&
        (size_t)(end-o->type)==r.size-n0-n1&&!memcmp(o->type,r.data+n0,r.size-n0-n1);
}
bool marvel_stage01_read_product_metadata_receipts(const MarvelProductReadReceiptInput *in,
    const MarvelProductReadReceiptStorage *s,const MarvelProductReadReceiptOps *ops,MarvelProductReadReceipts *out)
{
    MarvelProductLevelView v;
    if(!in||!s||!ops||!out||!ops->ctx||!ops->read_basic_material||!ops->owns_basic_material||
       !in->actual_conversion_owner||!in->catalog||in->catalog->staged||
       !same(in->catalog->accepted_scene,in->scene)||
       !marvel_product_level_profile_parse(in->decoded,in->extent,&v)||
       !marvel_product_level_match_source_stamp(&v,MARVEL_PRODUCT_SOURCE_SCENE,in->scene.data,in->scene.size)||
       !marvel_product_level_match_source_stamp(&v,MARVEL_PRODUCT_SOURCE_PLAYFIELD,in->playfield.data,in->playfield.size)||
       !marvel_product_level_match_source_stamp(&v,MARVEL_PRODUCT_SOURCE_PRIORITIES,in->priorities.data,in->priorities.size)||
       !marvel_product_level_match_source_stamp(&v,MARVEL_PRODUCT_SOURCE_NATIVE_STAGE,in->native_stage.data,in->native_stage.size)||
       !s->rows||!s->joins||!s->basic_records||!s->basic_receipts||
       s->placed_capacity<v.header->objectCount||s->basic_capacity<v.header->basicAnimCount||
       s->placed_capacity>SCENE_MAX_OBJECTS||s->basic_capacity>SCENE_MAX_OBJECTS)return false;
    typedef struct Span {const void *p;size_t n;} Span;
    const Span writes[]={{out,sizeof *out},{s->rows,s->placed_capacity*sizeof *s->rows},
        {s->joins,s->placed_capacity*sizeof *s->joins},{s->basic_records,s->basic_capacity*sizeof *s->basic_records},
        {s->basic_receipts,s->basic_capacity*sizeof *s->basic_receipts}};
    const Span retains[]={{in,sizeof *in},{s,sizeof *s},{ops,sizeof *ops},{in->decoded,in->extent},
        {in->scene.data,in->scene.size},{in->playfield.data,in->playfield.size},
        {in->priorities.data,in->priorities.size},{in->native_stage.data,in->native_stage.size},
        {in->catalog,sizeof *in->catalog},{in->catalog->objects,in->catalog->object_count*sizeof in->catalog->objects[0]},
        {in->catalog->fields,in->catalog->field_count*sizeof in->catalog->fields[0]}};
    for(size_t i=0;i<sizeof writes/sizeof writes[0];++i){
        for(size_t k=0;k<i;++k)if(!marvel_level_stage_disjoint(writes[i].p,writes[i].n,writes[k].p,writes[k].n))return false;
        for(size_t k=0;k<sizeof retains/sizeof retains[0];++k)
            if(!marvel_level_stage_disjoint(writes[i].p,writes[i].n,retains[k].p,retains[k].n))return false;
    }
    const LvlObject *rows=(const LvlObject *)((const uint8_t*)in->decoded+v.header->objectsOffset);
    const LvlBasicAnim *basics=(const LvlBasicAnim *)((const uint8_t*)in->decoded+v.header->basicAnimsOffset);
    size_t basic_count=0;
    for(size_t i=0;i<v.header->objectCount;++i) {
        const MarvelProductActorJoin *j=v.joins+i;
        if(j->source_ordinal>=in->catalog->object_count||j->emitted_index!=i||
           !row_matches(in->catalog->objects+j->source_ordinal,j,rows+i))return false;
        MarvelStage01ActorJoin *dst=s->joins+i;
        *dst=(MarvelStage01ActorJoin){.source_ordinal=j->source_ordinal,.emitted_index=j->emitted_index,
            .packed_kind=(int32_t)j->packed_kind,.packed_data=j->packed_data,.native_kind=(ObjectKind)j->native_kind};
        memcpy(dst->source_guid.identity,j->guid,16);
        s->rows[i]=rows[i];
        if(rows[i].kind!=LVL_OBJ_BASICANIM)continue;
        if(rows[i].data!=(int32_t)basic_count||basic_count>=v.header->basicAnimCount)return false;
        MarvelStage01BasicMaterial material={0};LvlBasicAnim expected;MarvelStage01BasicReceipt proof;
        if(!ops->read_basic_material(ops->ctx,in,j->source_ordinal,basics+basic_count,&material)||
           !same(material.original_playfield,in->playfield)||!same(material.original_priorities,in->priorities)||
           !ops->owns_basic_material(ops->ctx,in,j->source_ordinal,&material)||
           !marvel_stage01_project_native_basic(in->catalog,j->source_ordinal,&material,&expected,&proof)||
           memcmp(&expected,basics+basic_count,sizeof expected)||
           !ops->owns_basic_material(ops->ctx,in,j->source_ordinal,&material))return false;
        proof.native_index=basic_count;proof.emitted_index=i;
        s->basic_records[basic_count]=* (basics+basic_count);s->basic_receipts[basic_count]=proof;++basic_count;
    }
    if(basic_count!=v.header->basicAnimCount)return false;
    const MarvelStage01PlacedWriter placed={.catalog=in->catalog,.conversion=in->actual_conversion_owner,
        .rows=s->rows,.joins=s->joins,.capacity=s->placed_capacity,.count=v.header->objectCount};
    const MarvelStage01BasicWriter bw={.catalog=in->catalog,.conversion=in->actual_conversion_owner,
        .records=s->basic_records,.receipts=s->basic_receipts,.capacity=s->basic_capacity,.count=basic_count};
    MarvelStage01NativeSections verification={0};
    if(!marvel_stage01_finish_native_basic(&bw,&placed,&verification))return false;
    *out=(MarvelProductReadReceipts){.profile=v,.placed=placed,.basics=bw};return true;
}
