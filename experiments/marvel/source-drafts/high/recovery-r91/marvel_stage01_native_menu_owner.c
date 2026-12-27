#include "marvel_stage01_native_menu_owner.h"
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static bool fail(MarvelNativeHeroGrid *g){if(g)g->failed=true;return false;}
MarvelNativeMenuControl *marvel_native_menu_control(MarvelNativeMenuTree *t,uint64_t id)
{
    if(!t||!t->live||t->failed||!id)return NULL;
    for(size_t i=0;i<t->count;++i)if(t->node[i].id==id&&t->node[i].live)return t->node+i;
    return NULL;
}
static bool init_node(MarvelNativeMenuTree *t,size_t i,const MarvelNativeMenuArtOps *o)
{
    MarvelNativeMenuControl *c=t->node+i;
    /* GameMenu.Init #14013 forward roots, virtual MenuObject.Init #14081
     * base GameObject2d.Init then children SetParent+Init in order, followed
     * by source concrete control remainder (including nested submenu). */
    if(!o->init_control_base(o->ctx,c))return false;
    for(size_t k=i+1;k<t->count;++k)
        if(t->node[k].parent==c->id&&!init_node(t,k,o))return false;
    return o->init_control_derived(o->ctx,c)&&o->owns_control(o->ctx,c);
}
bool marvel_native_menu_tree_construct(MarvelNativeMenuTree *t,const MarvelFrontendMenu *m,uint64_t content,
    uint64_t *serial,const MarvelNativeMenuArtOps *o)
{
    if(!t||t->id||!m||!m->source.data||!m->count||m->count>MARVEL_NATIVE_MENU_NODES||!content||!serial||
        !o||(!o->allocate_source_identity&&*serial>UINT64_MAX-(m->count+1))||!o->owns_loaded_menu||!o->init_control_base||!o->init_control_derived||!o->owns_control||
        !o->owns_loaded_menu(o->ctx,content,m))return false;
    uint64_t id=0;if(o->allocate_source_identity){if(!o->allocate_source_identity(o->ctx,&id)||!id)return false;}else id=++*serial;
    *t=(MarvelNativeMenuTree){.id=id,.content_owner=content,.typed=m,.count=m->count,.constructing_source=true};
    for(size_t i=0;i<m->count;++i){
        const MarvelFrontendNode *n=m->nodes+i;
        if(n->parent!=SIZE_MAX&&n->parent>=i){t->failed=true;return false;}
        id=0;if(o->allocate_source_identity){if(!o->allocate_source_identity(o->ctx,&id)||!id){t->failed=true;return false;}}else id=++*serial;
        t->node[i]=(MarvelNativeMenuControl){.id=id,.parent=n->parent==SIZE_MAX?0:t->node[n->parent].id,
            .menu=t->id,.source=n,.typed=m,.ordinal=i,.x=n->base.x,.y=n->base.y,.z=n->base.z,/* Original MenuObject._visible=true, separate GameObject2d.StartActive. */
            .visible=true,.live=true};
        if(o->construct_source_control&&!o->construct_source_control(o->ctx,t,t->node+i)){t->failed=true;return false;}
        ++t->source_constructed;
    }
    t->constructing_source=false;t->live=true;return true;
}
bool marvel_native_menu_tree_source_init(MarvelNativeMenuTree*t,const MarvelNativeMenuArtOps*o){
    if(!t||!t->live||t->failed||t->source_initialized||!t->typed||!o||!o->owns_loaded_menu||
       !o->init_control_base||!o->init_control_derived||!o->owns_control||!o->owns_loaded_menu(o->ctx,t->content_owner,t->typed))return false;
    for(size_t i=0;i<t->count;++i)if(!t->node[i].parent&&!init_node(t,i,o)){t->failed=true;return false;}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
    if(o->finish_game_menu_init&&!o->finish_game_menu_init(o->ctx,t)){t->failed=true;return false;}
#endif
    t->source_initialized=true;return true;
}
bool marvel_native_menu_tree_init(MarvelNativeMenuTree*t,const MarvelFrontendMenu*m,uint64_t content,uint64_t*serial,const MarvelNativeMenuArtOps*o){
    return marvel_native_menu_tree_construct(t,m,content,serial,o)&&marvel_native_menu_tree_source_init(t,o);
}
static size_t named(const MarvelFrontendMenu *m,const char *name)
{
    size_t found=SIZE_MAX;
    for(size_t i=0;i<m->count;++i)if(marvel_cooked_string_equals(m->nodes[i].base.name,name)){
        if(found!=SIZE_MAX)return SIZE_MAX;
        found=i;
    }
    return found;
}
static MarvelNativeHeroGridPanel *panel(MarvelNativeHeroGrid *g,uint64_t id)
{
    if(!g||!g->live||g->failed||!id)return NULL;
    for(unsigned i=0;i<MARVEL_NATIVE_MENU_PANELS;++i)if(g->panels[i].selection_control==id&&
        marvel_native_menu_control(g->tree,id)&&marvel_native_menu_control(g->tree,g->panels[i].cursor_control))return g->panels+i;
    return NULL;
}
bool marvel_native_hero_grid_init(MarvelNativeHeroGrid *g,MarvelNativeMenuTree *t,const MarvelSourceCharacterCatalog *catalog,
    uint64_t save,uint64_t *serial,const MarvelNativeMenuArtOps *o)
{
    if(!g||g->live||g->failed||!t||!t->live||t->failed||!catalog||!catalog->sealed||catalog->failed||
        !catalog->count||catalog->count>MARVEL_SOURCE_MAX_CHARACTERS||!save||!serial||*serial>UINT64_MAX-catalog->count*4||
        !o||!o->read_locked||!o->read_recommended||!o->create_grid_item||!o->owns_grid_item||!o->set_control_position||
        !o->base_pressed||!marvel_cooked_string_equals(t->typed->key,"Menu\\Project\\CharacterSelect"))return false;
    const MarvelFrontendMenu *m=t->typed;
    size_t zi=named(m,"CharacterSelectionZone");
    if(zi==SIZE_MAX)return false;
    MarvelNativeMenuControl *zone=t->node+zi;
    if(!marvel_cooked_string_equals(zone->source->base.reader_name,"ParisSerializer.ColoredBoxControlReadWriter"))return false;
    const MarvelFrontendField *d=marvel_cooked_frontend_field(m,zi,"Dimensions");
    if(!d||d->kind!=MARVEL_FRONTEND_I32||d->count!=4||d->value.i[2]<28||d->value.i[3]<28)return false;
    *g=(MarvelNativeHeroGrid){.ops=o,.catalog=catalog,.tree=t,.zone=zone->id,.save=save,.count=catalog->count};
    for(unsigned i=0;i<MARVEL_NATIVE_MENU_PANELS;++i){
        char name[16];snprintf(name,sizeof name,"Panel%u",i);
        size_t p=marvel_cooked_frontend_named_child(m,SIZE_MAX,name);
        size_t s=marvel_cooked_frontend_named_child(m,p,"Selection");
        size_t c=marvel_cooked_frontend_named_child(m,s,"Cursor");
        if(p==SIZE_MAX||s==SIZE_MAX||c==SIZE_MAX||
            !marvel_cooked_string_equals(m->nodes[s].base.reader_name,"ParisSerializer.MultiDirectionSelectionMenuControlReadWriter"))return fail(g);
        g->panels[i]=(MarvelNativeHeroGridPanel){.selection_control=t->node[s].id,.cursor_control=t->node[c].id};
    }
    /* Source ColoredBox.GetBox #15213 and CharacterSelectionContainer
     * constructor #2090: 28×28 grid, spacing4, ceil(count/2) capped by
     * width/28, center each row independently including shorter final row. */
    const int32_t x=d->value.i[0]+(int32_t)zone->x,y=d->value.i[1]+(int32_t)zone->y,w=d->value.i[2],h=d->value.i[3];
    size_t cols=(catalog->count+1)/2;if(cols>(size_t)(w/28))cols=(size_t)(w/28);
    const size_t rows=(catalog->count+cols-1)/cols;
    int32_t sy=(int32_t)((h-(int32_t)(rows*28+(rows-1)*4))*.5f)+y;
    for(size_t i=0;i<catalog->count;++i){
        size_t row=i/cols,col=i%cols,n=catalog->count-row*cols;if(n>cols)n=cols;
        int32_t sx=(int32_t)(x+(w-(int32_t)(n*28+(n-1)*4))*.5f);
        MarvelNativeHeroGridItem *it=g->items+i;
        *it=(MarvelNativeHeroGridItem){.item=++*serial,.bg=++*serial,.hero=++*serial,
            .character=catalog->rows[i],.x=(float)(sx+(int32_t)(col*32)),.y=(float)(sy+(int32_t)(row*32))};
        if(!o->read_locked(o->ctx,save,it->character,&it->locked)||!o->read_recommended(o->ctx,it->character,&it->recommended))return fail(g);
        it->disabled=it->locked;if(it->locked)it->lock=++*serial;
        if(!o->create_grid_item(o->ctx,g->zone,it,"Animations\\Menu\\CharacterSelect\\HeroGrid\\HeroGrid",
            it->recommended?"RecommendedShadow":"DropShadow",it->locked?"Menu\\Icons\\Locked":NULL)||
            !o->owns_grid_item(o->ctx,it))return fail(g);
    }
    g->live=true;return true;
}
bool marvel_native_hero_grid_set(MarvelNativeHeroGrid *g,uint64_t id,int32_t selected)
{
    MarvelNativeHeroGridPanel*p=panel(g,id);
    if(!p||selected<0||(size_t)selected>=g->count)return false;
    MarvelNativeMenuControl *cursor=marvel_native_menu_control(g->tree,p->cursor_control);
    if(!cursor||!g->ops->owns_control(g->ops->ctx,cursor)||!g->ops->owns_grid_item(g->ops->ctx,g->items+selected))return fail(g);
    p->changed=p->selection!=selected;p->selection=selected;
    cursor->x=g->items[selected].x;cursor->y=g->items[selected].y;
    if(!g->ops->set_control_position(g->ops->ctx,cursor,cursor->x,cursor->y))return fail(g);
    return true;
}
bool marvel_native_hero_grid_move(MarvelNativeHeroGrid *g,uint64_t id,float x,float y,bool pressed,bool *changed)
{
    MarvelNativeHeroGridPanel*p=panel(g,id);
    if(!p||!changed||!isfinite(x)||!isfinite(y)||p->selection<0||(size_t)p->selection>=g->count)return false;
    if(pressed&&!g->ops->base_pressed(g->ops->ctx,id,x,y))return fail(g);
    /* Original FindNextBestSelection #14152, default max FLT_MAX and
     * dot restriction .89f (#14158). Forward nearest in best direction,
     * wrap on farthest opposite only if no forward item. Source exact
     * equal-dot ties by squared distance, no arbitrary index advance. */
    float maxdot=.5f,minDot=-.5f,near=0,far=0;int32_t best=-1,wrap=-1;
    const MarvelNativeHeroGridItem *at=g->items+p->selection;
    for(size_t i=0;i<g->count;++i){
        const MarvelNativeHeroGridItem *it=g->items+i;
        if(i==(size_t)p->selection||it->disabled||it->hidden)continue;
        float dx=it->x-at->x,dy=it->y-at->y,z=dx*dx+dy*dy,len=sqrtf(z);
        if(len>FLT_MAX)continue;
        float dot=len?((dx/len)*x+(dy/len)*y):0;
        if((dot>maxdot&&dot>.89f)||(dot==maxdot&&z<near)){maxdot=dot;near=z;best=(int32_t)i;}
        if((dot<minDot&&dot<-.89f)||(dot==minDot&&z>far)){minDot=dot;far=z;wrap=(int32_t)i;}
    }
    const int32_t next=best>=0?best:wrap;
    *changed=next>=0&&next!=p->selection;
    if(*changed&&!marvel_native_hero_grid_set(g,id,next))return fail(g);
    return true;
}
bool marvel_native_hero_grid_available(MarvelNativeHeroGrid *g,uint64_t id,int32_t idx,bool *out)
{
    if(!panel(g,id)||!out||idx<0||(size_t)idx>=g->count)return false;
    *out=!g->items[idx].disabled&&!g->items[idx].hidden;return true;
}
bool marvel_native_hero_grid_update_enabled(MarvelNativeHeroGrid *g,const MarvelSourcePlayer *p)
{
    if(!g||!g->live||g->failed||!p||!p->live)return false;
    /* Source #1751 clears Disabled for every shared SelectionItem, then
     * disables selected in-range HeroInfo indices. Preserve original
     * lock visual identity (the source clears even initial lock flag). */
    for(size_t i=0;i<g->count;++i)g->items[i].disabled=false;
    for(unsigned i=0;i<p->hero_limit;++i){int32_t n=p->heroes[i].character_index;if(n>=0&&(size_t)n<g->count)g->items[n].disabled=true;}
    return true;
}
