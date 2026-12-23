/* Host unit verification of opt-in TANM v4 semantics. Mock typed handler/
 * audio provider below is only a test fixture, not a product resource owner.
 * Real original assets are verified independently by native readback and the
 * product must bind actual source-aware handlers before reached clips. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "animdata.h"

static const char strs[]="Idle\0Loop\0Hold\0first\0once\0custom\0sound";
static const TanmHeader hdr={.magic=TANM_MAGIC,.version=TANM_MARVEL_VERSION,
    .variantCount=1,.animCount=3,.frameCount=5,.msgCount=4,.stringBytes=sizeof strs};
static const TanmAnim clips[]={
    {.name=0,.firstFrame=0,.frameCount=1},
    {.name=5,.firstFrame=1,.frameCount=3},
    {.name=10,.firstFrame=4,.frameCount=1,.flags=TANM_ANIM_CYCLE_ON_LAST_FRAME},
};
static const TanmFrame frames[]={
    {.duration=.1f},
    {.duration=.1f,.msgFirst=0,.msgCount=1},
    {.duration=.1f,.msgFirst=1,.msgCount=3},
    {.duration=.1f,.msgFirst=4},
    {.duration=.1f,.msgFirst=4}
};
static const TanmMsg msgs[]={
    {TANM_MSG_EVENT,15},
    {TANM_MSG_EVENT,21},
    {TANM_MSG_MARVEL_CUSTOM,26},
    {TANM_MSG_SOUND,33},
};
static const TanmMarvelClipMeta loopmeta[]={{0},{1},{0}};
static const TanmMarvelMsgMeta msgmeta[]={
    {TANM_MARVEL_MSG_ONLY_ONCE,0},
    {TANM_MARVEL_MSG_ONLY_ONCE,0},
    {0,-123456789}, /* test exact full signed typed payload representation */
    {0,0}
};
static const AnimSet set={.hdr=&hdr,.anims=clips,.frames=frames,.strings=strs,.msgs=msgs,
    .marvelClipMeta=loopmeta,.marvelMsgMeta=msgmeta};
typedef struct {
    bool enabled,available;
    unsigned first,once,typed;
} Fixture;
static unsigned played;
static int audio_find(const char* s){return strcmp(s,"sound")==0?7:-1;}
static bool audio_looped(int i){assert(i==7);return true;}
static void audio_play(int i){assert(i==7);played++;}
static const AudioHooks mockAudio={.find=audio_find,.isLooped=audio_looped,.play=audio_play};
static bool gate(void* ctx,const Animator* a,bool* enabled){
    (void)a;Fixture* f=ctx;*enabled=f->enabled;return f->available;
}
static bool ready(void* ctx,const Animator* a,const AnimSet* origin,uint32_t kind,int32_t custom,const char* name){
    (void)a;Fixture* f=ctx;
    if(!f->available||origin!=&set)return false;
    switch(kind){
    case TANM_MSG_EVENT:return custom==0&&(!strcmp(name,"first")||!strcmp(name,"once"));
    case TANM_MSG_MARVEL_CUSTOM:return custom==-123456789&&!strcmp(name,"custom");
    case TANM_MSG_SOUND:return custom==0&&!strcmp(name,"sound");
    }
    return false;
}
static bool deliver(void* ctx,const Animator* a,const AnimSet* origin,uint32_t kind,int32_t custom,const char* name){
    assert(ready(ctx,a,origin,kind,custom,name));
    Fixture* f=ctx;
    if(kind==TANM_MSG_MARVEL_CUSTOM)f->typed++;
    else if(!strcmp(name,"first"))f->first++;
    else if(!strcmp(name,"once"))f->once++;
    else assert(false);
    return true;
}

static bool empty_sound_ready(void* ctx,const Animator* a,const AnimSet* origin,uint32_t kind,int32_t custom,const char* name){
    (void)ctx;return a&&origin==a->set&&kind==TANM_MSG_SOUND&&custom==0&&!*name;
}
static void parse_one_fixture(unsigned which){
    /* Independent minimal exact extension bytes. Refuse bad metadata,
     * missing extent, wrong kind/attribute and unsupported loop. */
    const char names[]="Idle\0typed";
    TanmHeader h={.magic=TANM_MAGIC,.version=TANM_MARVEL_VERSION,.variantCount=1,
        .animCount=1,.frameCount=1,.msgCount=1,.stringBytes=sizeof names};
    TanmFrameImage image={.pieceFirst=TANM_NONE};
    TanmAnim anim={.name=0,.firstFrame=0,.frameCount=1};
    TanmFrame frame={.duration=.1f,.msgCount=1};
    TanmMsg msg={TANM_MSG_MARVEL_CUSTOM,5};
    TanmMarvelClipMeta loop={0};
    TanmMarvelMsgMeta meta={TANM_MARVEL_MSG_ONLY_ONCE,-123456789};
    unsigned omit=0;
    if(which==1)loop.loopFrame=1;
    if(which==2)meta.flags=2;
    if(which==3)msg.kind=TANM_MSG_EVENT;
    if(which==4)omit=1;
    if(which==5)msg.data=sizeof names;
    const size_t bytes=sizeof h+sizeof image+sizeof anim+sizeof frame+sizeof msg+
                       sizeof loop+sizeof meta+sizeof names;
    uint8_t* blob=malloc(bytes);assert(blob);uint8_t* p=blob;
#define PUT(x) do {memcpy(p,&(x),sizeof(x));p+=sizeof(x);}while(0)
    PUT(h);PUT(image);PUT(anim);PUT(frame);PUT(msg);PUT(loop);PUT(meta);PUT(names);
#undef PUT
    assert((size_t)(p-blob)==bytes);
    AnimSet parsed;
    bool ok=animDataParse(&parsed,blob,bytes-omit);
    assert(ok==(which==0));
    if(ok){
        assert(parsed.marvelClipMeta[0].loopFrame==0);
        assert(parsed.marvelMsgMeta[0].flags==TANM_MARVEL_MSG_ONLY_ONCE);
        assert(parsed.marvelMsgMeta[0].customType==-123456789);
        assert(parsed.msgs[0].kind==TANM_MSG_MARVEL_CUSTOM);
        assert(!strcmp(animString(&parsed,parsed.msgs[0].data),"typed"));
        animDataFree(&parsed);
    }
}

int main(void){
    for(unsigned i=0;i<6;i++)parse_one_fixture(i);
    gAudioHooks=&mockAudio;
    Fixture f={.enabled=true,.available=true};
    const AnimMarvelMessageOps ops={.ctx=&f,.gate=gate,.canDeliver=ready,.deliver=deliver};
    Animator a;animatorInit(&a,&set);
    assert(animatorBindMarvelMessages(&a,&ops));
    assert(animatorRequireMarvelClip(&a,1)&&!f.first&&!f.once&&!f.typed&&!played);
    animatorSetAnim(&a,1);
    assert(a.frame==0&&f.first==1&&!a.marvelLoopedOnce);
    animatorTick(&a,.2f);
    assert(a.frame==1&&f.once==1&&f.typed==1&&played==1&&a.marvelLoopingSound==7);
    animatorTick(&a,.2f);
    assert(a.frame==2&&played==2);
    animatorTick(&a,.2f);
    assert(a.finished&&a.frame==2&&a.marvelLoopedOnce&&played==3);
    animatorTick(&a,.2f);
    assert(!a.finished&&a.frame==1&&f.once==1&&f.typed==2&&played==5);
    animatorReplay(&a);
    assert(a.frame==0&&a.marvelLoopedOnce&&f.first==1&&a.marvelLoopingSound==7);
    animatorReset(&a);
    assert(a.frame==0&&!a.marvelLoopedOnce&&a.marvelLoopingSound<0&&f.first==1);
    animatorTick(&a,.2f);
    assert(a.frame==1&&f.once==2&&f.typed==3&&played==6);
    a.reversed=true;animatorSetFrame(&a,0);
    animatorTick(&a,.2f);assert(a.finished&&a.marvelLoopedOnce);
    animatorTick(&a,.2f);assert(a.frame==2); /* reverse wraps last, not LoopFrame */
    animatorSetAnim(&a,2);
    assert(!a.marvelLoopedOnce&&a.marvelLoopingSound<0);
    animatorTick(&a,.2f);assert(a.paused&&a.finished&&!a.marvelLoopedOnce);

    Animator unowned;animatorInit(&unowned,&set);
    assert(!animatorRequireMarvelClip(&unowned,1));
    animatorSetAnim(&unowned,1);
    assert(animatorMarvelMessageFault(&unowned)&&!animatorBindMarvelMessages(&unowned,&ops));

    f.enabled=false;
    Animator gated;animatorInit(&gated,&set);assert(animatorBindMarvelMessages(&gated,&ops));
    animatorSetAnim(&gated,1);assert(!animatorMarvelMessageFault(&gated)&&f.first==1);
    f.enabled=true;
    Animator muted;animatorInit(&muted,&set);assert(animatorBindMarvelMessages(&muted,&ops));
    muted.audioOff=true;const unsigned audio_before=played;
    animatorSetAnim(&muted,1);animatorTick(&muted,.2f);
    assert(f.first==2&&f.once==3&&f.typed==4&&played==audio_before);

    /* Exact serialized empty SoundFilename is original SoundID -1, not an unavailable nonempty asset. */
    TanmMsg empty_msgs[4];memcpy(empty_msgs,msgs,sizeof empty_msgs);
    TanmFrame empty_frames[5];memcpy(empty_frames,frames,sizeof empty_frames);
    empty_msgs[3].data=sizeof strs-1;empty_frames[2].msgFirst=3;empty_frames[2].msgCount=1;
    empty_frames[1].msgCount=0;
    AnimSet empty_set=set;empty_set.msgs=empty_msgs;empty_set.frames=empty_frames;
    const AnimMarvelMessageOps empty_ops={.ctx=&f,.gate=gate,.canDeliver=empty_sound_ready,.deliver=deliver};
    Animator empty;animatorInit(&empty,&empty_set);gAudioHooks=NULL;
    assert(animatorBindMarvelMessages(&empty,&empty_ops)&&animatorRequireMarvelClip(&empty,1));
    animatorSetAnim(&empty,1);animatorTick(&empty,.2f);
    assert(empty.frame==1&&!animatorMarvelMessageFault(&empty)&&empty.marvelLoopingSound<0&&played==audio_before);
    gAudioHooks=&mockAudio;

    /* Stock v3 forward-wrap path is unchanged and requires no v4 owner. */
    TanmHeader v3hdr=hdr;v3hdr.version=TANM_VERSION;
    AnimSet stock=set;stock.hdr=&v3hdr;stock.marvelClipMeta=NULL;stock.marvelMsgMeta=NULL;
    Animator old;animatorInit(&old,&stock);old.audioOff=true;
    animatorSetAnim(&old,1);for(int i=0;i<4;i++)animatorTick(&old,.2f);
    assert(old.frame==0&&!old.marvelLoopedOnce&&!animatorMarvelMessageFault(&old));
    puts("v4 bounds, exact typed custom/once/loop, audio refresh, original reset/replay/reverse/hold, v3 behavior PASS");
    return 0;
}

