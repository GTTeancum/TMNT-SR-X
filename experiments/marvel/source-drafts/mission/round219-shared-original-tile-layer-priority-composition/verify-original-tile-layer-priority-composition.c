/* Reuse exact patched legacy abstract provider and exercise only new
 * canonical source binding. No duplicate TileLayer prefix fixture. */
#define main previous_r217_fixture_main
#include "verify-original-tile-layer-construction.c"
#undef main
typedef struct Combined {
    F f;
    bool bad_literal,bad_target,deny_receiver,indexed;
    MarvelOriginalRepresentativeRef current;
    unsigned cleared,info,writes;
} Combined;
static const char bg_name[]="Background",id_name[]="ID",empty_name[]="IsEmpty";
static MarvelOriginalRepresentativeRef strref(const char*p){return (MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool new_literal(void*p,const MarvelOriginalLayerCtorRef*r,const char*s,MarvelOriginalCollectionValue*out){Combined*c=p;assert(own(p,r)&&!strcmp(s,"Background"));out->token=R(c->bad_literal?13:12);return step(&c->f,'l');}
static bool owns_literal(void*p,const MarvelOriginalLayerCtorRef*r,const char*s,MarvelOriginalCollectionValue v){return own(p,r)&&!strcmp(s,"Background")&&eq(v.token,R(12));}
static bool alloc(void*p,const MarvelOriginalLayerCtorRef*r,MarvelOriginalRepresentativeRef*out){assert(own(p,r));*out=R(4);return step(p,'a');}
static bool owns_receiver(void*p,const MarvelOriginalLayerCtorRef*r,MarvelOriginalRepresentativeRef id){return own(p,r)&&!((Combined*)p)->deny_receiver&&eq(id,R(4));}
static bool own_id(void*p,MarvelOriginalRepresentativeRef r){Combined*c=p;return c->f.own&&eq(r,R(4));}
static bool indexed(void*p,MarvelOriginalRepresentativeRef r){return own_id(p,r)&&((Combined*)p)->indexed;}
static bool typed_object(void*p,MarvelOriginalRepresentativeRef r){assert(own_id(p,r));return step(p,'o');}
static bool target(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionStringSetTarget*out){Combined*c=p;assert(own_id(p,r));*out=c->bad_target?MARVEL_ORIGINAL_COLLECTION_STRING_SET_BASE:MARVEL_ORIGINAL_COLLECTION_STRING_SET_RENDER_PRIORITY_ID;return step(p,'u');}
static bool cache(void*p,MarvelOriginalRepresentativeRef r,bool v){Combined*c=p;assert(own_id(p,r)&&!v);++c->cleared;return step(p,'c');}
static bool info_null(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){Combined*c=p;assert(own_id(p,r)&&!v.object&&!v.lifetime&&c->cleared==1);++c->info;return step(p,'h');}
static bool set_id(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue v){Combined*c=p;assert(own_id(p,r)&&eq(v.token,R(12))&&c->info==1);c->current=strref(bg_name);++c->writes;return step(p,'q');}
static bool property(void*p,MarvelOriginalCollectionProperty prop,MarvelOriginalRepresentativeRef*out){*out=strref(prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?id_name:empty_name);return step(p,prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'j':'e');}
static bool str_eq(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){assert(a.object&&b.object);*out=!strcmp(a.object,b.object);return step(p,'x');}
static bool get_id(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){Combined*c=p;assert(own_id(p,r));*out=c->current;return step(p,'y');}
static void reset_combined(Combined*c){memset(c,0,sizeof *c);reset(&c->f);}
static bool forbidden(void*p,const char*s,MarvelOriginalRepresentativeRef*out){(void)p;(void)s;(void)out;assert(0&&"explicit typed binding must never invoke legacy constructor callback");return false;}
int main(void){
 Combined c;reset_combined(&c);MarvelOriginalLayerCtorRef r={R(0),R(1)};
 MarvelOriginalLayerCtorOps b={.ctx=&c,.owns_constructor=own,.write_empty_description=desc,.object_ctor=base};
 MarvelOriginalCollectionStringOps coll={.setter={.collection={.ctx=&c,.owns_collection_id=own_id,.write_id_value=set_id}},.owns_string_raise=own_id,.get_property_literal=property,.source_string_equal=str_eq,.virtual_get_id=get_id,.resolve_virtual_set_target=target,.owns_indexed_id=indexed,.base_object_ctor=typed_object,.owns_render_priority_id=own_id,.write_render_priority_cached=cache,.write_render_priority_info=info_null};
 MarvelOriginalTileLayerPrioritySourceOps p={&c,new_literal,owns_literal,alloc,owns_receiver,&coll};
 MarvelOriginalTileLayerCtorOps o={.ctx=&c,.owns_constructor=own,.write_tile_size=size,.write_empty_tileset_filename=filename,.new_texture_list=textures,.write_texture_list=wtextures,.write_tile_scale=scale,.new_index_list=indexes,.write_index_list=windexes,.vector2_zero=zero,.write_super_parallax_position=pos,.write_empty_tileset_info_path=info,.write_super_parallax_speed=speed,.new_render_priority_id=forbidden,.write_priority=wpriority,.base=&b,.priority_source=&p};
 const char*trace="sftTSnNzpizvlaouchqjjxyejxjjxyPDB";
 T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(c.f.log,trace))fprintf(stderr,"actual %s\n",c.f.log);
 T(!strcmp(c.f.log,trace)&&c.cleared==1&&c.info==1&&c.writes==1&&eq(c.current,strref(bg_name)));
 for(size_t i=1;i<=strlen(trace);i++){reset_combined(&c);c.f.fail=i;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&c.f.n==i&&!strncmp(c.f.log,trace,i));reset_combined(&c);c.f.lose=i;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&c.f.n==i&&!strncmp(c.f.log,trace,i));}
 reset_combined(&c);c.bad_literal=true;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.log,"sftTSnNzpizvl"));
 reset_combined(&c);c.deny_receiver=true;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.log,"sftTSnNzpizvla"));
 reset_combined(&c);c.indexed=true;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.log,"sftTSnNzpizvla"));
 reset_combined(&c);c.bad_target=true;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.log,"sftTSnNzpizvlaou"));
 reset_combined(&c);coll.setter.collection.ctx=NULL;T(marvel_original_tile_layer_construct_prefix(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.log,"sftTSnNzpizv"));coll.setter.collection.ctx=&c;
 reset_combined(&c);T(marvel_original_tile_layer_construct_bool(&r,&o,false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(c.f.log,trace));
 printf("PASS %u TileLayer direct RenderPriorityID composition checks\n",checks);
}
