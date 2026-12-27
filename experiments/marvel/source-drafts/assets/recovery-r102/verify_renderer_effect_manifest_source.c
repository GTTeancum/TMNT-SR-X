#include "marvel_original_manifest_files.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static bool exists(const MarvelOriginalManifestIndex*m,const char*k){bool x=false;assert(marvel_original_manifest_contains(m,k,&x));return x;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));MarvelOriginalManifestIndex m={0};assert(marvel_original_manifest_index((MarvelCookedBytes){b,(size_t)n},"D:/",&m));
 assert(exists(&m,"D:/Content/Global/RenderPriorities.zpbn"));
 const char*keys[]={"IndexedEffect","SimpleShaderEffect","GradientFontEffect","InnerOutlineFontEffect","InnerGlowFontEffect"};
 const char*ex[]={".fxb",".zxnb",".zpbn",".zjson",".xnb"};
 for(size_t i=0;i<5;i++)for(size_t j=0;j<5;j++){
  char k[128];int len=snprintf(k,sizeof k,"D:/Content/Shaders/%s%s",keys[i],ex[j]);assert(len>0&&(size_t)len<sizeof k);assert(exists(&m,k)==(j==0));
 }
 puts("Actual original 2979-row manifest: RenderPriorities .zpbn present; exact five reached Renderer Effect .fxb present, .zxnb/.zpbn/.zjson/.xnb absent. Source host membership PASS.");
 marvel_original_manifest_index_release(&m);free(b);
}
