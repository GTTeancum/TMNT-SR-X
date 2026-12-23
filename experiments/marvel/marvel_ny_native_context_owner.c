#include "marvel_ny_native_context_owner.h"
#include "scene.h"
#include <math.h>
#include <string.h>

static bool read_same(const MarvelNYNativeContextOwner *o)
{
    MarvelNYNativeCurrentContext actual={0};
    return o && o->live && !o->failed && o->ops && o->current.actual_context &&
        o->ops->read_active(o->ops->ctx,&actual) && actual.kind==o->current.kind &&
        actual.actual_context==o->current.actual_context;
}
static bool fail(MarvelNYNativeContextOwner *o)
{
    if (o) {o->failed=true;o->pending=false;o->pending_is_frontend=false;o->pending_ticket=0;}
    return false;
}

bool marvel_ny_native_context_attach(MarvelNYNativeContextOwner *o,
    MarvelNYStoryStartup *s,const MarvelNYNativeContextOps *ops,uint64_t *serial)
{
    MarvelNYNativeCurrentContext current={0};
    if(!o || o->live || o->failed || o->ops || !s || !serial || !ops ||
       !ops->read_active || !ops->fade_original_music || !ops->switch_active || !ops->reached_entry ||
       s->phase!=MARVEL_NY_STORY_READY || s->native_stage || s->ticket || s->context ||
       !ops->read_active(ops->ctx,&current) || !current.actual_context ||
       (current.kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT &&
        (current.kind!=MARVEL_NY_NATIVE_MAIN_MENU||!ops->owns_frontend_switch)))
        return false;
    *o=(MarvelNYNativeContextOwner){.ops=ops,.story=s,.serial=serial,.current=current,.live=true};
    return true;
}

bool marvel_ny_native_context_request(MarvelNYNativeContextOwner *o,
    const MarvelNYStorySwitch *request,MarvelStage01Id *ticket)
{
    const uint8_t black[4]={0,0,0,255};
    if (!o || !request || !ticket || !read_same(o) || o->pending || o->ticking ||
        !o->story || !o->serial || *o->serial==UINT64_MAX ||
        request->duration!=1.f || request->transition_flag ||
        memcmp(request->rgba,black,sizeof black))
        return false;
    MarvelNYNativeContextKind target;
    if (request->target==MARVEL_NY_STORY_ILLUSTRATION) {
        if (o->current.kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT ||
            o->story->phase!=MARVEL_NY_STORY_READY || !o->story->native_stage ||
            !o->story->seat || !request->fade_out_music)
            return false;
        target=MARVEL_NY_NATIVE_ILLUSTRATION;
    } else if (request->target==MARVEL_NY_STORY_STAGE) {
        if (o->current.kind!=MARVEL_NY_NATIVE_ILLUSTRATION ||
            o->story->phase!=MARVEL_NY_STORY_PLAY_ILLUSTRATION ||
            !o->entered_ticket || o->story->ticket!=o->entered_ticket ||
            o->story->context!=o->current.actual_context)
            return false;
        target=MARVEL_NY_NATIVE_STAGE;
    } else return false;
    if (request->fade_out_music &&
        !o->ops->fade_original_music(o->ops->ctx,request->duration))
        return fail(o);
    /* Actual ContextManager's shared native fade, not wall-clock estimate.
     * Switching distinguishes this from ordinary requested FadeOut. */
    contextFadeOut(request->duration,request->rgba);
    gContextFade.requestFadeOut=false;
    o->pending_is_frontend=false;
    o->pending_target=target;
    o->pending_ticket=++*o->serial;
    o->pending=true;
    *ticket=o->pending_ticket;
    return true;
}

bool marvel_ny_native_context_request_frontend(MarvelNYNativeContextOwner *o,
    const MarvelNYNativeFrontendSwitch *request,MarvelStage01Id *ticket)
{
    const uint8_t black[4]={0,0,0,255};
    if(!o||!request||!ticket||!read_same(o)||o->pending||o->ticking||!o->story||
        o->story->phase!=MARVEL_NY_STORY_READY||o->story->native_stage||o->story->ticket||o->story->context||
        !o->serial||*o->serial==UINT64_MAX||!o->ops->owns_frontend_switch||
        request->source_context!=o->current.actual_context||!request->source_visit||
        request->source_visit<=o->last_frontend_visit||request->duration!=1.f||
        request->transition_flag||memcmp(request->rgba,black,sizeof black))return false;
    if(request->target==MARVEL_NY_NATIVE_MISSION_SELECT){
        if(o->current.kind!=MARVEL_NY_NATIVE_MAIN_MENU||!request->fade_out_music)return false;
    }else if(request->target==MARVEL_NY_NATIVE_CHARACTER_SELECT){
        if(o->current.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||request->fade_out_music)return false;
    }else return false;
    if(!o->ops->owns_frontend_switch(o->ops->ctx,&o->current,request,0))return false;
    if(request->fade_out_music&&!o->ops->fade_original_music(o->ops->ctx,request->duration))return fail(o);
    contextFadeOut(request->duration,request->rgba);gContextFade.requestFadeOut=false;
    o->pending_target=request->target;o->pending_ticket=++*o->serial;
    o->pending_frontend=*request;o->pending_is_frontend=true;o->pending=true;
    o->last_frontend_visit=request->source_visit;*ticket=o->pending_ticket;
    return true;
}

bool marvel_ny_native_context_owns(const MarvelNYNativeContextOwner *o,
    MarvelNYStoryContext kind,MarvelStage01Id ticket,MarvelStage01Id context)
{
    if (!read_same(o) || !ticket || !context || ticket!=o->entered_ticket ||
        context!=o->current.actual_context)
        return false;
    return (kind==MARVEL_NY_STORY_ILLUSTRATION && o->current.kind==MARVEL_NY_NATIVE_ILLUSTRATION) ||
           (kind==MARVEL_NY_STORY_STAGE && o->current.kind==MARVEL_NY_NATIVE_STAGE);
}

bool marvel_ny_native_context_tick(MarvelNYNativeContextOwner *o,float dt,bool *switched)
{
    if (!switched || !read_same(o) || o->ticking || !isfinite(dt) || dt<0.f)
        return false;
    *switched=false;
    if (o->pending && gContextFade.changed && gContextFade.state==FADER_FADED_OUT &&
        !gContextFade.requestFadeOut) {
        const MarvelStage01Id ticket=o->pending_ticket;
        const MarvelNYNativeContextKind target=o->pending_target;
        if(!ticket||!o->story)return fail(o);
        if(o->pending_is_frontend){
            if(o->story->phase!=MARVEL_NY_STORY_READY||o->story->native_stage||o->story->ticket||o->story->context||
                o->pending_frontend.target!=target||!o->ops->owns_frontend_switch||
                !o->ops->owns_frontend_switch(o->ops->ctx,&o->current,&o->pending_frontend,ticket))return fail(o);
        }else if(o->story->ticket!=ticket||
            (target==MARVEL_NY_NATIVE_ILLUSTRATION&&o->story->phase!=MARVEL_NY_STORY_WAIT_ILLUSTRATION)||
            (target==MARVEL_NY_NATIVE_STAGE&&o->story->phase!=MARVEL_NY_STORY_WAIT_STAGE))return fail(o);
        o->ticking=true;
        MarvelNYNativeCurrentContext actual={0};
        if (!o->ops->switch_active(o->ops->ctx,&o->current,target,ticket) ||
            !o->ops->read_active(o->ops->ctx,&actual) || actual.kind!=target ||
            !actual.actual_context || actual.actual_context==o->current.actual_context) {
            o->ticking=false;return fail(o);
        }
        o->current=actual;
        o->entered_ticket=ticket;
        o->pending=false;o->pending_is_frontend=false;o->pending_ticket=0;
        if (!o->ops->reached_entry(o->ops->ctx,target,ticket,actual.actual_context) ||
            !read_same(o)) {
            o->ticking=false;return fail(o);
        }
        o->ticking=false;
        *switched=true;
        return true; /* old context must not tick again */
    }
    if (o->pending && (gContextFade.requestFadeOut ||
        (gContextFade.state!=FADER_FADING_OUT && gContextFade.state!=FADER_FADED_OUT)))
        return fail(o);
    contextFadeTick(dt);
    return true;
}

void marvel_ny_native_context_retire(MarvelNYNativeContextOwner *o)
{
    if (!o || o->ticking) return;
    memset(o,0,sizeof *o);
}
