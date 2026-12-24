#include "cooked_stage01_frontend_menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**v){
 if(argc!=3)return 1;
 FILE*f=fopen(v[2],"rb");if(!f)return 2;fseek(f,0,2);long n=ftell(f);rewind(f);unsigned char*p=malloc(n);if(!p||fread(p,1,n,f)!=(size_t)n)return 3;fclose(f);
 MarvelFrontendMenu m={.nodes=calloc(128,sizeof*m.nodes),.fields=calloc(4096,sizeof*m.fields),.capacity=128,.field_capacity=4096};
 if(!marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)v[1],strlen(v[1])},(MarvelCookedBytes){p,n},&m))return 4;
 for(size_t i=0;i<m.count;++i){const MarvelFrontendNode*a=m.nodes+i;printf("%zu parent=%zu active=%d XY=(%g,%g) %.*s %.*s\n",i,a->parent,a->base.starts_active,a->base.x,a->base.y,(int)a->base.reader_name.size,a->base.reader_name.data,(int)a->base.name.size,a->base.name.data);}
 return 0;
}
