/* HOST source typed actual Popup geometry, isolated numeric text metrics
 * exercise source rectangle truncation; actual live font lease is tested
 * separately in native popup content. No rendered or legal consent claim. */
#include "marvel_stage01_popup_selection_geometry.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool loaded(void*c,uint64_t id,const MarvelFrontendMenu*m){(void)c;return id&&m->source.data;}
static bool ctl(void*c,const MarvelNativeMenuControl*n){(void)c;return n->id&&n->live;}
int main(int argc,char**argv)
{
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,2);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(fread(b,1,n,f)==(size_t)n);fclose(f);
    MarvelFrontendMenu *m=calloc(1,sizeof *m);m->nodes=calloc(128,sizeof *m->nodes);m->fields=calloc(4096,sizeof *m->fields);m->capacity=128;m->field_capacity=4096;
    const char*k="Menu\\Project\\Popup";assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},(MarvelCookedBytes){b,n},m));
    MarvelNativeMenuTree *tree=calloc(1,sizeof *tree);uint64_t seq=10;
    MarvelNativeMenuArtOps art={.owns_loaded_menu=loaded,.init_control_base=ctl,.init_control_derived=ctl,.owns_control=ctl};
    assert(marvel_native_menu_tree_init(tree,m,1,&seq,&art));
    MarvelNativeMenuControl*s=NULL;
    for(size_t i=0;i<tree->count;++i)if(marvel_cooked_string_equals(tree->node[i].source->base.name,"SelectionMenuControl"))s=tree->node+i;
    assert(s);s->x=174;s->y=175;
    MarvelSourcePopupVisual p={.tree=tree,.selected=0,.selected_control=s->id,.ready=true,.selection={.has_selection_offset=true,.selection_offset_x=132}};
    MarvelSourcePopupSelectionMeasure measures[2]={{46.75f,13.5f},{58.5f,14.25f}};MarvelSourcePopupSelectionGeometry g;
    assert(marvel_source_popup_selection_geometry(&p,measures,true,&g));
    assert(g.label_x[0]==174&&g.label_x[1]==306&&g.zone[0][0]==151&&g.zone[0][1]==161&&g.zone[0][3]==13);
    assert(g.cursor_x==94&&g.cursor_y==154&&g.arrow_x==119&&g.arrow_y==167);
    assert(g.cursor_size[2]==120&&g.cursor_size[3]==22&&g.cursor_top==999&&g.cursor_left==24&&g.visible&&g.draw_arrow_over&&g.stretch_middle);
    p.selected=1;assert(marvel_source_popup_selection_geometry(&p,measures,true,&g)&&g.arrow_x==251&&g.cursor_x==220);
    assert(marvel_source_popup_selection_geometry(&p,measures,false,&g)&&!g.visible);
    puts("HOST actual original Popup source tree/child cached offset and selected text zone truncation PASS. Numeric fixture metrics only; no rendering or consent.");
    free(m->nodes);free(m->fields);free(m);free(tree);free(b);return 0;
}
