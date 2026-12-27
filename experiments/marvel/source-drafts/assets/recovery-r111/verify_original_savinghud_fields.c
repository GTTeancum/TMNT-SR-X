#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)s,sizeof(s)-1}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));MarvelFrontendMenu m={.nodes=calloc(8,sizeof *m.nodes),.fields=calloc(32,sizeof *m.fields),.capacity=8,.field_capacity=32};assert(m.nodes&&m.fields&&marvel_cooked_frontend_menu_read(B("Menu\\Project\\SavingHUD"),(MarvelCookedBytes){b,(size_t)n},&m)&&m.count==1);
 MarvelFrontendNode*r=m.nodes;printf("SaveIcon source pos%g,%g,%g active%d children%zu\n",r->base.x,r->base.y,r->base.z,r->base.starts_active,r->child_count);
 for(size_t i=0;i<r->field_count;i++){const MarvelFrontendField*x=m.fields+r->first_field+i;printf("%s ",x->name);switch(x->kind){case MARVEL_FRONTEND_ANIMATION_TEXTURE:case MARVEL_FRONTEND_ANIMATION:case MARVEL_FRONTEND_STRING:printf("len%zu",x->value.text.size);break;case MARVEL_FRONTEND_FLAG:printf("%d",x->value.flag);break;case MARVEL_FRONTEND_F32:printf("%g",x->value.f[0]);break;case MARVEL_FRONTEND_I32:printf("%d",x->value.i[0]);break;case MARVEL_FRONTEND_RGBA:printf("%u,%u,%u,%u",x->value.color.rgba[0],x->value.color.rgba[1],x->value.color.rgba[2],x->value.color.rgba[3]);break;default:assert(0);}puts("");}
 free(m.nodes);free(m.fields);free(b);}
