/* Host exact source JSON input and independent expected source key list.
 * No runtime static identity or source stream callback simulated. */
#include "marvel_original_manifest_files.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};}
static bool exists(const MarvelOriginalManifestIndex*i,const char*k){bool x=false;assert(marvel_original_manifest_contains(i,k,&x));return x;}
int main(int argc,char**argv){assert(argc==3);MarvelCookedBytes raw=file(argv[1]);MarvelOriginalManifestIndex index={0};assert(marvel_original_manifest_index(raw,"D:/",&index));
assert(index.count==2979&&index.rooted_count==48);
FILE*expected=fopen(argv[2],"rb");assert(expected);char value[512];
for(size_t i=0;i<index.count;i++){assert(fgets(value,sizeof value,expected));size_t n=strlen(value);assert(n&&value[n-1]=='\n');value[n-1]=0;assert(exists(&index,value)&&!strcmp(value,index.text+index.offsets[i]));}
assert(fgetc(expected)==EOF&&!ferror(expected)&&!fclose(expected));
assert(exists(&index,"D:/Content/Global/EngineSettings.zpbn"));
assert(exists(&index,"D:/Content/BG/Prologue/Main01.zxnb")&&exists(&index,"D:/Content/BG/Prologue/Main00.zxnb"));
assert(!exists(&index,"D:/Content/BG/Prologue/Main01.zpbn")&&!exists(&index,"D:/Content/BG/Prologue/Main00.zpbn"));
assert(!exists(&index,"D:/Content/BG/Prologue/Main01.zjson")&&!exists(&index,"D:/Content/BG/Prologue/Main00.zjson"));
assert(!exists(&index,"D:/Content/BG/Prologue/main01.zxnb")&&!exists(&index,"D:/Marvel/BG/Prologue/Main01.zxnb"));
assert(exists(&index,"D:\\Content\\BG\\Prologue\\Main01.zxnb"));
bool out=false;assert(!marvel_original_manifest_contains(&index,"D:/Content/../BG/Prologue/Main01.zxnb",&out));
MarvelOriginalManifestIndex bad={0};assert(!marvel_original_manifest_index((MarvelCookedBytes){raw.data,raw.size-1},"D:/",&bad));
uint8_t*b=malloc(raw.size);assert(b);memcpy(b,raw.data,raw.size);b[0]='[';assert(!marvel_original_manifest_index((MarvelCookedBytes){b,raw.size},"D:/",&bad));free(b);
MarvelOriginalManifestFiles owner={0};assert(!marvel_original_manifest_file_exists(&owner,NULL,1,2,3,"D:/","D:/Content/Global/EngineSettings.zpbn",&out)&&!owner.initialized);
printf("Exact original full manifest source source-order membership %zu, rooted %u, actual named positive/negative/case/physical-vs-logical path and no-root refusal PASS, host only; no source static owner invoked.\n",index.count,index.rooted_count);
marvel_original_manifest_index_release(&index);free((void*)raw.data);}
