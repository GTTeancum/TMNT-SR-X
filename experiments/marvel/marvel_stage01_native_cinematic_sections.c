#include "marvel_stage01_native_cinematic_sections.h"
#include <limits.h>
#include <math.h>
#include <string.h>

static bool bytes_same(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));
}
static bool backing(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool guid_same(MarvelCookedGuid a,MarvelCookedGuid b)
{return !memcmp(a.identity,b.identity,sizeof a.identity);}
static bool guid_null(MarvelCookedGuid a)
{
    static const MarvelCookedGuid z={0};
    return guid_same(a,z);
}
static bool copy_text(char *out,size_t capacity,MarvelCookedBytes source)
{
    if (source.size>=capacity||(source.size&&(!source.data||memchr(source.data,0,source.size))))
        return false;
    if (source.size) memcpy(out,source.data,source.size);
    out[source.size]=0;
    return true;
}
static bool flag(const MarvelStage01TypedCatalog *catalog,const MarvelStage01TypedActor *row,
                 const char *name,bool *out)
{
    const MarvelCookedRoleField *field=marvel_stage01_typed_scalar(catalog,row,"CutscenePlayer",name);
    if (!field||field->kind!=MARVEL_ROLE_BOOL) return false;
    *out=field->value.flag;
    return true;
}
static bool source_flags(const MarvelStage01CinematicRoomSource *s,MarvelStage01CinematicControllerSource *out)
{
    if (!s||!out||!s->room||s->room->staged||!s->room->objects||
        s->room->object_count>s->room->object_capacity||
        s->actor_ordinal>=s->room->object_count||!backing(s->scene_payload,s->room->accepted_scene)||
        !s->program||!s->program->prepared||s->program->failed||
        !backing(s->selected_payload,s->program->accepted_payload)||!s->logical_key.data||!s->logical_key.size)
        return false;

    const MarvelStage01TypedActor *row=s->room->objects+s->actor_ordinal;
    if (row->is_texture||row->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER||
        !guid_same(row->common.id,s->actor_guid)||
        !marvel_cooked_string_equals(row->common.reader_name,"ParisSerializer.CutscenePlayerReadWriter"))
        return false;
    const MarvelCookedRoleField *path=marvel_stage01_typed_scalar(s->room,row,"CutscenePlayer","CutscenePath");
    if (!path||path->kind!=MARVEL_ROLE_STRING||!bytes_same(path->value.text[0],s->logical_key))
        return false;

    /* Original CutscenePlayer ctor #19715: HostSendCutsceneEnd,
     * BlockWaveCompletion, NetworkHostSynched, IgnoreSceneCamera=true;
     * StartOnReset remains constructor-zero. CutscenePlayerReadWriter
     * #1643 serializes the following properties, not these latter three
     * constructor fields. Cutscene ctor #18821 sets CanSendCutsceneUnlockIfLocked
     * true; CutsceneReadWriter #1265 writes WaitUntilPlayersReady, not unlock. */
    MarvelStage01CinematicControllerSource f={.network_host_synched=true,
        .ignore_scene_camera=true,.unlock_if_locked=true};
    if (!flag(s->room,row,"BlockWaveCompletion",&f.block_wave_completion)||
        !flag(s->room,row,"CanSendCutsceneLock",&f.can_send_lock)||
        !flag(s->room,row,"FadeOutMusicOnStart",&f.fade_music_on_start)||
        !flag(s->room,row,"HideTheBodies",&f.hide_bodies)||
        !flag(s->room,row,"HostSendCutsceneEnd",&f.host_send_end)||
        !flag(s->room,row,"IsBossIntroCutscene",&f.boss_intro)||
        !flag(s->room,row,"IsPausingPlayerKO",&f.pause_player_ko)||
        !flag(s->room,row,"RenderedAsOverlay",&f.rendered_as_overlay)||
        !flag(s->room,row,"TakeoverCamera",&f.takeover_camera)) return false;
    *out=f;
    return true;
}
static bool project_cast(const MarvelCookedCutsceneCast *s,LvlCutsceneCast *out)
{
    if (!s||!out||guid_null(s->id)||!isfinite(s->alpha)||
        (s->kind!=MARVEL_COOKED_CAST_GAME_OBJECT&&s->kind!=MARVEL_COOKED_CAST_PLAYER))
        return false; /* exact supported first-room casts only */
    LvlCutsceneCast c={0};
    c.kind=s->kind==MARVEL_COOKED_CAST_PLAYER?CS_CAST_PLAYER:CS_CAST_GAMEOBJECT;
    c.playerId=s->player_id;
    c.startVisible=s->start_visible;
    c.startHorizontalFlipped=s->start_horizontal_flipped;
    c.renderFlashTexture=s->render_flash_texture;
    if (!copy_text(c.objectName,sizeof c.objectName,s->game_object_name)||
        !copy_text(c.animSet,sizeof c.animSet,s->animation_set)||
        !copy_text(c.startAnimation,sizeof c.startAnimation,s->start_animation))
        return false;
    *out=c;
    return true;
}
static bool local_cast(const MarvelNYCutProgram *p,MarvelCookedGuid id,int32_t *out)
{
    if (guid_null(id)) {*out=-1;return true;}
    for (size_t i=0;i<p->cast_count;++i)
        if (guid_same(id,p->casts[i].authored.id)) {
            *out=(int32_t)i;return true;
        }
    return false; /* a missing authored nonzero target is not a null substitute */
}
static bool xyz(float out[3],const float in[3])
{
    for (unsigned i=0;i<3;++i) if (!isfinite(in[i])) return false;
    memcpy(out,in,3*sizeof(float));
    return true;
}
static bool action_projection(const MarvelNYCutProgram *p,size_t chapter,size_t local,size_t flat,
    LvlCutsceneAction *out,MarvelStage01CinematicActionReceipt *receipt)
{
    const MarvelCookedCutsceneAction *s=&p->actions[flat].authored;
    MarvelStage01CinematicActionReceipt r={.chapter_ordinal=chapter,.chapter_action_ordinal=local,
        .local_ordinal=flat,.source=s,.base_cast_id=s->base_cast,.base_cast=-1,.effective_cast=-1,.target_cast=-1};
    LvlCutsceneAction a={.cast=-1,.targetCast=-1,.pool=-1,.blocking=s->blocking};
    r.effective_cast_id=s->kind==MARVEL_COOKED_CUT_PLAY_ANIMATION?s->u.animation.animation_cast:s->base_cast;
    if (!local_cast(p,r.base_cast_id,&r.base_cast)||!local_cast(p,r.effective_cast_id,&r.effective_cast))
        return false;
    a.cast=r.effective_cast;
    switch (s->kind) {
    case MARVEL_COOKED_CUT_SPAWN_PLAYER:
    case MARVEL_COOKED_CUT_TELEPORT:
        a.kind=s->kind==MARVEL_COOKED_CUT_SPAWN_PLAYER?CS_MARVEL_SPAWN_PLAYER:CS_MARVEL_TELEPORT;
        r.target_cast_id=s->u.place.target_cast;
        if (!xyz(a.pos,s->u.place.position)) return false;
        break;
    case MARVEL_COOKED_CUT_TRANSLATE:
        a.kind=CS_MARVEL_TRANSLATE;
        r.target_cast_id=s->u.translation.target_cast;
        a.duration=s->u.translation.duration;
        a.easeType=s->u.translation.ease_type;
        a.easeDirection=s->u.translation.ease_direction;
        if (!xyz(a.pos,s->u.translation.position)) return false;
        break;
    case MARVEL_COOKED_CUT_FOLLOW_PATH:
        a.kind=CS_MARVEL_FOLLOW_PATH;
        r.target_cast_id=s->u.path.target_cast;
        a.duration=s->u.path.duration;
        a.easeType=s->u.path.ease_type;
        a.easeDirection=s->u.path.ease_direction;
        /* no stock hop/translation surrogate and no fabricated endpoint */
        break;
    case MARVEL_COOKED_CUT_WAIT:
        a.kind=CS_MARVEL_WAIT;
        a.duration=s->u.duration;
        break;
    case MARVEL_COOKED_CUT_SET_ACTIVE:
    case MARVEL_COOKED_CUT_SET_VISIBLE:
        a.kind=s->kind==MARVEL_COOKED_CUT_SET_ACTIVE?CS_MARVEL_SET_ACTIVE:CS_MARVEL_SET_VISIBILITY;
        a.flag=s->u.flag;
        break;
    case MARVEL_COOKED_CUT_PLAY_SFX:
        a.kind=CS_MARVEL_PLAY_SFX_TYPED;
        if (!copy_text(a.sound,sizeof a.sound,s->u.sound)) return false;
        break;
    case MARVEL_COOKED_CUT_PLAY_ANIMATION:
        a.kind=CS_MARVEL_PLAY_ANIMATION_TYPED;
        a.loop=s->u.animation.loop;
        r.animation_id=s->u.animation.id;
        r.animation_fallback=s->u.animation.fallback_name;
        if (!copy_text(a.anim,sizeof a.anim,r.animation_fallback)) return false;
        /* animByName not used: actual typed ID and fallback remain distinct. */
        break;
    case MARVEL_COOKED_CUT_ALPHA_FADE:
        a.kind=CS_MARVEL_ALPHA_FADE;
        a.flag=s->u.fade.mode;
        a.duration=s->u.fade.duration;
        break;
    case MARVEL_COOKED_CUT_COLOR_FADE:
        a.kind=CS_MARVEL_COLOR_FADE;
        a.duration=s->u.fade.duration;
        memcpy(a.targetColor,s->u.fade.rgba,4);
        break;
    case MARVEL_COOKED_CUT_PLAY_MUSIC:
        a.kind=CS_MARVEL_PLAY_MUSIC_TYPED;
        a.flag=s->u.music.loop;
        if (!copy_text(a.sound,sizeof a.sound,s->u.music.id)) return false;
        break;
    case MARVEL_COOKED_CUT_SCREEN_FADE:
        a.kind=CS_MARVEL_SCREEN_FADE;
        a.duration=s->u.fade.duration;
        a.flag=s->u.fade.mode;
        memcpy(a.fadeColor,s->u.fade.rgba,4);
        break;
    case MARVEL_COOKED_CUT_SET_ALPHA:
        a.kind=CS_MARVEL_SET_ALPHA;
        a.intensity=s->u.alpha;
        if (!isfinite(a.intensity)) return false;
        break;
    case MARVEL_COOKED_CUT_SET_ANIM_COLOR:
        a.kind=CS_MARVEL_SET_ANIM_COLOR;
        memcpy(a.targetColor,s->u.rgba,4);
        break;
    case MARVEL_COOKED_CUT_VO_FROM_LIST:
        /* No source-native typed VO iterator in this selected room scope. */
        return false;
    default:return false;
    }
    if (!local_cast(p,r.target_cast_id,&r.target_cast)||!isfinite(a.duration)) return false;
    a.targetCast=r.target_cast;
    *out=a;
    *receipt=r;
    return true;
}
static bool shape(const MarvelNYCutProgram *p)
{
    if (!p||!p->prepared||p->failed||!p->accepted_payload.data||!p->accepted_payload.size||
        !p->casts||!p->chapters||!p->actions||!p->chapter_count||!p->action_count||
        p->cast_count>INT32_MAX||p->action_count>INT32_MAX) return false;
    size_t flat=0;
    for (size_t ch=0;ch<p->chapter_count;++ch) {
        const MarvelNYCutChapter *c=p->chapters+ch;
        if (c->first!=flat||c->count>p->action_count-flat) return false;
        flat+=c->count;
    }
    if (flat!=p->action_count) return false;
    for (size_t i=0;i<p->cast_count;++i)
        for (size_t j=0;j<i;++j)
            if (guid_same(p->casts[i].authored.id,p->casts[j].authored.id)) return false;
    return true;
}
static bool section_header(const MarvelNYCutProgram *p,const MarvelStage01CinematicControllerSource *f,
    size_t index,size_t first_cast,size_t first_action,LvlCutscene *out,LvlCutscenePlayer *controller)
{
    if (!shape(p)||index>INT32_MAX||first_cast>(size_t)INT32_MAX-p->cast_count||
        first_action>(size_t)INT32_MAX-p->action_count) return false;
    *out=(LvlCutscene){.firstCast=(int32_t)first_cast,.castCount=(int32_t)p->cast_count,
        .firstAction=(int32_t)first_action,.actionCount=(int32_t)p->action_count,
        .waitUntilPlayersReady=p->stored_wait,.canSendCutsceneUnlockIfLocked=f->unlock_if_locked};
    *controller=(LvlCutscenePlayer){.cutscene=(int32_t)index,.canSendCutsceneLock=f->can_send_lock,
        .startOnReset=f->start_on_reset,.renderedAsOverlay=f->rendered_as_overlay,
        .isPausingPlayerKO=f->pause_player_ko,.takeoverCamera=f->takeover_camera};
    return true;
}
bool marvel_stage01_project_native_cinematic(
    const MarvelStage01CinematicRoomSource *source,size_t index,
    size_t first_cast,size_t first_action,MarvelStage01NativeCinematicSections *o)
{
    if (!o) return false;
    o->accepted=false;
    MarvelStage01CinematicControllerSource flags;
    LvlCutscene section;
    LvlCutscenePlayer controller;
    if (!source_flags(source,&flags)||!section_header(source->program,&flags,index,
        first_cast,first_action,&section,&controller)||!o->casts||!o->actions||
        !o->cast_receipts||!o->action_receipts||
        source->program->cast_count>o->cast_capacity||source->program->action_count>o->action_capacity)
        return false;
    const MarvelNYCutProgram *p=source->program;
    for (size_t i=0;i<p->cast_count;++i) {
        if (!project_cast(&p->casts[i].authored,&o->casts[i])) return false;
        o->cast_receipts[i]=(MarvelStage01CinematicCastReceipt){.local_ordinal=i,
            .source=&p->casts[i].authored,.source_id=p->casts[i].authored.id};
    }
    for (size_t ch=0;ch<p->chapter_count;++ch)
        for (size_t i=0;i<p->chapters[ch].count;++i) {
            const size_t flat=p->chapters[ch].first+i;
            if (!action_projection(p,ch,i,flat,&o->actions[flat],&o->action_receipts[flat])) return false;
        }
    o->source=*source;o->flags=flags;o->cutscene_index=(int32_t)index;
    o->cutscene=section;o->controller=controller;o->accepted=true;
    return true;
}
static bool same_action_receipt(const MarvelStage01CinematicActionReceipt *a,
    const MarvelStage01CinematicActionReceipt *b)
{
    return a->chapter_ordinal==b->chapter_ordinal&&a->chapter_action_ordinal==b->chapter_action_ordinal&&
        a->local_ordinal==b->local_ordinal&&a->source==b->source&&
        guid_same(a->base_cast_id,b->base_cast_id)&&guid_same(a->effective_cast_id,b->effective_cast_id)&&
        guid_same(a->target_cast_id,b->target_cast_id)&&a->base_cast==b->base_cast&&
        a->effective_cast==b->effective_cast&&a->target_cast==b->target_cast&&
        a->animation_id.data==b->animation_id.data&&a->animation_id.size==b->animation_id.size&&
        a->animation_fallback.data==b->animation_fallback.data&&a->animation_fallback.size==b->animation_fallback.size;
}
bool marvel_stage01_native_cinematic_matches(
    const MarvelStage01NativeCinematicSections *o,const LvlCutscene *section,
    const LvlCutscenePlayer *controller,const LvlCutsceneCast *casts,size_t cast_extent,
    const LvlCutsceneAction *actions,size_t action_extent)
{
    MarvelStage01CinematicControllerSource flags;
    LvlCutscene expected;
    LvlCutscenePlayer expected_controller;
    if (!o||!o->accepted||!section||!controller||!casts||!actions||!o->casts||!o->actions||
        !o->cast_receipts||!o->action_receipts||o->cutscene_index<0||o->cutscene.firstCast<0||
        o->cutscene.firstAction<0||!source_flags(&o->source,&flags)||
        !section_header(o->source.program,&flags,(size_t)o->cutscene_index,(size_t)o->cutscene.firstCast,
            (size_t)o->cutscene.firstAction,&expected,&expected_controller)||
        memcmp(&expected,&o->cutscene,sizeof expected)||memcmp(&expected,section,sizeof expected)||
        memcmp(&expected_controller,&o->controller,sizeof expected_controller)||
        memcmp(&expected_controller,controller,sizeof expected_controller)||memcmp(&flags,&o->flags,sizeof flags))
        return false;
    const MarvelNYCutProgram *p=o->source.program;
    if (cast_extent!=p->cast_count||action_extent!=p->action_count||
        p->cast_count>o->cast_capacity||p->action_count>o->action_capacity) return false;
    for (size_t i=0;i<p->cast_count;++i) {
        LvlCutsceneCast expected_cast;
        const MarvelStage01CinematicCastReceipt *r=o->cast_receipts+i;
        if (!project_cast(&p->casts[i].authored,&expected_cast)||
            r->local_ordinal!=i||r->source!=&p->casts[i].authored||
            !guid_same(r->source_id,p->casts[i].authored.id)||
            memcmp(&expected_cast,o->casts+i,sizeof expected_cast)||
            memcmp(&expected_cast,casts+i,sizeof expected_cast)) return false;
    }
    for (size_t ch=0;ch<p->chapter_count;++ch)
        for (size_t i=0;i<p->chapters[ch].count;++i) {
            const size_t flat=p->chapters[ch].first+i;
            LvlCutsceneAction expected_action;
            MarvelStage01CinematicActionReceipt expected_r;
            if (!action_projection(p,ch,i,flat,&expected_action,&expected_r)||
                !same_action_receipt(&expected_r,o->action_receipts+flat)||
                memcmp(&expected_action,o->actions+flat,sizeof expected_action)||
                memcmp(&expected_action,actions+flat,sizeof expected_action)) return false;
        }
    return true;
}
