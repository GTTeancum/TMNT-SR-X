#include "marvel_original_manifest_files.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static bool exists(const MarvelOriginalManifestIndex*m,const char*k){bool x=false;assert(marvel_original_manifest_contains(m,k,&x));return x;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));MarvelOriginalManifestIndex m={0};assert(marvel_original_manifest_index((MarvelCookedBytes){b,(size_t)n},"D:/",&m));
 assert(exists(&m,"D:/Content/Global/pixel.zxnb"));assert(!exists(&m,"D:/Content/Global/pixel.zpbn")&&!exists(&m,"D:/Content/Global/pixel.zjson"));
 assert(exists(&m,"D:/Content/Global/Circle.zxnb"));assert(!exists(&m,"D:/Content/Global/Circle.zpbn")&&!exists(&m,"D:/Content/Global/Circle.zjson"));
 assert(exists(&m,"D:/Content/Global/InputActionSets.zpbn"));assert(exists(&m,"D:/Content/InputActions/Menu.zpbn"));assert(exists(&m,"D:/Content/InputActions/Player.zpbn"));
 puts("Actual original 2979-row manifest Renderer pixel/Circle .zxnb present, .zpbn/.zjson absent; InputActionSets/Menu/Player .zpbn present. Source host membership PASS.");
 marvel_original_manifest_index_release(&m);free(b);
}
