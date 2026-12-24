#include "marvel_stage01_body_native_resources.h"

#include <stdint.h>
#include <string.h>

static bool bytes_equal(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));
}
static bool span(const AnimSet *s,size_t extent,const void *p,size_t count,size_t width)
{
    if(!p||!s->blob||(width&&count>SIZE_MAX/width))return false;
    uintptr_t base=(uintptr_t)s->blob,q=(uintptr_t)p;
    if(q<base||q-base>extent)return false;
    return count*width<=extent-(size_t)(q-base);
}
static bool string_offset(const AnimSet *s,uint32_t off)
{
    return off<s->hdr->stringBytes&&memchr(s->strings+off,0,s->hdr->stringBytes-off)!=NULL;
}
static bool anim_structure(const AnimSet *s,size_t n,bool metadata)
{
    if(!s||!s->blob||s->hdr!=(const TanmHeader*)s->blob||
       !span(s,n,s->hdr,1,sizeof(*s->hdr)))return false;
    const TanmHeader *h=s->hdr;
    bool accepted_version=h->version==TANM_VERSION;
#if defined(TANM_MARVEL_VERSION)
    if(h->version==TANM_MARVEL_VERSION) {
        accepted_version=span(s,n,s->marvelClipMeta,h->animCount,sizeof(*s->marvelClipMeta))&&
            (!h->msgCount||span(s,n,s->marvelMsgMeta,h->msgCount,sizeof(*s->marvelMsgMeta)));
    }
#endif
    if(h->magic!=TANM_MAGIC||!accepted_version||
       !h->sheetCount||!h->variantCount||!h->animCount||!h->frameCount||!h->stringBytes||
       !s->sheets||!!s->sheetState!=!!s->sheetUsed||(metadata&&!s->sheetState)||
       !span(s,n,s->sheetNames,h->sheetCount,sizeof(*s->sheetNames))||
       !span(s,n,s->anims,h->animCount,sizeof(*s->anims))||
       !span(s,n,s->frames,h->frameCount,sizeof(*s->frames))||
       (h->pieceCount&&!span(s,n,s->pieces,h->pieceCount,sizeof(*s->pieces)))||
       (h->boxCount&&!span(s,n,s->boxes,h->boxCount,sizeof(*s->boxes)))||
       (h->anchorCount&&!span(s,n,s->anchors,h->anchorCount,sizeof(*s->anchors)))||
       (h->msgCount&&!span(s,n,s->msgs,h->msgCount,sizeof(*s->msgs)))||
       !span(s,n,s->strings,h->stringBytes,1)||
       (size_t)h->variantCount>SIZE_MAX/h->frameCount||
       !span(s,n,s->frameImages,(size_t)h->variantCount*h->frameCount,sizeof(*s->frameImages)))
       return false;
    if(h->paletteGroups){
        size_t rows=h->paletteRows?h->paletteRows:1u;
        if(rows>SIZE_MAX/h->paletteGroups||
           !span(s,n,s->palettes,rows*h->paletteGroups,1024)||
           !span(s,n,s->sheetGroups,h->sheetCount,1))return false;
    } else if(h->paletteRows||s->palettes||s->sheetGroups)return false;
    for(size_t i=0;i<h->sheetCount;++i) {
        /* The external real allocation/physical-material proof also
         * verifies backing/generation; sheetState alone can be stale. */
        if((s->sheetState&&(metadata?s->sheetState[i]>1:s->sheetState[i]!=1))||!string_offset(s,s->sheetNames[i])||
           (h->paletteGroups&&s->sheetGroups[i]!=TANM_DIRECT&&
            s->sheetGroups[i]>=h->paletteGroups))return false;
    }
    for(size_t i=0;i<h->animCount;++i) {
        const TanmAnim *a=&s->anims[i];
        if(!string_offset(s,a->name)||!a->frameCount||a->firstFrame>=h->frameCount||
           a->frameCount>h->frameCount-a->firstFrame)return false;
    }
    for(size_t i=0;i<h->frameCount;++i) {
        const TanmFrame *f=&s->frames[i];
        if(f->boxFirst>h->boxCount||(size_t)f->attackCount+f->vulnCount>h->boxCount-f->boxFirst||
           f->anchorFirst>h->anchorCount||f->anchorCount>h->anchorCount-f->anchorFirst||
           f->msgFirst>h->msgCount||f->msgCount>h->msgCount-f->msgFirst)return false;
    }
    for(size_t i=0;i<(size_t)h->variantCount*h->frameCount;++i) {
        const TanmFrameImage *im=&s->frameImages[i];
        if(im->pieceFirst==TANM_NONE){if(im->pieceCount)return false;}
        else if(!im->pieceCount||im->pieceFirst>=h->pieceCount||
                im->pieceCount>h->pieceCount-im->pieceFirst)return false;
    }
    for(size_t i=0;i<h->pieceCount;++i)
        if(s->pieces[i].sheet>=h->sheetCount||!s->pieces[i].w||!s->pieces[i].h)return false;
    for(size_t i=0;i<h->boxCount;++i)if(!string_offset(s,s->boxes[i].name))return false;
    for(size_t i=0;i<h->anchorCount;++i)if(!string_offset(s,s->anchors[i].name))return false;
    for(size_t i=0;i<h->msgCount;++i)if(!string_offset(s,s->msgs[i].data))return false;
    return true;
}
bool marvel_stage01_body_native_anim_structure(const AnimSet*s,size_t n){return anim_structure(s,n,false);}
bool marvel_stage01_body_native_anim_metadata_structure(const AnimSet*s,size_t n){return anim_structure(s,n,true);}
static bool data_role(MarvelStage01BodyResourceRole r)
{
    return r==MARVEL_BODY_RES_PRIMARY_DATA||r==MARVEL_BODY_RES_SPECIAL_HUD_DATA||
           r==MARVEL_BODY_RES_PLAYERS_HUD_DATA||r==MARVEL_BODY_RES_SWAP_DATA||
           r==MARVEL_BODY_RES_SHADOW_DATA||r==MARVEL_BODY_RES_WEB_ROPE_DATA;
}
static bool clip_role(MarvelStage01BodyResourceRole r)
{
    return r==MARVEL_BODY_RES_PRIMARY_CLIP||r==MARVEL_BODY_RES_SWAP_CLIP||
           r==MARVEL_BODY_RES_SHADOW_CLIP||r==MARVEL_BODY_RES_WEB_ROPE_CLIP;
}
static bool parent_role(MarvelStage01BodyResourceRole r,MarvelStage01BodyResourceRole *parent)
{
    switch(r) {
    case MARVEL_BODY_RES_PRIMARY_CLIP: case MARVEL_BODY_RES_SILHOUETTE_PALETTE:
        *parent=MARVEL_BODY_RES_PRIMARY_DATA;return true;
    case MARVEL_BODY_RES_SWAP_CLIP:
        *parent=MARVEL_BODY_RES_SWAP_DATA;return true;
    case MARVEL_BODY_RES_SHADOW_CLIP:
        *parent=MARVEL_BODY_RES_SHADOW_DATA;return true;
    case MARVEL_BODY_RES_WEB_ROPE_CLIP:
        *parent=MARVEL_BODY_RES_WEB_ROPE_DATA;return true;
    case MARVEL_BODY_RES_GRAB_CONTROL:
        *parent=MARVEL_BODY_RES_GRAB_MENU;return true;
    default: return false;
    }
}
static bool nonanim_role(MarvelStage01BodyResourceRole r)
{
    return r==MARVEL_BODY_RES_GRAB_MENU||r==MARVEL_BODY_RES_GRAB_CONTROL||
           r==MARVEL_BODY_RES_THROWN_ATTACK||r==MARVEL_BODY_RES_GRAB_DETECTION_ATTACK;
}
static MarvelStage01BodyNativeResourceView *find_row(MarvelStage01BodyNativeRegistry *r,
    MarvelStage01BodyResourceRole role,MarvelCookedBytes key,uint64_t parent)
{
    if(!r||!r->rows||r->count>r->capacity)return NULL;
    for(size_t i=0;i<r->count;++i){
        MarvelStage01BodyNativeResourceView *x=&r->rows[i];
        if(x->dependency.role==role&&x->dependency.parent_resource==parent&&
           bytes_equal(x->dependency.requested_key,key))return x;
    }
    return NULL;
}
static MarvelStage01BodyNativeResourceView *find_parent(MarvelStage01BodyNativeRegistry *r,
    MarvelStage01BodyResourceRole role,uint64_t identity)
{
    MarvelStage01BodyNativeResourceView *match=NULL;
    if(!identity||r->count>r->capacity)return NULL;
    for(size_t i=0;i<r->count;++i){
        MarvelStage01BodyNativeResourceView *x=&r->rows[i];
        if(x->dependency.role==role&&x->dependency.resource==identity) {
            if(match)return NULL;
            match=x;
        }
    }
    return match;
}
static bool ascii_clip_key(MarvelCookedBytes b,char name[256])
{
    if(!b.data||!b.size||b.size>=256)return false;
    for(size_t i=0;i<b.size;++i) {
        if(!b.data[i]||b.data[i]>=128)return false; /* scoped original ASCII keys */
        name[i]=(char)b.data[i];
    }
    name[b.size]=0;return true;
}
static unsigned lower_ascii(unsigned c) {return c>='A'&&c<='Z'?c+('a'-'A'):c;}
static bool same_ascii(const char *a,const char *b)
{
    for(;*a&&*b;++a,++b)
        if((unsigned char)*a>=128||(unsigned char)*b>=128||
           lower_ascii((unsigned char)*a)!=lower_ascii((unsigned char)*b))return false;
    return !*a&&!*b;
}
static bool clip_association(const MarvelStage01BodyNativeResourceView *x)
{
    const AnimSet *s=x->native_anim;
    char key[256];
    if(!ascii_clip_key(x->dependency.requested_key,key)||
       x->native_clip_ordinal<0||(unsigned)x->native_clip_ordinal>=s->hdr->animCount)return false;
    /* Native animFind alone is a first match, while the original managed
     * dictionary semantics must be projected by the actual source proof.
     * Refuse ambiguous duplicate names here instead of guessing a winner. */
    int found=-1;
    for(size_t i=0;i<s->hdr->animCount;++i) {
        if(!same_ascii(key,animString(s,s->anims[i].name)))continue;
        if(found>=0)return false;
        found=(int)i;
    }
    return found==x->native_clip_ordinal&&animFind(s,key)==found;
}
static bool owns_row(MarvelStage01BodyNativeRegistry *r,const MarvelStage01BodyNativeResourceView *x)
{
    if(!r||!r->proof||!r->input||!x||x->typed_input!=r->input||
       x->template_id!=r->input->source.template_id||
       !x->source_artifact||!x->native_artifact||!x->parse_generation||
       !x->dependency.requested_key.data||!x->dependency.requested_key.size||
       !x->dependency.retained_lease||
       (!x->dependency.resource&&x->dependency.role!=MARVEL_BODY_RES_GRAB_DETECTION_ATTACK)||
       !r->proof->owns_original_template(r->proof->ctx,r->input)||
       !r->proof->owns_native_resource(r->proof->ctx,x))return false;
    const MarvelStage01BodyResourceRole role=x->dependency.role;
    MarvelStage01BodyResourceRole expected_parent;
    const bool child=parent_role(role,&expected_parent);
    if(child) {
        const MarvelStage01BodyNativeResourceView *p=find_parent(r,expected_parent,x->dependency.parent_resource);
        /* Parent roles are never children, so this recursion is bounded
         * by the actual specified role graph. Re-check its live backing. */
        if(!p||!owns_row(r,p))return false;
        if(!nonanim_role(role)&&(p->native_anim!=x->native_anim||
           p->native_blob_extent!=x->native_blob_extent||
           p->expected_backing!=x->expected_backing||
           !p->actual_native_key||!x->actual_native_key||strcmp(p->actual_native_key,x->actual_native_key)||
           p->source_artifact!=x->source_artifact||
           p->native_artifact!=x->native_artifact||
           p->parse_generation!=x->parse_generation||p->paged_metadata!=x->paged_metadata))return false;
    } else if(x->dependency.parent_resource)return false;
    if(data_role(role)||clip_role(role)||role==MARVEL_BODY_RES_SILHOUETTE_PALETTE){
        uint32_t texture_bytes=0;
        if(x->native_object||!x->actual_native_key||!x->expected_backing)return false;
        if(x->paged_metadata){
            /* Independent source/native actual paged owner already proved
             * exact source master and every actually resident sheet. */
            if(!r->allow_paged_metadata||!marvel_stage01_body_native_anim_metadata_structure(x->native_anim,x->native_blob_extent))return false;
        }else if(!marvel_stage01_body_native_anim_structure(x->native_anim,x->native_blob_extent)||
           !marvel_native_anim_backing_live(x->native_anim,x->native_blob_extent,
               x->actual_native_key,x->expected_backing,&texture_bytes)||!texture_bytes)return false;
        if(clip_role(role)&&!clip_association(x))return false;
        if(role==MARVEL_BODY_RES_SILHOUETTE_PALETTE){
            /* Player.Init stores the original PaletteNames.IndexOf (can
             * exceed physical texture rows). Animator2d setter #16866
             * assigns zero if requested index < 0 or >= texture Height;
             * do not silently clamp to max or fabricate a palette row. */
            const int32_t source=x->dependency.palette_index;
            const int32_t height=x->source_palette_row_count;
            if(source<0||height<=0||
               x->effective_source_palette_row!=(source<height?source:0)||
               x->native_palette_row<0||
               (unsigned)x->native_palette_row>=x->native_anim->hdr->paletteRows)
                return false;
        }
    } else if(nonanim_role(role)){
        if(x->paged_metadata||x->native_anim||x->native_blob_extent||x->actual_native_key||x->expected_backing||
           (!!x->native_object!=!!x->dependency.resource))return false;
    } else return false;
    return true;
}
static bool owns_source(void *ctx,const MarvelStage01BodyInput *d)
{
    MarvelStage01BodyNativeRegistry *r=ctx;
    return r&&d&&r->input==d&&r->proof&&r->proof->owns_original_template(r->proof->ctx,d);
}
static bool read_globals(void *ctx,const MarvelStage01BodyInput *d,MarvelStage01BodyGlobals *out)
{
    MarvelStage01BodyNativeRegistry *r=ctx;
    return out&&owns_source(ctx,d)&&r->proof->read_original_body_globals(r->proof->ctx,d,out);
}
static bool read_resource(void *ctx,const MarvelStage01BodyInput *d,
    MarvelStage01BodyResourceRole role,MarvelCookedBytes key,uint64_t parent,
    MarvelStage01BodyDependency *out)
{
    MarvelStage01BodyNativeRegistry *r=ctx;
    MarvelStage01BodyNativeResourceView *x=find_row(r,role,key,parent);
    if(!out||!owns_source(ctx,d)||!x||!owns_row(r,x))return false;
    *out=x->dependency;return true;
}
static bool owns_complete(void *ctx,const MarvelStage01BodyInput *d,
    const MarvelStage01BodyGlobals *g,const MarvelStage01BodyDependency *dependencies,
    size_t count,uint64_t lease)
{
    MarvelStage01BodyNativeRegistry *r=ctx;
    if(!owns_source(ctx,d)||!g||!dependencies||!count||lease!=r->template_lease||
       count>MARVEL_STAGE01_BODY_RESOURCES)return false;
    for(size_t i=0;i<count;++i){
        const MarvelStage01BodyDependency *a=dependencies+i;
        MarvelStage01BodyNativeResourceView *x=find_row(r,a->role,a->requested_key,a->parent_resource);
        if(!x||!owns_row(r,x)||x->dependency.resource!=a->resource||
           x->dependency.retained_lease!=a->retained_lease||
           x->dependency.palette_index!=a->palette_index)return false;
    }
    return r->proof->owns_complete_template_lease(r->proof->ctx,d,g,dependencies,count,lease);
}
bool marvel_stage01_body_native_registry_init(MarvelStage01BodyNativeRegistry *r,
    const MarvelStage01BodyInput *d,uint64_t lease,const MarvelStage01NativeResourceProof *p,
    MarvelStage01BodyNativeResourceView *storage,size_t capacity)
{
    if(!r||r->input||r->rows||!d||!d->decoded||!d->source.template_id||!lease||
       !p||!p->owns_original_template||!p->read_original_body_globals||
       !p->owns_native_resource||!p->owns_complete_template_lease||
       !storage||!capacity||!p->owns_original_template(p->ctx,d))return false;
    MarvelStage01BodyNativeRegistry staged={.input=d,.template_lease=lease,.proof=p,
        .rows=storage,.capacity=capacity,.revision=1,
        .adapter={r,owns_source,read_globals,read_resource,owns_complete}};
    *r=staged;return true;
}
bool marvel_stage01_body_native_registry_init_source_metadata(MarvelStage01BodyNativeRegistry*r,const MarvelStage01BodyInput*d,uint64_t lease,const MarvelStage01NativeResourceProof*p,MarvelStage01BodyNativeResourceView*storage,size_t capacity){
 if(!marvel_stage01_body_native_registry_init(r,d,lease,p,storage,capacity))return false;
 r->allow_paged_metadata=true;return true;
}
bool marvel_stage01_body_native_resource_publish(MarvelStage01BodyNativeRegistry *r,
    const MarvelStage01BodyNativeResourceView *x)
{
    if(!r||!x||r->count>=r->capacity||r->revision==UINT64_MAX||
       find_row(r,x->dependency.role,x->dependency.requested_key,x->dependency.parent_resource)||
       !owns_row(r,x))return false;
    r->rows[r->count++]=*x;++r->revision;return true;
}
bool marvel_stage01_body_native_resource_revoke(MarvelStage01BodyNativeRegistry *r,
    MarvelStage01BodyResourceRole role,MarvelCookedBytes key,uint64_t parent,
    uint64_t resource,uint64_t lease,uint64_t generation)
{
    MarvelStage01BodyNativeResourceView *x=find_row(r,role,key,parent);
    if(!x||r->revision==UINT64_MAX||x->dependency.resource!=resource||x->dependency.retained_lease!=lease||
       x->parse_generation!=generation)return false;
    /* Called by actual owner before physical retirement. Dependents
     * subsequently fail their parent lookup/lease proof, not rebound. */
    const size_t at=(size_t)(x-r->rows);
    if(at+1<r->count)memmove(x,x+1,(r->count-at-1)*sizeof(*x));
    --r->count;memset(r->rows+r->count,0,sizeof(*x));++r->revision;return true;
}
static bool retained_lease(MarvelStage01BodyNativeRegistry *r,const MarvelStage01BodyLease *l)
{
    return r&&l&&l->input==r->input&&l->ops==&r->adapter&&l->template_lease==r->template_lease&&
        marvel_stage01_body_input_lease_matches(l,r->input,r->input->source.template_id,
                                               r->template_lease,r->input->source.actor_template_key);
}
bool marvel_stage01_body_native_resource_view(MarvelStage01BodyNativeRegistry *r,
    const MarvelStage01BodyLease *l,MarvelStage01BodyResourceRole role,
    MarvelCookedBytes key,uint64_t parent,MarvelStage01BodyNativeResourceView *out)
{
    if(!out||!retained_lease(r,l))return false;
    for(size_t i=0;i<l->dependency_count;++i) {
        const MarvelStage01BodyDependency *a=l->dependencies+i;
        if(a->role!=role||a->parent_resource!=parent||!bytes_equal(key,a->requested_key))continue;
        MarvelStage01BodyNativeResourceView *x=find_row(r,role,key,parent);
        if(!x||!owns_row(r,x)||x->dependency.resource!=a->resource||
           x->dependency.retained_lease!=a->retained_lease)return false;
        *out=*x;return true;
    }
    return false;
}
bool marvel_stage01_body_native_batch_begin(MarvelStage01BodyNativeReadBatch*b,MarvelStage01BodyNativeRegistry*r,const MarvelStage01BodyLease*l)
{
    if(!b||b->open||!retained_lease(r,l))return false;
    *b=(MarvelStage01BodyNativeReadBatch){r,l,r->revision,true};return true;
}
bool marvel_stage01_body_native_batch_live(const MarvelStage01BodyNativeReadBatch*b){
    return b&&b->open&&b->registry&&b->lease&&b->registry->revision==b->revision&&b->lease->input==b->registry->input&&
      b->lease->ops==&b->registry->adapter&&b->lease->template_lease==b->registry->template_lease&&owns_source(b->registry,b->registry->input);
}
bool marvel_stage01_body_native_batch_view(MarvelStage01BodyNativeReadBatch*b,MarvelStage01BodyResourceRole role,MarvelCookedBytes key,uint64_t parent,MarvelStage01BodyNativeResourceView*out)
{
    if(!out||!marvel_stage01_body_native_batch_live(b))return false;
    MarvelStage01BodyNativeRegistry*r=b->registry;const MarvelStage01BodyLease*l=b->lease;
    for(size_t i=0;i<l->dependency_count;++i){
        const MarvelStage01BodyDependency*a=l->dependencies+i;
        if(a->role!=role||a->parent_resource!=parent||!bytes_equal(key,a->requested_key))continue;
        MarvelStage01BodyNativeResourceView*x=find_row(r,role,key,parent);
        if(!x||!owns_row(r,x)||x->dependency.resource!=a->resource||x->dependency.retained_lease!=a->retained_lease||x->dependency.palette_index!=a->palette_index)return false;
        *out=*x;return true;
    }
    return false;
}
bool marvel_stage01_body_native_batch_end(MarvelStage01BodyNativeReadBatch*b){
    if(!b||!b->open)return false;
 bool ok=marvel_stage01_body_native_batch_live(b)&&retained_lease(b->registry,b->lease);
    memset(b,0,sizeof*b);return ok;
}
bool marvel_stage01_body_native_selected_view(MarvelStage01BodyNativeRegistry *r,
    const MarvelStage01BodyLease *l,const MarvelStage01BodySelectedRequest *q,
    MarvelStage01BodySelectedView *out)
{
    if(!q||!out||!q->participant||!q->hero_info||q->original_character_index<0||
       q->original_palette_index<0||!retained_lease(r,l)||!r->proof->read_selected_draw_view||
       q->template_id!=r->input->source.template_id||q->character_info!=r->input->source.character_info)
       return false;
    MarvelStage01BodyNativeResourceView primary={0};
    if(!marvel_stage01_body_native_resource_view(r,l,MARVEL_BODY_RES_PRIMARY_DATA,
        r->input->animator_key,0,&primary))return false;
    MarvelStage01BodySelectedView s={0};
    uint32_t selected_texture_bytes=0;
    if(!r->proof->read_selected_draw_view(r->proof->ctx,q,&primary,&s)||
       s.selected.participant!=q->participant||s.selected.hero_info!=q->hero_info||
       s.selected.character_info!=q->character_info||s.selected.template_id!=q->template_id||
       s.selected.original_character_index!=q->original_character_index||
       s.selected.original_palette_index!=q->original_palette_index||
       s.resource!=primary.dependency.resource||!s.resource_lease||
       s.native_artifact!=primary.native_artifact||s.parse_generation!=primary.parse_generation||
       !s.native_view||s.native_view->blob!=primary.native_anim->blob||
       s.paged_metadata!=primary.paged_metadata||
       (s.paged_metadata?(!r->allow_paged_metadata||!marvel_stage01_body_native_anim_metadata_structure(s.native_view,primary.native_blob_extent)):
          (!marvel_stage01_body_native_anim_structure(s.native_view,primary.native_blob_extent)||
           !marvel_native_anim_backing_live(s.native_view,primary.native_blob_extent,primary.actual_native_key,
               primary.expected_backing,&selected_texture_bytes)||!selected_texture_bytes))||
       s.expected_native_variant<0||
       (unsigned)s.expected_native_variant>=s.native_view->hdr->variantCount||
       s.expected_native_palette_row<0||
       (unsigned)s.expected_native_palette_row>=s.native_view->hdr->paletteRows||
       s.native_view->paletteRow!=s.expected_native_palette_row)return false;
    *out=s;return true;
}
