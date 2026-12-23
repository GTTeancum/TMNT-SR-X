/* HOST ONLY actual source MainMenu typed tree and visual source state. */
#include "marvel_stage01_source_frontend_visual.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes bytes(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool loaded(void*c,uint64_t i,const MarvelFrontendMenu*m){(void)c;return i&&m->source.data;}
static bool control(void*c,const MarvelNativeMenuControl*n){(void)c;return n->id&&n->live;}
static const MarvelNativeMenuControl *by_name(const MarvelNativeMenuTree*t,const char*name)
{for(size_t i=0;i<t->count;++i)if(marvel_cooked_string_equals(t->node[i].source->base.name,name))return t->node+i;return NULL;}
int main(int argc,char**argv)
{
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
    uint8_t*s=malloc(n);assert(s&&fread(s,1,n,f)==(size_t)n);fclose(f);
    MarvelFrontendMenu *m=calloc(1,sizeof *m);m->nodes=calloc(128,sizeof *m->nodes);m->fields=calloc(4096,sizeof *m->fields);m->capacity=128;m->field_capacity=4096;
    assert(marvel_cooked_frontend_menu_read(bytes("Menu\\Project\\MainMenu"),(MarvelCookedBytes){s,n},m));
    MarvelNativeMenuTree *tree=calloc(1,sizeof *tree);uint64_t seq=1;
    MarvelNativeMenuArtOps art={.owns_loaded_menu=loaded,.init_control_base=control,.init_control_derived=control,.owns_control=control};
    assert(marvel_native_menu_tree_init(tree,m,1,&seq,&art));
    MarvelSourceFrontendTitle t={0};assert(marvel_source_frontend_title_visual(&t,tree,bytes("1.0.0.12208")));
    assert(by_name(tree,"TitleScreen")->visible&&!by_name(tree,"MainMenuGroup")->visible&&!by_name(tree,"RightPanel")->visible);
    assert(marvel_source_frontend_title_tick(&t,1)&&t.press.color>>24==255);
    assert(marvel_source_frontend_title_tick(&t,0)&&t.press.color>>24<255);
    assert(t.fade.color==0&&t.version.text_override.size==11);
    puts("HOST actual MainMenu title source tree flags, actual version override, source alpha and transparent fade PASS. No guest or legal consent.");
    free(tree);free(m->nodes);free(m->fields);free(m);free(s);return 0;
}
