#include "marvel_cooked_animator_palette_source.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));MarvelCookedAnimatorPaletteSource s={0};assert(marvel_cooked_animator_palette_source_read((MarvelCookedBytes){b,(size_t)n},&s));printf("exact EOF %ld clips%zu frames%zu messages%zu palettes%zu base%zu textures%zu shaderPalette %.*s\n",n,s.clip_count,s.frame_count,s.message_count,s.palette_count,s.base_texture_count,s.texture_count,(int)s.shader_palette.size,s.shader_palette.data);for(size_t i=0;i<s.texture_count;i++)printf("texture %.*s\n",(int)s.texture_names[i].size,s.texture_names[i].data);marvel_cooked_animator_palette_source_release(&s);free(b);}
