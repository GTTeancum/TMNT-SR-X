/* Host-only verification of actual decoder-provided original PCM file and
 * existing native Xbox mixer queue. This is not an event owner, guest
 * capture, or claim of source cutscene/session audio playback. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_pcm_stream.h"
#include <assert.h>
#include <stdlib.h>
static const char*root;
void dataPath(const char*key,char*out,size_t n)
{int used=snprintf(out,n,"%s/%s",root,key);assert(used>0&&(size_t)used<n);}
static bool test_file(void*ctx,const MarvelOriginalPcmProof*p,FILE*f)
{return ctx==p&&f!=NULL;} /* host test input only; stream verifies independent actual SHA */
static bool test_channel(void*ctx,uint64_t generation,int channel)
{return ctx&&generation==1&&channel==2;}
static int nibble(char c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;return -1;}
int main(int argc,char**argv)
{
    assert(argc==7);root=argv[1];
    MarvelOriginalPcmProof proof={.key=argv[2],.source_generation=1,.sample_rate=48000,.channels=atoi(argv[3]),
        .frames=(uint32_t)strtoul(argv[4],NULL,10),.extent=(size_t)strtoul(argv[5],NULL,10)};
    assert(strlen(argv[6])==64);
    for(unsigned i=0;i<32;i++){int a=nibble(argv[6][i*2]),b=nibble(argv[6][i*2+1]);assert(a>=0&&b>=0);proof.sha256[i]=(uint8_t)((a<<4)|b);}
    MarvelOriginalPcmOps ops={.ctx=&proof,.verify_actual_file=test_file,.owns_channel=test_channel};
    static MarvelOriginalPcmStream stream;
    assert(!ndspInit());assert(marvel_original_pcm_open(&stream,&proof,&ops,2,0,proof.frames,false,0,48000,1,1));
    char path[256];dataPath(proof.key,path,sizeof path);FILE*f=fopen(path,"rb");
    assert(f&&fseek(f,(long)stream.data_offset,SEEK_SET)==0);
    int16_t out[512*2];uint8_t raw[512*4];uint32_t position=0;bool playing=true;uint64_t nonzero=0;
    while(position<proof.frames){
        assert(marvel_original_pcm_update(&stream));assert(marvel_original_pcm_is_playing(&stream,&playing)&&playing);
        unsigned n=proof.frames-position<512?proof.frames-position:512;
        assert(fread(raw,proof.channels*2,n,f)==n);render_stereo(out,n);
        for(unsigned i=0;i<n;i++){
            const uint8_t*p=raw+i*proof.channels*2;
            int16_t l=(int16_t)((uint16_t)p[0]|((uint16_t)p[1]<<8));
            int16_t r=proof.channels==2?(int16_t)((uint16_t)p[2]|((uint16_t)p[3]<<8)):l;
            assert(out[2*i]==l&&out[2*i+1]==r);nonzero+=l||r;
        }
        position+=n;
    }
    assert(marvel_original_pcm_update(&stream)&&marvel_original_pcm_is_playing(&stream,&playing)&&!playing&&nonzero);
    marvel_original_pcm_close(&stream);
    /* Diagnostic bounded loop slice on the actual file; not an assertion
     * that this slice is the original event's authored loop region. */
    assert(proof.frames>=7&&marvel_original_pcm_open(&stream,&proof,&ops,2,1,7,true,3,48000,1,1));
    int16_t q[16];assert(!fseek(f,(long)stream.data_offset+proof.channels*2,SEEK_SET));
    assert(fread(raw,proof.channels*2,6,f)==6);render_stereo(q,8);
    for(unsigned i=0;i<8;i++){
        unsigned k=i<6?i:2+i-6;
        const uint8_t*p=raw+k*proof.channels*2;
        int16_t l=(int16_t)((uint16_t)p[0]|((uint16_t)p[1]<<8));
        int16_t r=proof.channels==2?(int16_t)((uint16_t)p[2]|((uint16_t)p[3]<<8)):l;
        assert(q[2*i]==l&&q[2*i+1]==r);
    }
    fclose(f);marvel_original_pcm_close(&stream);ndspExit();
    printf("Verified actual PCM source %s: %u frames, channels=%u, %llu nonzero, exact native host mixer readback; bounded stream storage %zu bytes.\n",
        proof.key,proof.frames,proof.channels,(unsigned long long)nonzero,sizeof stream);
}
