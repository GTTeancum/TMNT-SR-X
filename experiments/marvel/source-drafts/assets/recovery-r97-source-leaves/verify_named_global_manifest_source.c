#include "marvel_original_manifest_files.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static bool exists(const MarvelOriginalManifestIndex*m,const char*k){bool x=false;assert(marvel_original_manifest_contains(m,k,&x));return x;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));MarvelOriginalManifestIndex m={0};assert(marvel_original_manifest_index((MarvelCookedBytes){b,(size_t)n},"D:/",&m));assert(exists(&m,"D:/Content/Global/transparentpixel.zxnb"));assert(!exists(&m,"D:/Content/Global/transparentpixel.zpbn")&&!exists(&m,"D:/Content/Global/transparentpixel.zjson"));assert(exists(&m,"D:/Content/Global/MenuSettings.zpbn")&&!exists(&m,"D:/Content/Global/MenuSettings.zjson"));puts("Exact original manifest named transparentpixel .zxnb present, .zpbn/.zjson absent; MenuSettings .zpbn present/.zjson absent; source pure host membership PASS.");marvel_original_manifest_index_release(&m);free(b);}
