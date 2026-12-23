/* Host exact source writer/native constructor and isolated geometry scope.
 * No original audio context or active product room. Test audio refuses
 * every dispatch, so this does not fake a live audio lease/first frame. */
#include "marvel_stage01_native_sound_trigger.h"
#include "marvel_stage01_native_membership.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static MarvelCookedBytes file(const char *path)
{
    FILE *f=fopen(path,"rb");assert(f&&fseek(f,0,SEEK_END)==0);
    long n=ftell(f);assert(n>0&&fseek(f,0,SEEK_SET)==0);
    uint8_t *b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);
    fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
static bool absent_audio(void *ctx,const MarvelStage01SoundTriggerSource *src,int channel)
{ (void)ctx;(void)src;(void)channel;return false; }
static bool simple_class_base(void *ctx,SceneObject *o)
{
    const Scene *s=ctx;
    return o&&o->initialized&&!o->pooled&&!o->transient&&!o->disposed&&
        o->index>=0&&o->index<s->objectCount&&s->objects[o->index]==o;
}
int main(int argc,char **argv)
{
    assert(argc==2);
    MarvelCookedBytes sr=file(argv[1]);MarvelCookedSceneData source;
    MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
    c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
    c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
    assert(marvel_stage01_typed_catalog_read(&c,sr,&source));
    LvlObject rows[3]={0};MarvelStage01ActorJoin joins[3]={0};
    MarvelStage01PlacedWriter p={.catalog=&c,.conversion=1,.rows=rows,.joins=joins,.capacity=3};
    Scene *s=calloc(1,sizeof *s);SceneNativeMembership *sidecar=calloc(1,sizeof *sidecar);
    MarvelSceneIdentityOwner ids={0};MarvelSceneIdentitySlot identity_slots[16]={0};
    uint64_t native_serial=0,id_serial=0;
    sceneInit(s,NULL,NULL,NULL);
    assert(marvel_stage01_install_native_membership(s,sidecar,&ids,identity_slots,16,&native_serial,&id_serial));
    MarvelStage01NativeSoundTrigger t[3]={0};
    MarvelStage01SoundOps audio={.ctx=s,.play_original_sound=absent_audio};
    size_t count=0;
    for(size_t i=0;i<c.object_count;++i) {
        const MarvelStage01TypedActor *a=c.objects+i;
        if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_SOUND_TRIGGER)continue;
        assert(count<3&&marvel_stage01_emit_native_sound_trigger(&p,i));
        assert(!marvel_stage01_native_sound_trigger_admit(t+count,s,&c,i,rows+count,NULL)); /* no missing audio provider */
        assert(marvel_stage01_native_sound_trigger_admit(t+count,s,&c,i,rows+count,&audio));
        MarvelSceneIdentity id=0;
        assert(marvel_scene_identity_bind(&ids,&t[count].obj,&id)&&marvel_stage01_native_sound_trigger_member(t+count,s,&ids,id));
        const Rect zone=t[count].source.zone;
        assert(zone.w>0&&zone.h==270&&i==237+count);
        assert(marvel_stage01_native_sound_trigger_init(t+count,simple_class_base,s));
        assert(t[count].body_type==0&&t[count].body_mask==UINT16_MAX);
        t[count].obj.vt->reset(&t[count].obj,s);
        assert(!t[count].failed&&t[count].body_type==16&&t[count].body_mask==2&&t[count].collide_with_tiles==0);
        /* Mathematical exact source rectangle overlap, not a player
         * creation or first native scene report. Z is irrelevant. */
        SceneObject point={.pos={t[count].obj.pos.x+zone.x,t[count].obj.pos.y+zone.y,500}};
        assert(marvel_stage01_sound_trigger_overlap(t+count,&point,(Rect){0,0,1,1}));
        point.pos.x=t[count].obj.pos.x+zone.x+zone.w;
        assert(!marvel_stage01_sound_trigger_overlap(t+count,&point,(Rect){0,0,1,1}));
        ++count;
    }
    MarvelStage01SoundScene owner={0};
    assert(count==3&&p.count==3&&marvel_stage01_bind_sound_scene(&owner,s,&ids,&audio));
    assert(s->productContactPhase&&s->productContactPhase(s->productContactCtx,s)); /* zero target bodies; no audio */
    printf("3 exact original SoundTrigger native carriers/body metadata/membership; source Reset type16 mask2 tiles0, actual authored local rectangle edge test, no native player or audio dispatch.\n");
    sceneFree(s);assert(!s->productContactPhase&&marvel_stage01_revoke_native_membership(s,sidecar,&ids));
    free(s);free(sidecar);free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)sr.data);
}
