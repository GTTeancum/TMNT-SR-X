/* Real private host bytes and existing Xbox decoder. No native GPU import or
 * source owner fixture pretending to bind the root. */
#include "marvel_prologue_first_static_backing.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern bool tmnxTextureDecompress(const uint8_t*,size_t,uint8_t*,size_t);
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};}
static MarvelCookedBytes key(unsigned i){const char*k=marvel_prologue_first_static_key(i);return(MarvelCookedBytes){(const uint8_t*)k,strlen(k)};}
int main(int argc,char**argv){assert(argc==6);MarvelCookedBytes r=file(argv[1]),p=file(argv[2]),raw[2]={file(argv[3]),file(argv[4])},sheet=file(argv[5]);
assert(marvel_prologue_first_static_metadata(r,p));unsigned row=2;
for(unsigned i=0;i<2;i++){assert(marvel_prologue_first_static_source(key(i),raw[i],&row)&&row==i);assert(!marvel_prologue_first_static_source(key(1-i),raw[i],&row));assert(!marvel_prologue_first_static_source(key(i),(MarvelCookedBytes){raw[i].data,raw[i].size-1},&row));}
uint8_t*tmp=malloc(p.size);assert(tmp);memcpy(tmp,p.data,p.size);tmp[4]^=1;assert(!marvel_prologue_first_static_metadata(r,(MarvelCookedBytes){tmp,p.size}));free(tmp);
assert(!marvel_prologue_first_static_metadata((MarvelCookedBytes){r.data,r.size-1},p));
assert(!marvel_prologue_first_static_metadata(r,(MarvelCookedBytes){p.data,p.size-1}));
MarvelPrologueFirstStaticBacking b={0};assert(!marvel_prologue_first_static_prepare(&b,NULL,r,p,1)&&!b.prepared&&!b.sheet.data);
assert(sheet.size==81569&&sheet.data[3]==7&&!sheet.data[4]);size_t off=5+12*(sheet.data[0]+256u*sheet.data[1]);assert(off<sheet.size);
uint8_t*decoded=malloc(1048576);assert(decoded&&tmnxTextureDecompress(sheet.data+off,sheet.size-off,decoded,1048576));
unsigned top=0;for(size_t i=0;i<1048576;i++)if(decoded[i]>top)top=decoded[i];assert(top==193);
uint8_t hash[32];marvel_source_sha256(sheet.data,sheet.size,hash);const uint8_t expected[]={0x7e,0x07,0x9a,0x1c,0x73,0x17,0x70,0x58,0xa6,0xf4,0x9b,0x9d,0xf0,0xaa,0xf6,0x4d,0xb9,0x20,0xa8,0x15,0x3a,0xbc,0x08,0x52,0x16,0x8c,0x01,0xda,0x71,0x89,0x04,0xfb};assert(!memcmp(hash,expected,32));
printf("Exact named source raw pair, existing R87 receipt and palette, geometry and actual Xbox host native decoder top index%u PASS; no root owner, import, lease or render invoked.\n",top);
free(decoded);free((void*)r.data);free((void*)p.data);free((void*)raw[0].data);free((void*)raw[1].data);free((void*)sheet.data);}
