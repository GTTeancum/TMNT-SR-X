#include "marvel_stage01_basic_shell_preflight.h"
#include "marvel_stage01_native_membership.h"
#include "fx.h"
#include <stdlib.h>
#include <string.h>
bool marvel_stage01_basic_shell_preflight(MarvelStage01BasicShellPreflight *p,
    const MarvelLevel01VisualPackage *pkg,const MarvelStage01NativeResourcePreflightProof *resources,
    const void *level,size_t extent)
{
    if(!p||p->step||!pkg||!pkg->accepted||!resources||!resources->admitted||!level||
        pkg->receipts.profile.header!=(const LvlHeader*)level||pkg->receipts.basics.count!=60||
        pkg->receipts.placed.count!=412||pkg->material_count!=16||!pkg->catalog||!pkg->artifacts.accepted)return false;
    const LvlHeader *h=pkg->receipts.profile.header;
    if(h->basicAnimCount!=60||h->objectsOffset>extent||h->basicAnimsOffset>extent||
        412u*sizeof(LvlObject)>extent-h->objectsOffset||60u*sizeof(LvlBasicAnim)>extent-h->basicAnimsOffset)return false;
    const LvlObject *rows=(const LvlObject*)((const uint8_t*)level+h->objectsOffset);
    const LvlBasicAnim *basics=(const LvlBasicAnim*)((const uint8_t*)level+h->basicAnimsOffset);
    const MarvelStage01BasicWriter *w=&pkg->receipts.basics;
    p->step=1;
    BasicAnim *body=calloc(60,sizeof *body);
    AnimSet *views=calloc(60,sizeof *views);
    Scene *scene=calloc(1,sizeof *scene);SceneNativeMembership *membership=calloc(1,sizeof *membership);
    MarvelSceneIdentityOwner ids={0};MarvelSceneIdentitySlot slots[60]={0};
    MarvelSceneIdentity keys[60]={0};uint64_t native_serial=0,id_serial=0;
    bool material_seen[16]={0},attached=false;
    if(!body||!views||!scene||!membership||!marvel_stage01_install_native_membership(scene,membership,&ids,
        slots,60,&native_serial,&id_serial))goto retire;
    attached=true;p->step=2;
    for(size_t i=0;i<60;++i){
        const MarvelStage01BasicReceipt *r=w->receipts+i;
        if(r->native_index!=i||r->emitted_index>=412||r->source_ordinal>=pkg->catalog->object_count||
            (i&&r->source_ordinal<=w->receipts[i-1].source_ordinal)||r->clip<0||r->variant<0||
            memcmp(basics+i,w->records+i,sizeof *basics))goto retire;
        const LvlObject *row=rows+r->emitted_index;
        const MarvelStage01ActorJoin *j=pkg->receipts.placed.joins+r->emitted_index;
        const MarvelStage01TypedActor *src=pkg->catalog->objects+r->source_ordinal;
        if(row->kind!=LVL_OBJ_BASICANIM||row->data!=(int32_t)i||j->native_kind!=OBJ_BASICANIM||
            j->source_ordinal!=r->source_ordinal||memcmp(j->source_guid.identity,r->guid.identity,16)||
            memcmp(src->common.id.identity,r->guid.identity,16)||
            (src->type!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&src->type!=MARVEL_COOKED_STAGE_BASIC_SHADOW)||
            !memchr(row->name,0,sizeof row->name)||!marvel_cooked_string_equals(src->common.name,row->name)||
            !memchr(basics[i].animSet,0,sizeof basics[i].animSet)||
            strcmp(basics[i].animSet,r->material.canonical_native_key))goto retire;
        ++p->rows;
        size_t m=0;while(m<pkg->material_count&&r->material.set!=&pkg->materials[m].metadata)++m;
        if(m>=pkg->material_count||strcmp(pkg->materials[m].key,r->material.canonical_native_key))goto retire;
        const MarvelLevel01RetainedMaterial *mat=pkg->materials+m;
        const AnimSet *resident=marvel_stage01_native_resource_resolve(resources,mat->key,mat->metadata.blob,mat->bytes);
        if(!resident||!marvel_native_artifact_verify(&pkg->artifacts,mat->key,0,resident->blob,mat->bytes)||
            (r->palette_row<0?resident->hdr->paletteRows!=0:
                r->palette_row>=resident->hdr->paletteRows)||r->clip>=resident->hdr->animCount||
            r->variant>=resident->hdr->variantCount)goto retire;
        /* Real native resident sheet-backed view; exact palette, no clamped
         * variant or guessed key. Shared native backing remains live. */
        views[i]=*resident;views[i].sharesSheets=true;
        if(!animSetPalette(views+i,r->palette_row<0?0:r->palette_row)||
            !animRequiredVariantClipReady(views+i,(unsigned)r->clip,(unsigned)r->variant))goto retire;
        ++p->exact_views;
        if(!material_seen[m]){material_seen[m]=true;++p->material_keys;}
        if(!basicAnimPrepareOriginalShell(body+i,basics+i,row,views+i,scene))goto retire;
        SceneObject *o=&body[i].obj,*found=NULL;
        if(!body[i].marvelOriginalShell||body[i].data!=basics+i||body[i].anim.set!=views+i||
            o->initialized||body[i].marvelVisualBound||!o->vt||o->kind!=OBJ_BASICANIM||
            scene->objects[i]!=o||scene->level[i]!=o)goto retire;
        ++p->physical_shells;
        if(!marvel_scene_identity_bind(&ids,o,keys+i)||!marvel_scene_identity_resolve(&ids,keys[i],&found)||found!=o)goto retire;
        ++p->identities;
    }
    if(p->rows!=60||p->exact_views!=60||p->material_keys!=16||scene->objectCount!=60||
        native_serial!=60||id_serial!=60)goto retire;
    p->step=3;
    /* Re-observe every original actual source clip/view after all shell
     * admissions; do not reload or repair any failed backing. */
    for(size_t i=0;i<60;++i){
        const MarvelStage01BasicReceipt *r=w->receipts+i;
        SceneObject *found=NULL;
        if(body[i].obj.initialized){++p->source_inits;goto retire;}
        if(!marvel_scene_identity_resolve(&ids,keys[i],&found)||found!=&body[i].obj||
           !animRequiredVariantClipReady(views+i,(unsigned)r->clip,(unsigned)r->variant))goto retire;
    }
    p->step=4;
retire:
    if(attached){
        for(size_t i=p->physical_shells;i>0;--i){
            SceneObject *found=NULL;sceneRemoveObject(scene,&body[i-1].obj);
            if(keys[i-1]&&!marvel_scene_identity_resolve(&ids,keys[i-1],&found))++p->retired;
        }
        if(!marvel_stage01_revoke_native_membership(scene,membership,&ids))p->retired=0;
    }
    p->accepted=p->step==4&&p->retired==60&&!p->source_inits;
    if(p->accepted)p->step=5;
    free(scene);free(membership);free(views);free(body);
    return p->accepted;
}
