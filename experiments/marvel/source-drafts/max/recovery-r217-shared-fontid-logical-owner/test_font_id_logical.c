#include "marvel_original_font_id_logical.h"
#define main canonical_indexed_fixture_main
#include "verify-original-collection-string-raise.c"
#undef main

typedef struct FontFixture {F f; bool font,deny_get;} FontFixture;
static bool owns_font(void*v,MarvelOriginalRepresentativeRef id,unsigned m)
{
    FontFixture*t=v;assert(m==16192||m==16193||m==9168||m==9169);
    return t->font&&owns_collection(&t->f,id)&&!(m==9168&&t->deny_get);
}
static MarvelOriginalRepresentativeResult run(FontFixture*t,unsigned op,MarvelOriginalCollectionValue value,MarvelOriginalCollectionValue*out)
{
    F*f=&t->f;
    MarvelOriginalCollectionIdEmptyOps getter={.ctx=f,.owns_collection_id=owns_collection,.read_id_value=typed_get};
    MarvelOriginalCollectionStringOps o=ops;
    o.setter.collection.ctx=f;o.setter.collection.get_default_value=default_value;
    o.owns_indexed_id=owns_indexed;o.owns_network_channel_id=owns_network;o.owns_cosmic_cube_id=owns_cosmic;
    o.write_index=index_write;o.write_channel=channel_write;o.base_object_ctor=object_ctor;o.indexed_getter=&getter;o.source_string_inequality=inequality;
    MarvelOriginalFontIdOps fops={&o,owns_font};
    MarvelOriginalRepresentativeRef id=R(&id_obj);
    switch(op){
        case 0:return marvel_original_font_id_ctor(&fops,id);
        case 1:return marvel_original_font_id_ctor_string(&fops,id,value);
        case 2:return marvel_original_font_id_set_id(&fops,id,value);
        case 3:return marvel_original_font_id_get_id(&fops,id,out);
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
}
int main(void)
{
    unsigned cases=0;
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavailable=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalCollectionValue value={R(&typed_nonempty)},null={R(&typed_null)};
    MarvelOriginalCollectionValue out={0};
    const FontFixture fresh={.f={.indexed=true},.font=true};
    FontFixture t=fresh;assert(run(&t,0,value,&out)==yes&&t.f.indexes==2&&t.f.writes==1&&t.f.written[0]==&typed_empty);
    const char *default_trace="IODTIWiiegsieiieg";assert(!strcmp(t.f.trace,default_trace));++cases;
    t=fresh;assert(run(&t,1,value,&out)==yes&&t.f.indexes==3&&t.f.writes==2&&t.f.written[0]==&typed_empty&&t.f.written[1]==&typed_nonempty);
    const char *named_trace="IODTIWiiegsieiiegTIWiiegsieiieg";assert(!strcmp(t.f.trace,named_trace));++cases;
    for(unsigned i=1;i<=strlen(named_trace);++i){t=fresh;t.f.fail=i;assert(run(&t,1,value,&out)==no&&t.f.n==i&&!strncmp(t.f.trace,named_trace,i));++cases;}
    t=fresh;assert(run(&t,1,null,&out)==yes&&t.f.indexes==4&&t.f.writes==3&&t.f.written[0]==&typed_empty&&t.f.written[1]==&typed_null&&t.f.written[2]==&typed_empty);++cases;
    t=fresh;assert(run(&t,2,value,&out)==yes&&t.f.indexes==1&&t.f.writes==1);++cases;
    t=fresh;t.f.current=R(nonempty_string);assert(run(&t,3,value,&out)==yes&&same(out.token,R(&typed_nonempty))&&!strcmp(t.f.trace,"K"));++cases;
    t=fresh;t.f.current=R(0);assert(run(&t,3,value,&out)==yes&&same(out.token,R(&typed_null)));++cases;
    t=fresh;t.font=false;assert(run(&t,0,value,&out)==unavailable&&!t.f.n);++cases;
    t=fresh;t.font=false;assert(run(&t,2,value,&out)==unavailable&&!t.f.n);++cases;
    t=fresh;t.deny_get=true;assert(run(&t,3,value,&out)==unavailable&&!t.f.n);++cases;
    t=fresh;t.f.bad_target=true;assert(run(&t,1,value,&out)==no);++cases;
    printf("PASS %u original FontID logical source cases\n",cases);
}
