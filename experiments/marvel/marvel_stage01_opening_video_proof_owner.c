#include "marvel_stage01_opening_video_proof_owner.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
static const char source_key[]="Videos\\MCI_IntroAnimation";
static const char native_key[]="video/MCI_IntroAnimation.etc";
static const char audio_key[]="video/MCI_IntroAnimation.wav";
static const char decoder[]="Xiph.Org libtheora 1.1 20090822 (Thusnelda)";
static bool fail(MarvelStage01OpeningVideoProofOwner*o){if(o)o->failed=true;return false;}
static bool take(MarvelCookedReader*r,void*out,size_t n){
    MarvelCookedBytes b;if(!marvel_cooked_read_bytes(r,n,&b))return false;memcpy(out,b.data,n);return true;
}
static bool num32(MarvelCookedReader*r,uint32_t*out){
    uint8_t b[4];if(!take(r,b,4))return false;*out=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;return true;
}
static bool num64(MarvelCookedReader*r,uint64_t*out){
    uint32_t lo,hi;if(!num32(r,&lo)||!num32(r,&hi))return false;*out=(uint64_t)lo|((uint64_t)hi<<32);return true;
}
static bool txt(MarvelCookedReader*r,const char*expected){
    uint32_t n;MarvelCookedBytes b;
    return num32(r,&n)&&n==strlen(expected)&&marvel_cooked_read_bytes(r,n,&b)&&!memcmp(b.data,expected,n);
}
static bool digest_nonzero(const uint8_t*d){unsigned bits=0;for(size_t i=0;i<32;i++)bits|=d[i];return bits!=0;}
static bool owns(void*ctx,const MarvelStage01OriginalVideoProof*p){
    MarvelStage01OpeningVideoProofOwner*o=ctx;
    return o&&o->prepared&&!o->failed&&p==&o->proof&&o->pts==p->source_pts&&o->frame_sha==p->frame_sha&&
        p->source_pts_count==o->source_images&&p->frame_sha_count==o->source_images&&
        p->frame_count==o->source_images&&p->source_duration_ticks==o->source_images+o->source_holds&&p->source_generation;
}
bool marvel_stage01_opening_video_proof_read(MarvelStage01OpeningVideoProofOwner*o,
    MarvelCookedBytes b,const uint8_t expected[32],uint64_t generation){
    if(!o||o->prepared||o->failed||!generation||!b.data||!b.size||b.size>1024*1024||!expected)return false;
    uint8_t md[32];marvel_source_sha256(b.data,b.size,md);if(memcmp(md,expected,32))return fail(o);
    MarvelCookedReader r={.bytes=b};uint8_t magic[4];
    uint32_t version,pages,headers,images,holds,outcomes,errors,holes,eos,eof,w,h,fps,vw,vh,pw,ph,fb,frames,rate,channels;
    uint64_t src_extent,native_extent,audio_extent;
    MarvelStage01OriginalVideoProof p={.source_key=source_key,.native_key=native_key,.source_generation=generation};
    if(!take(&r,magic,4)||memcmp(magic,"MVOP",4)||!num32(&r,&version)||version!=1||!txt(&r,source_key)||!txt(&r,decoder)||
       !num32(&r,&pages)||pages!=3917||!num32(&r,&headers)||headers!=3||!num32(&r,&images)||images!=5755||
       !num32(&r,&holds)||holds!=224||!num32(&r,&outcomes)||outcomes!=images+holds||outcomes!=5979||
       !num32(&r,&errors)||errors||!num32(&r,&holes)||holes||!num32(&r,&eos)||eos!=1||!num32(&r,&eof)||eof!=1||
       !num64(&r,&src_extent)||src_extent!=153718178||!take(&r,p.source_sha,32)||!digest_nonzero(p.source_sha)||
       !num32(&r,&w)||w!=1920||!num32(&r,&h)||h!=1080||!num32(&r,&fps)||fps!=60||
       !txt(&r,native_key)||!num64(&r,&native_extent)||!take(&r,p.native_sha,32)||!digest_nonzero(p.native_sha)||
       !num32(&r,&vw)||vw!=480||!num32(&r,&vh)||vh!=270||!num32(&r,&pw)||pw!=480||!num32(&r,&ph)||ph!=272||
       !num32(&r,&fb)||fb!=pw/8*(ph/8)*32||native_extent!=sizeof(VideoHeader)+(uint64_t)images*fb||
       !txt(&r,audio_key)||!num64(&r,&audio_extent)||audio_extent!=44+(uint64_t)4787200*4||
       !take(&r,p.audio.sha256,32)||!digest_nonzero(p.audio.sha256)||!num32(&r,&frames)||frames!=4787200||
       !num32(&r,&rate)||rate!=48000||!num32(&r,&channels)||channels!=2)return fail(o);
    if(r.at>b.size||b.size-r.at!=(size_t)images*36u)return fail(o);
    o->pts=calloc(images,sizeof *o->pts);o->frame_sha=calloc(images,sizeof *o->frame_sha);
    if(!o->pts||!o->frame_sha)goto bad;
    for(uint32_t i=0;i<images;i++){
        if(!num32(&r,o->pts+i)||o->pts[i]>=outcomes||(!i?o->pts[i]!=0:o->pts[i]<=o->pts[i-1])||
           !take(&r,o->frame_sha[i],32)||!digest_nonzero(o->frame_sha[i]))goto bad;
    }
    if(r.at!=b.size)goto bad;
    p.source_extent=src_extent;p.native_extent=native_extent;p.source_width=w;p.source_height=h;p.fps=fps;
    p.frame_count=images;p.source_pts=o->pts;p.source_pts_count=images;p.source_duration_ticks=outcomes;
    p.visible_width=(uint16_t)vw;p.visible_height=(uint16_t)vh;p.padded_width=(uint16_t)pw;p.padded_height=(uint16_t)ph;
    p.frame_bytes=fb;p.frame_sha=(const uint8_t(*)[32])o->frame_sha;p.frame_sha_count=images;p.exact_complete_source_pts=true;
    p.audio.key=audio_key;p.audio.extent=(size_t)audio_extent;p.audio.source_generation=generation;
    p.audio.frames=frames;p.audio.sample_rate=rate;p.audio.channels=channels;
    o->proof=p;o->source_pages=pages;o->source_headers=headers;o->source_images=images;o->source_holds=holds;
    memcpy(o->manifest_sha,md,32);o->prepared=true;return owns(o,&o->proof);
bad:
    free(o->pts);free(o->frame_sha);o->pts=NULL;o->frame_sha=NULL;return fail(o);
}
bool marvel_stage01_opening_video_proof_verify_disc(MarvelStage01OpeningVideoProofOwner*o){
    if(!o||!owns(o,&o->proof)||o->source.verified||o->source.failed)return false;
    return marvel_stage01_original_video_source_verify(&o->source,&o->proof,o,owns)||fail(o);
}
bool marvel_stage01_opening_video_proof_prepare_disc(MarvelStage01OpeningVideoProofOwner*o,
    const char*key,const uint8_t sha[32],uint64_t g){
    if(!o||!key||strcmp(key,"manifest/OriginalOpeningVideo.mvop"))return false;
    size_t n=0;void*b=dataReadFile(key,&n);
    bool ok=b&&n&&marvel_stage01_opening_video_proof_read(o,(MarvelCookedBytes){b,n},sha,g);
    free(b);return ok&&marvel_stage01_opening_video_proof_verify_disc(o);
}
bool marvel_stage01_opening_video_proof_owns_audio(const MarvelStage01OpeningVideoProofOwner*o,const MarvelOriginalPcmProof*p){
    if(!o||!o->prepared||o->failed||!o->source.verified||o->source.failed||o->source.proof!=&o->proof||!p||!p->key)return false;
    const MarvelOriginalPcmProof*e=&o->proof.audio;
    return !strcmp(p->key,e->key)&&p->source_generation==e->source_generation&&p->frames==e->frames&&
        p->sample_rate==e->sample_rate&&p->channels==e->channels&&p->extent==e->extent&&!memcmp(p->sha256,e->sha256,32);
}
bool marvel_stage01_opening_video_proof_verify_audio(const MarvelStage01OpeningVideoProofOwner*o,const MarvelOriginalPcmProof*p,FILE*f){
    if(!marvel_stage01_opening_video_proof_owns_audio(o,p)||!f)return false;
    uint8_t*b=malloc(65536),h[32];MarvelSourceSHA256 s={0};
    bool ok=b&&!fseek(f,0,SEEK_SET)&&marvel_source_sha256_begin(&s);
    size_t at=0;
    while(ok&&at<p->extent){
        size_t n=p->extent-at<65536?p->extent-at:65536;
        ok=fread(b,1,n,f)==n&&!ferror(f)&&marvel_source_sha256_append(&s,b,n);
        at+=n;
    }
    if(ok)ok=fgetc(f)==EOF&&feof(f)&&!ferror(f)&&marvel_source_sha256_end(&s,h)&&!memcmp(h,p->sha256,32);
    if(fseek(f,0,SEEK_SET))ok=false;
    free(b);return ok;
}
bool marvel_stage01_opening_video_proof_release(MarvelStage01OpeningVideoProofOwner*o,
    void*a,bool(*retired)(void*,const MarvelStage01OpeningVideoProofOwner*)){
    if(!o||!o->prepared||!retired||!retired(a,o))return false;
    free(o->pts);free(o->frame_sha);memset(o,0,sizeof *o);return true;
}
