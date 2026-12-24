/* HOST actual original media & private conversion receipt verification.
 * Native DVD path is redirected only in this explicit host test to the
 * user-provided actual original OGV. No synthetic native media/input or
 * guest playback claim. Actual native production code uses native DVD. */
#include "marvel_stage01_opening_video_proof_owner.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static const char*source_path;
FILE*tmnx_fopen(const char*path,const char*mode){
    if(!strcmp(path,"D:/Marvel/Videos/MCI_IntroAnimation.ogv")&&!strcmp(mode,"rb"))return fopen(source_path,mode);
    return NULL;
}
static bool retired(void*u,const MarvelStage01OpeningVideoProofOwner*o){return u==o&&o->prepared;}
static bool digest(const char*hex,uint8_t out[32]){
    if(strlen(hex)!=64)return false;
    for(size_t i=0;i<32;++i){
        unsigned v=0;
        for(size_t j=0;j<2;++j){char c=hex[i*2+j];unsigned n;
            if(c>='0'&&c<='9')n=c-'0';else if(c>='a'&&c<='f')n=c-'a'+10;else return false;
            v=v*16+n;
        }out[i]=(uint8_t)v;
    }return true;
}
int main(int argc,char**argv){
    if(argc!=5){fprintf(stderr,"usage: verifier MVOP approved-sha actual-source-OGV actual-native-WAV\n");return 2;}
    source_path=argv[3];uint8_t approved[32];assert(digest(argv[2],approved));
    FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));
    long n=ftell(f);assert(n>0&&n<1024*1024&&!fseek(f,0,SEEK_SET));
    uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
    MarvelStage01OpeningVideoProofOwner owner={0};
    assert(marvel_stage01_opening_video_proof_read(&owner,(MarvelCookedBytes){b,(size_t)n},approved,17));
    assert(owner.source_images==5755&&owner.source_holds==224&&owner.pts[0]==0&&owner.pts[5754]==5978&&
        owner.proof.source_duration_ticks==5979&&owner.proof.audio.frames==4787200&&!owner.source.verified);
    assert(marvel_stage01_opening_video_proof_verify_disc(&owner)&&owner.source.verified);
    f=fopen(argv[4],"rb");assert(f);
    MarvelOriginalPcmProof p=owner.proof.audio;
    assert(marvel_stage01_opening_video_proof_verify_audio(&owner,&p,f)&&ftell(f)==0);
    p.frames--;assert(!marvel_stage01_opening_video_proof_verify_audio(&owner,&p,f));assert(!fclose(f));
    assert(marvel_stage01_opening_video_proof_release(&owner,&owner,retired));
    MarvelStage01OpeningVideoProofOwner bad={0};uint8_t modified[32];
    marvel_source_sha256(b,(size_t)n-1,modified);
    assert(!marvel_stage01_opening_video_proof_read(&bad,(MarvelCookedBytes){b,(size_t)n-1},modified,17));
    memset(&bad,0,sizeof bad);
    size_t first=(size_t)n-5755u*36u;b[first]=1;marvel_source_sha256(b,(size_t)n,modified);
    assert(!marvel_stage01_opening_video_proof_read(&bad,(MarvelCookedBytes){b,(size_t)n},modified,17));
    free(b);
    puts("PASS actual matching decoder native media proof, original OGV + source PCM SHA, truncated and first-PTS mutation rejected (HOST ONLY)");
}
