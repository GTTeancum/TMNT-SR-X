#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));size_t n=ftell(f);rewind(f);unsigned char*b=malloc(n);assert(b&&fread(b,1,n,f)==n);fclose(f);
 MarvelFrontendNode nodes[128];MarvelFrontendField fields[2048];MarvelFrontendMenu m={.nodes=nodes,.fields=fields,.capacity=128,.field_capacity=2048};
 const char*k="Menu\\Project\\MultiplayerDash";MarvelCookedBytes key={(const uint8_t*)k,strlen(k)};
 assert(marvel_cooked_frontend_menu_read(key,(MarvelCookedBytes){b,n},&m)&&m.count==41&&m.roots==3);
 size_t edit=SIZE_MAX;
 for(size_t i=0;i<m.count;i++){
    if(marvel_cooked_string_equals(nodes[i].base.reader_name,"ParisSerializer.TextEditControlReadWriter")){assert(edit==SIZE_MAX);edit=i;}
    const MarvelFrontendField*a=marvel_cooked_frontend_field(&m,i,"AnimationPath");
    if(a)printf("actual source animation %.*s\n",(int)a->value.text.size,a->value.text.data);
 }
 assert(edit!=SIZE_MAX&&marvel_cooked_string_equals(nodes[edit].base.name,"LobbyCodeInput")&&nodes[edit].field_count==15);
 const MarvelFrontendField*max=marvel_cooked_frontend_field(&m,edit,"MaxCharacters"),*min=marvel_cooked_frontend_field(&m,edit,"MinCharacters");
 assert(max&&min&&max->kind==MARVEL_FRONTEND_I32&&min->kind==MARVEL_FRONTEND_I32);
 printf("actual MultiDash source %zu controls/%zu fields, TextEdit exact max=%d min=%d\n",m.count,m.field_count,max->value.i[0],min->value.i[0]);
 for(size_t j=0;j<n;j++)assert(!marvel_cooked_frontend_menu_read(key,(MarvelCookedBytes){b,j},&m));
 free(b);puts("all truncated source prefixes refused");return 0;
}
