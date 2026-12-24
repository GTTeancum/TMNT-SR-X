/* Host diagnostic only. No original media or audio output; numeric mixer
 * fixture verifies exact source scalar fade and unconsumed queue receipt. */
#define TMNX_NDSP_TEST
#include "ndsp_xbox.c"
#include <assert.h>
#include <stdlib.h>
static void fixture(void)
{
    assert(ndspInit()==0);
    static int16_t input[4096],out[2048*2];
    for(size_t i=0;i<4096;i++)input[i]=4096;
    ndspWaveBuf w={0};
    ndspChnReset(3);ndspChnSetRate(3,48000);ndspChnSetInterp(3,-1);
    assert(tmnxAudioQueuePCM16(3,&w,input,sizeof input,4096,1,false));
    render_stereo(out,128);
    TmnxAudioStats stats0;tmnxAudioSnapshot(&stats0);assert(stats0.frames==128);
    TmnxSourcePCMRelease r={0};
    assert(tmnxAudioScheduleSourcePCMRelease(3,stats0.frames,4096,&r));
    assert(r.begin==1088&&r.target==1152&&!r.released);
    render_stereo(out,1025);
    for(unsigned i=0;i<960;i++)assert(out[i*2]==4096&&out[i*2+1]==4096);
    for(unsigned i=960;i<1024;i++)assert(out[i*2]==(int16_t)((1024-i)*64)&&out[i*2+1]==out[i*2]);
    assert(out[2048]==0&&out[2049]==0);
    assert(tmnxAudioReadSourcePCMRelease(3,&r)&&r.released&&r.rendered_source_frames==1152);
    assert(!ndspChnIsPlaying(3)&&w.status!=NDSP_WBUF_DONE);
    ndspChnWaveBufClear(3);assert(w.status==NDSP_WBUF_DONE);
    ndspExit();puts("source 960 hold +64 ramp; 1152 actual rendered, unread source not falsely DONE");
}

/* Optional actual authorized original PCM numeric comparison. The input
 * is the independently authenticated canonical stereo 48k PCM16 copy;
 * this test never opens an audio endpoint or creates a media file. */
static uint32_t read32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static int16_t sample(const uint8_t*p){return (int16_t)((uint16_t)p[0]|(uint16_t)p[1]<<8);}
static void original(const char*path)
{
    FILE*f=fopen(path,"rb");assert(f);uint8_t head[44];assert(fread(head,1,sizeof head,f)==sizeof head);
    assert(!memcmp(head,"RIFF",4)&&!memcmp(head+8,"WAVEfmt ",8)&&read32(head+16)==16&&read32(head+20)==0x20001u&&read32(head+24)==48000&&
       read32(head+28)==192000&&read32(head+32)==0x100004u&&!memcmp(head+36,"data",4));
    uint32_t count=read32(head+40)/4;assert(count>=4096&&read32(head+40)==count*4&&read32(head+4)==36+count*4);
    assert(!fseek(f,44+(long)(count/2-2048)*4,SEEK_SET));uint8_t input[4096*4];assert(fread(input,1,sizeof input,f)==sizeof input);fclose(f);
    int16_t out[1025*2];assert(ndspInit()==0);ndspWaveBuf w={0};
    ndspChnReset(3);ndspChnSetRate(3,48000);ndspChnSetInterp(3,-1);
    assert(tmnxAudioQueuePCM16(3,&w,input,sizeof input,4096,2,false));
    render_stereo(out,128);TmnxAudioStats stats0;tmnxAudioSnapshot(&stats0);TmnxSourcePCMRelease r={0};
    assert(tmnxAudioScheduleSourcePCMRelease(3,stats0.frames,4096,&r));render_stereo(out,1025);
    unsigned changed=0;
    for(unsigned i=0;i<1024;i++)for(unsigned ch=0;ch<2;ch++){
        int16_t src=sample(input+(size_t)(128+i)*4+2*ch);int16_t expected=i<960?src:(int16_t)(((int32_t)src*(int32_t)(1024-i))>>6);
        assert(out[i*2+ch]==expected);changed+=expected!=src;
    }
    assert(out[2048]==0&&out[2049]==0&&tmnxAudioReadSourcePCMRelease(3,&r)&&r.released&&r.rendered_source_frames==1152&&w.status!=NDSP_WBUF_DONE);
    printf("actual original stereo PCM scalar release: %u samples changed; exact 2048 sample comparison; no emitted media\n",changed);
    ndspChnWaveBufClear(3);ndspExit();
}
int main(int argc,char**argv){assert(argc==1||argc==2);fixture();if(argc==2)original(argv[1]);return 0;}
