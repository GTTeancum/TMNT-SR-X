#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char *p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv)
{
    assert(argc==9);
    const char* names[]={"MainMenu","CharacterSelect","CharacterSelectPanel","Cutscene","MissionSelect","MissionSelectItem","Popup","SpeechBubble"};
    for(unsigned i=0;i<8;++i){
        char key[128];snprintf(key,sizeof key,"Menu\\Project\\%s",names[i]);MarvelCookedBytes k={(const uint8_t*)key,strlen(key)},b=file(argv[i+1]);
        MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(4096,sizeof *m.fields),.capacity=128,.field_capacity=4096};
        assert(m.nodes&&m.fields);
        assert(!marvel_cooked_frontend_menu_read(k,(MarvelCookedBytes){b.data,b.size-1},&m));
        assert(marvel_cooked_frontend_menu_read(k,b,&m));
        printf("%s: roots %zu, original typed controls %zu, fields %zu, exact EOF %zu\n",names[i],m.roots,m.count,m.field_count,b.size);
        if(i==1)for(unsigned j=0;j<4;++j){
            char panel[20];snprintf(panel,sizeof panel,"Panel%u",j);size_t p=marvel_cooked_frontend_named_child(&m,SIZE_MAX,panel);
            assert(p!=SIZE_MAX);const MarvelFrontendField *f=marvel_cooked_frontend_field(&m,p,"MenuPath");
            assert(f&&marvel_cooked_string_equals(f->value.text,"Menu\\Project\\CharacterSelectPanel"));
            size_t s=marvel_cooked_frontend_named_child(&m,p,"Selection");assert(s!=SIZE_MAX);
            assert(marvel_cooked_string_equals(m.nodes[s].base.reader_name,"ParisSerializer.MultiDirectionSelectionMenuControlReadWriter"));
        }
        free(m.nodes);free(m.fields);free((void*)b.data);
    }
    return 0;
}
