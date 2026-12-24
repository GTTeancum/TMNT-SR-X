/* Host backend test using nonmusical numerical PCM fixtures. Compile with
 * the actual original-video-unit-pcm-clock opt-in native source applied. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    assert(ndspInit()==0);const int ch=3;ndspChnReset(ch);
    ndspChnSetInterp(ch,-1);ndspChnSetRate(ch,48000);ndspChnSetPaused(ch,true);
    ndspWaveBuf a={0},b={0};uint8_t p[8*4],q[5*4];
    for(unsigned i=0;i<8;i++){p[4*i]=(uint8_t)(i+1);p[4*i+1]=0;p[4*i+2]=(uint8_t)(20+i);p[4*i+3]=0;}
    for(unsigned i=0;i<5;i++){q[4*i]=(uint8_t)(i+9);q[4*i+1]=0;q[4*i+2]=(uint8_t)(28+i);q[4*i+3]=0;}
    assert(tmnxAudioQueuePCM16(ch,&a,p,sizeof p,8,2,false));
    assert(tmnxAudioQueuePCM16(ch,&b,q,sizeof q,5,2,false));
    uint64_t frames,start;bool playing;int16_t out[64];
    assert(!tmnxAudioReadUnitPCMProgress(ch,&frames,&playing));
    render_stereo(out,2);
    assert(tmnxAudioStartPCMGroup(&ch,1,&start)&&start==2);
    assert(tmnxAudioReadUnitPCMProgress(ch,&frames,&playing)&&frames==0&&playing);
    render_stereo(out,7);
    assert(tmnxAudioReadUnitPCMProgress(ch,&frames,&playing)&&frames==7&&playing);
    for(unsigned i=0;i<7;i++){assert(out[2*i]==(int)i+1);assert(out[2*i+1]==20+(int)i);}
    render_stereo(out,20);
    assert(tmnxAudioReadUnitPCMProgress(ch,&frames,&playing)&&frames==13&&!playing);
    for(unsigned i=0;i<6;i++){assert(out[2*i]==(int)i+8);assert(out[2*i+1]==27+(int)i);}
    for(unsigned i=6;i<20;i++)assert(!out[2*i]&&!out[2*i+1]);
    render_stereo(out,9);
    assert(tmnxAudioReadUnitPCMProgress(ch,&frames,&playing)&&frames==13&&!playing);
    ndspChnReset(ch);assert(!tmnxAudioReadUnitPCMProgress(ch,&frames,&playing));
    ndspExit();puts("PASS actual native stereo unit PCM output clock: paused 0, real 7, final 13, trailing silence excluded.");
    return 0;
}
