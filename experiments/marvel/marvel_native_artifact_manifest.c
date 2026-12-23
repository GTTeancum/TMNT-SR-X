#include "marvel_native_artifact_manifest.h"
#include <string.h>

/* Straight SHA-256 integrity of actual native generated assets. This is
 * content validation, not any encryption/license/protection processing. */
typedef struct {uint32_t h[8];uint8_t block[64];size_t used;uint64_t bytes;} Sha;
static uint32_t rot(uint32_t x,unsigned n){return (x>>n)|(x<<(32-n));}
static const uint32_t k[64]={
0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
static void compress(Sha *s){
    uint32_t w[64];
    for(unsigned i=0;i<16;i++){const uint8_t*p=s->block+i*4;w[i]=((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
    for(unsigned i=16;i<64;i++){
        uint32_t a=w[i-15],b=w[i-2];w[i]=w[i-16]+(rot(a,7)^rot(a,18)^(a>>3))+w[i-7]+(rot(b,17)^rot(b,19)^(b>>10));
    }
    uint32_t a=s->h[0],b=s->h[1],c=s->h[2],d=s->h[3],e=s->h[4],f=s->h[5],g=s->h[6],h=s->h[7];
    for(unsigned i=0;i<64;i++){
        uint32_t t1=h+(rot(e,6)^rot(e,11)^rot(e,25))+((e&f)^((~e)&g))+k[i]+w[i];
        uint32_t t2=(rot(a,2)^rot(a,13)^rot(a,22))+((a&b)^(a&c)^(b&c));
        h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
    }
    s->h[0]+=a;s->h[1]+=b;s->h[2]+=c;s->h[3]+=d;s->h[4]+=e;s->h[5]+=f;s->h[6]+=g;s->h[7]+=h;
}
static void hash(const void *data,size_t n,uint8_t out[32]){
    Sha s={.h={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19},.bytes=n};
    const uint8_t*p=data;
    while(n>=64){memcpy(s.block,p,64);compress(&s);p+=64;n-=64;}
    memcpy(s.block,p,n);s.block[n++]=0x80;
    if(n>56){memset(s.block+n,0,64-n);compress(&s);n=0;}
    memset(s.block+n,0,56-n);uint64_t bits=s.bytes*8u;
    for(unsigned i=0;i<8;i++)s.block[63-i]=(uint8_t)(bits>>(i*8));
    compress(&s);
    for(unsigned i=0;i<8;i++)for(unsigned j=0;j<4;j++)out[i*4+j]=(uint8_t)(s.h[i]>>(24-j*8));
}
bool marvel_native_artifact_sha256_file(FILE*f,size_t n,uint8_t out[32])
{
    if(!f||!out||!n||fseek(f,0,SEEK_SET))return false;
    Sha s={.h={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19},.bytes=n};
    uint8_t block[4096];size_t remaining=n;
    while(remaining>=sizeof block){
        if(fread(block,1,sizeof block,f)!=sizeof block)return false;
        for(size_t i=0;i<sizeof block;i+=64){memcpy(s.block,block+i,64);compress(&s);}
        remaining-=sizeof block;
    }
    while(remaining>=64){if(fread(block,1,64,f)!=64)return false;memcpy(s.block,block,64);compress(&s);remaining-=64;}
    if(fread(block,1,remaining,f)!=remaining||fgetc(f)!=EOF||ferror(f))return false;
    memset(s.block,0,sizeof s.block);memcpy(s.block,block,remaining);s.block[remaining++]=0x80;
    if(remaining>56){compress(&s);memset(s.block,0,sizeof s.block);}
    uint64_t bits=s.bytes*8u;
    for(unsigned i=0;i<8;i++)s.block[63-i]=(uint8_t)(bits>>(i*8));
    compress(&s);
    for(unsigned i=0;i<8;i++)for(unsigned j=0;j<4;j++)out[i*4+j]=(uint8_t)(s.h[i]>>(24-j*8));
    return fseek(f,0,SEEK_SET)==0;
}
static uint16_t le16(const uint8_t*p){return (uint16_t)(p[0]|((uint16_t)p[1]<<8));}
static uint32_t le32(const uint8_t*p){return p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
typedef struct {unsigned kind;uint32_t bytes;const uint8_t *key,*digest;size_t keylen;} Entry;
static bool key_ok(const uint8_t*p,size_t n,unsigned kind){
    static const char anim[]="anim/Animations/",stage[]="stage/Level/Scene2d/Level01/";
    if(n<4||kind>1||n>159)return false;
    bool a=n>sizeof anim-1&&!memcmp(p,anim,sizeof anim-1);
    bool st=n>sizeof stage-1&&!memcmp(p,stage,sizeof stage-1);
    if(kind==0?(!a||memcmp(p+n-4,".anm",4)):((!a&&!st)||memcmp(p+n-4,".t3x",4)))return false;
    size_t start=0;
    for(size_t i=0;i<=n;i++){
        if(i==n||p[i]=='/'){
            size_t len=i-start;
            if(!len||(len==1&&p[start]=='.')||(len==2&&!memcmp(p+start,"..",2)))return false;
            start=i+1;
        }else if(p[i]<32||p[i]>126||p[i]==':'||p[i]=='\\')return false;
    }
    return true;
}
static bool next(const uint8_t*b,size_t n,size_t*at,Entry*e){
    if(*at>n||n-*at<40)return false;
    const uint8_t*p=b+*at;size_t klen=le16(p+2);
    if(p[1]||!le32(p+4)||klen>n-*at-40||!key_ok(p+40,klen,p[0]))return false;
    *e=(Entry){p[0],le32(p+4),p+40,p+8,klen};*at+=40+klen;return true;
}
bool marvel_native_artifact_admit(MarvelNativeArtifactManifest *m,const void*raw,size_t n,uint64_t conversion,
    bool (*verify)(void*,uint64_t,const void*,size_t),void*ctx)
{
    if(!m||m->accepted||!raw||n<12||!conversion||!verify||!verify(ctx,conversion,raw,n))return false;
    const uint8_t*b=raw;uint32_t count=le32(b+8);size_t at=12;Entry previous={0};
    if(memcmp(b,"MART",4)||le16(b+4)!=1||le16(b+6)||!count||count>65535)return false;
    for(uint32_t i=0;i<count;i++){
        Entry e;if(!next(b,n,&at,&e))return false;
        if(i){size_t z=e.keylen<previous.keylen?e.keylen:previous.keylen;int cmp=memcmp(previous.key,e.key,z);
            if(cmp>0||(!cmp&&previous.keylen>=e.keylen))return false;}
        previous=e;
    }
    if(at!=n)return false;
    *m=(MarvelNativeArtifactManifest){b,n,count,conversion,true};return true;
}
static bool find(const MarvelNativeArtifactManifest*m,const char*key,unsigned kind,Entry*out){
    if(!m||!m->accepted||!key||!out||!m->manifest)return false;
    size_t n=strlen(key),at=12;
    for(uint32_t i=0;i<m->count;i++){Entry e;if(!next(m->manifest,m->extent,&at,&e))return false;
        if(e.kind==kind&&e.keylen==n&&!memcmp(key,e.key,n)){*out=e;return true;}}
    return false;
}
bool marvel_native_artifact_has(const MarvelNativeArtifactManifest*m,const char*key,unsigned kind)
{Entry e;return find(m,key,kind,&e);}
bool marvel_native_artifact_verify(const MarvelNativeArtifactManifest*m,const char*key,unsigned kind,const void*data,size_t n){
    Entry e;uint8_t digest[32];
    if(!data||!find(m,key,kind,&e)||e.bytes!=n)return false;
    hash(data,n,digest);return !memcmp(e.digest,digest,32);
}
bool marvel_native_artifact_verify_anim(const MarvelNativeArtifactManifest*m,const char*key,const void*data,size_t n,
    const AnimSet*set,bool (*verify_sheet)(void*,const MarvelNativeArtifactManifest*,const char*),void*ctx)
{
    if(!set||set->blob!=data||!set->hdr||!set->strings||!set->sheetNames||!verify_sheet||
       !marvel_native_artifact_verify(m,key,0,data,n))return false;
    for(unsigned i=0;i<set->hdr->sheetCount;i++){
        uint32_t off=set->sheetNames[i];
        if(off>=set->hdr->stringBytes||!memchr(set->strings+off,0,set->hdr->stringBytes-off))return false;
        const char*sheet=set->strings+off;
        if(!marvel_native_artifact_has(m,sheet,1)||!verify_sheet(ctx,m,sheet))return false;
    }
    return true;
}
