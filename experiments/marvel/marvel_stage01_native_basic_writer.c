#include "marvel_stage01_native_basic_writer.h"
#include <limits.h>
#include <math.h>
#include <string.h>
static const char *basic_owner="BasicAnimatedGameObject",*shadow_owner="BasicShadowAnimatedGameObject";
static const MarvelCookedRoleField *field(const MarvelStage01TypedCatalog *c,
    const MarvelStage01TypedActor *a,const char *owner,const char *name,MarvelCookedRoleValueKind k,size_t width)
{
    const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(c,a,owner,name);
    return f&&f->kind==k&&f->width==width?f:NULL;
}
static bool fixed_text(char *out,size_t cap,MarvelCookedBytes source)
{
    if(!source.data||source.size>=cap||memchr(source.data,0,source.size))return false;
    memcpy(out,source.data,source.size);return true;
}
static bool native_key(char out[96],MarvelCookedBytes source,const char *actual)
{
    if(!source.data||source.size<11||source.size>86||!actual||
       memcmp(source.data,"Animations\\",11)||memchr(source.data,0,source.size))return false;
    memcpy(out,"anim/",5);
    for(size_t i=0;i<source.size;++i)out[5+i]=source.data[i]=='\\'?'/':(char)source.data[i];
    memcpy(out+5+source.size,".anm",5);
    return !strcmp(out,actual);
}
static bool exact_native_clip(const AnimSet *s,MarvelCookedBytes source,int *clip)
{
    if(!s||!s->blob||!s->hdr||!s->anims||!s->strings||!s->hdr->variantCount||!s->hdr->animCount)
        return false;
    if(!source.size){*clip=0;return true;} /* original fresh CLR current ID=0 */
    int found=-1;
    for(size_t i=0;i<s->hdr->animCount;++i) {
        uint32_t off=s->anims[i].name;
        if(off>=s->hdr->stringBytes)return false;
        const char *n=s->strings+off,*e=memchr(n,0,s->hdr->stringBytes-off);
        if(!e)return false;
        if((size_t)(e-n)==source.size&&!memcmp(n,source.data,source.size)) {
            if(found>=0)return false;
            found=(int)i;
        }
    }
    if(found<0)return false;
    *clip=found;return true;
}
static bool tile(void *ctx,size_t i,const MarvelCookedTileLayer *l)
{ (void)ctx;(void)i;(void)l;return true; }
static bool objects(void *ctx,size_t i,MarvelCookedBytes desc,bool hidden)
{ (void)ctx;(void)i;(void)desc;(void)hidden;return true; }
static bool flat_source(const MarvelStage01BasicMaterial *m,const MarvelStage01TypedActor *a)
{
    if(!m->original_playfield.data||!m->original_priorities.data||
       !marvel_cooked_string_equals(a->common.render_priority,"BG/Overlay02"))return false;
    MarvelCookedPlayfield raw;
    const MarvelCookedPlayfieldOps ops={.tile_layer=tile,.game_object_layer=objects};
    if(!marvel_cooked_playfield_read(m->original_playfield,&ops,&raw)||!raw.is_3d||raw.version!=3)return false;
    MarvelCookedReader r={m->original_priorities,0};
    MarvelCookedBytes label,description,name;int32_t count;
    if(!marvel_cooked_string(&r,&label)||!marvel_cooked_string_equals(label,"ParisSerializer.RenderPriorityListReadWriter")||
       !marvel_cooked_i32(&r,&count)||count!=26)return false;
    bool exact=false;
    for(int32_t i=0;i<count;++i) {
        bool bg=false;
        if(!marvel_cooked_string(&r,&label)||!marvel_cooked_string_equals(label,"ParisSerializer.RenderPriorityInfoReadWriter")||
           !marvel_cooked_string(&r,&description)||!marvel_cooked_flag(&r,&bg)||!marvel_cooked_string(&r,&name))return false;
        if(marvel_cooked_string_equals(name,"BG/Overlay02")) {
            if(exact||!bg||i!=15)return false;
            exact=true;
        }
    }
    return exact&&r.at==r.bytes.size;
}
bool marvel_stage01_project_native_basic(const MarvelStage01TypedCatalog *c,size_t ord,
    const MarvelStage01BasicMaterial *m,LvlBasicAnim *output,MarvelStage01BasicReceipt *result)
{
    if(!c||c->staged||!c->objects||!c->fields||!c->accepted_scene.data||ord>=c->object_count||
       !m||m->source_ordinal!=ord||!output||!result||!m->set)return false;
    const MarvelStage01TypedActor *a=c->objects+ord;
    bool shadow=a->type==MARVEL_COOKED_STAGE_BASIC_SHADOW;
    if(a->is_texture||(!shadow&&a->type!=MARVEL_COOKED_STAGE_BASIC_ANIMATED)||
       a->field_count!=(shadow?19u:15u)||!marvel_cooked_string_equals(a->common.reader_name,
           shadow?"ParisSerializer.BasicShadowAnimatedGameObjectReadWriter":"ParisSerializer.BasicAnimatedGameObjectReadWriter"))
        return false;
    LvlBasicAnim r={0};
    MarvelStage01BasicReceipt proof={.source_ordinal=ord,.guid=a->common.id,.material=*m,.palette_row=-1};
#define F(VAR,NAME,TYPE,N) const MarvelCookedRoleField *VAR=field(c,a,basic_owner,NAME,TYPE,N); if(!VAR)return false
    F(animation,"Animation",MARVEL_ROLE_STRING,1);
    F(color,"AnimationColor",MARVEL_ROLE_RGBA,4);
    F(set,"AnimationSet",MARVEL_ROLE_STRING,1);
    F(texture,"AnimationTexture",MARVEL_ROLE_STRING,1);
    F(orientation,"AnimatorOrientation",MARVEL_ROLE_I32,1);
    F(flip,"HorizontalFlip",MARVEL_ROLE_BOOL,1);
    F(frame,"InitialFrame",MARVEL_ROLE_I32,1);
    F(parallax,"ParallaxSpeed",MARVEL_ROLE_F32,2);
    F(rotation,"Rotation",MARVEL_ROLE_F32,1);
    F(palette,"ShaderPaletteIndex",MARVEL_ROLE_I32,1);
    F(visible,"StartVisible",MARVEL_ROLE_BOOL,1);
    F(translucent,"Translucent",MARVEL_ROLE_BOOL,1);
    F(triggered,"TriggeredColor",MARVEL_ROLE_RGBA,4);
    F(random,"UseRandomFrame",MARVEL_ROLE_BOOL,1);
    F(vflip,"VerticalFlip",MARVEL_ROLE_BOOL,1);
#undef F
    if(!fixed_text(r.currentAnimation,sizeof r.currentAnimation,animation->value.text[0])||
       !native_key(r.animSet,set->value.text[0],m->canonical_native_key)||texture->value.text[0].size||
       (orientation->value.intv[0]!=0&&(orientation->value.intv[0]!=1||shadow||!flat_source(m,a)))||
       vflip->value.flag||translucent->value.flag||
       parallax->value.floatv[0]||parallax->value.floatv[1]||rotation->value.floatv[0]||
       frame->value.intv[0]<0||palette->value.intv[0]<0||
       !exact_native_clip(m->set,animation->value.text[0],&proof.clip))return false;
    if((uint32_t)frame->value.intv[0]>=m->set->anims[proof.clip].frameCount)return false;
    if(m->set->hdr->paletteRows) {
        if((uint32_t)palette->value.intv[0]>=m->set->hdr->paletteRows)return false;
        proof.palette_row=palette->value.intv[0];
    }
    proof.orientation=orientation->value.intv[0];
    proof.fresh_required=!animation->value.text[0].size;
    r.initialFrame=frame->value.intv[0];r.useRandomFrame=random->value.flag;r.startVisible=visible->value.flag;
    r.horizontalFlip=flip->value.flag;r.shaderPaletteIndex=palette->value.intv[0];
    r.decorPos[0]=a->common.x;r.decorPos[1]=a->common.y;r.decorPos[2]=a->common.z;
    memcpy(r.animationColor,color->value.rgba,4);memcpy(r.triggeredColor,triggered->value.rgba,4);
    if(shadow) {
#define S(VAR,NAME,TYPE,N) const MarvelCookedRoleField *VAR=field(c,a,shadow_owner,NAME,TYPE,N); if(!VAR)return false
        S(blob,"BlobAnimation",MARVEL_ROLE_STRING,1);S(zone,"ShadowDetectionZone",MARVEL_ROLE_I32,4);
        S(enabled,"ShadowEnabled",MARVEL_ROLE_BOOL,1);S(floor,"ShadowFloorHeightOverride",MARVEL_ROLE_F32,1);
#undef S
        if((enabled->value.flag&&!blob->value.text[0].size)||!isfinite(floor->value.floatv[0]))return false;
        proof.blob_animation=blob->value.text[0];
        r.hasShadow=enabled->value.flag;
        r.shadowDetectionZone=(Rect){zone->value.intv[0],zone->value.intv[1],zone->value.intv[2],zone->value.intv[3]};
        r.shadowFloorHeightOverride=floor->value.floatv[0];
    }
    *output=r;*result=proof;return true;
}
static bool qualifies(void *ctx,uint64_t tx,const MarvelStage01TypedActor *a,const MarvelStage01PlacedRoleEmission *role)
{
    const MarvelStage01BasicWriter *w=ctx;
    if(!w||w->conversion!=tx||w->count>=w->capacity)return false;
    const MarvelStage01BasicReceipt *p=w->receipts+w->count;
    LvlBasicAnim expected;MarvelStage01BasicReceipt check;
    return a==w->catalog->objects+p->source_ordinal&&role&&role->packed_kind==LVL_OBJ_BASICANIM&&
        role->packed_data==(int32_t)w->count&&role->native_kind==OBJ_BASICANIM&&
        !strcmp(role->carrier_type,a->type==MARVEL_COOKED_STAGE_BASIC_SHADOW?"BasicShadowAnimatedGameObject":"BasicAnimatedGameObject")&&
        !role->flags&&!role->box.x&&!role->box.y&&!role->box.w&&!role->box.h&&
        marvel_stage01_project_native_basic(w->catalog,p->source_ordinal,&p->material,&expected,&check)&&
        !memcmp(&expected,w->records+w->count,sizeof expected);
}
bool marvel_stage01_emit_native_basic(MarvelStage01BasicWriter *w,MarvelStage01PlacedWriter *p,
    size_t ord,const MarvelStage01BasicMaterial *material)
{
    if(!w)return false;
    if(w->failed||!p||w->catalog!=p->catalog||w->conversion!=p->conversion||!w->conversion||
       !w->records||!w->receipts||w->count>=w->capacity||w->capacity>INT32_MAX||
       !marvel_stage01_project_native_basic(w->catalog,ord,material,w->records+w->count,w->receipts+w->count))
        goto fail;
    MarvelStage01BasicReceipt *proof=w->receipts+w->count;
    proof->native_index=w->count;proof->emitted_index=p->count;
    const MarvelStage01PlacedRoleEmission role={.carrier_type=w->catalog->objects[ord].type==MARVEL_COOKED_STAGE_BASIC_SHADOW?
        "BasicShadowAnimatedGameObject":"BasicAnimatedGameObject",.packed_kind=LVL_OBJ_BASICANIM,.packed_data=(int32_t)w->count,
        .native_kind=OBJ_BASICANIM};
    if(!marvel_stage01_emit_placed_row(p,ord,&role,qualifies,w))goto fail;
    ++w->count;return true;
fail:
    w->failed=true;return false;
}
bool marvel_stage01_finish_native_basic(const MarvelStage01BasicWriter *w,
    const MarvelStage01PlacedWriter *p,MarvelStage01NativeSections *out)
{
    if(!w||!p||!out||w->failed||p->failed||!w->catalog||w->catalog!=p->catalog||
       !w->conversion||w->conversion!=p->conversion||w->count>w->capacity||out->basic_anims.complete)
        return false;
    size_t n=0;
    for(size_t i=0;i<w->catalog->object_count;++i) {
        const MarvelStage01TypedActor *a=w->catalog->objects+i;
        if(a->is_texture||(a->type!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&a->type!=MARVEL_COOKED_STAGE_BASIC_SHADOW))continue;
        if(n>=w->count)return false;
        const MarvelStage01BasicReceipt *r=w->receipts+n;
        if(r->source_ordinal!=i||r->native_index!=n||r->emitted_index>=p->count)return false;
        const MarvelStage01ActorJoin *j=p->joins+r->emitted_index;
        const LvlObject *row=p->rows+r->emitted_index;
        LvlBasicAnim b;MarvelStage01BasicReceipt actual;
        if(j->source_ordinal!=i||j->emitted_index!=r->emitted_index||j->native_kind!=OBJ_BASICANIM||
           row->kind!=LVL_OBJ_BASICANIM||row->data!=(int32_t)n||
           memcmp(j->source_guid.identity,a->common.id.identity,sizeof a->common.id.identity)||
           !marvel_stage01_project_native_basic(w->catalog,i,&r->material,&b,&actual)||
           memcmp(&b,w->records+n,sizeof b))return false;
        ++n;
    }
    if(n!=w->count||!n)return false;
    out->basic_anims=(MarvelStage01LevelSection){w->records,n*sizeof w->records[0],n,w->conversion,true};
    return true;
}
