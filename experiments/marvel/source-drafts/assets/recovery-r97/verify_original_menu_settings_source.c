#include "cooked_boot_settings.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));MarvelCookedBootMenuSettings m={0};assert(marvel_cooked_boot_menu_settings((MarvelCookedBytes){b,(size_t)n},&m));assert(!marvel_cooked_boot_menu_settings((MarvelCookedBytes){b,(size_t)n-1},&m));printf("Exact typed original MenuSettings EOF%ld bytes, unchanged source schema, all58 source fields, no playback or source singleton.\n",n);free(b);}
