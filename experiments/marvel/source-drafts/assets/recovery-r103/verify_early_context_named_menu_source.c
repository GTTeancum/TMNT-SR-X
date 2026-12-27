#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==3);FILE*f=fopen(argv[2],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
 const char*k=argv[1];MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(8192,sizeof *m.fields),.capacity=128,.field_capacity=8192};
 assert(m.nodes&&m.fields&&marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},(MarvelCookedBytes){b,(size_t)n},&m));
 printf("roots%zu nodes%zu fields%zu EOF %ld\n",m.roots,m.count,m.field_count,n);
 const char*names[]={"AnimationPath","StartAnim","TexturePath","MenuPath","CursorAnim","CursorAnimID","OffCursorAnim","ScrollArrowAnimationPath","ScrollArrowPath","ScrollThumbPath","BoxTexturePath","MoreArrowPath"};
 for(size_t i=0;i<m.count;i++){
  MarvelFrontendNode*r=m.nodes+i;printf("%zu parent=",i);if(r->parent==SIZE_MAX)printf("root");else printf("%zu",r->parent);
  printf(" %.*s %.*s",(int)r->base.reader_name.size,r->base.reader_name.data,(int)r->base.name.size,r->base.name.data);
  for(size_t j=0;j<sizeof(names)/sizeof(names[0]);j++){const MarvelFrontendField*x=marvel_cooked_frontend_field(&m,i,names[j]);if(x&&x->value.text.size)printf(" %s='%.*s'",names[j],(int)x->value.text.size,x->value.text.data);}
  puts("");
 }
 free(m.nodes);free(m.fields);free(b);
}
