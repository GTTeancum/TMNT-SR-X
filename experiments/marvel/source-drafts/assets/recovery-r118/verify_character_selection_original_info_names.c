#include "marvel_stage01_character_info.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){assert(argc==16);for(int i=1;i<argc;i++){FILE*f=fopen(argv[i],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));MarvelCookedRoleField*fields=calloc(512,sizeof *fields);MarvelStage01CharacterInfo c={0};assert(fields&&marvel_stage01_character_info_decode((MarvelCookedBytes){b,(size_t)n},i,1,fields,512,&c));printf("%.*s\t%.*s\n",(int)c.internal_name.size,c.internal_name.data,(int)c.animator.size,c.animator.data);free(fields);free(b);}}
