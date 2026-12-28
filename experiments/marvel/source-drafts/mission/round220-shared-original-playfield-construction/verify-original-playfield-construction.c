#include "marvel_original_playfield_construction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[40];
static const char* const literals[]={"OVERLAY_BackgroundColorOverlay","BackgroundFlash","OVERLAY_ForegroundColorOverlay","AboveForegroundVFX","Collision","Editor\\collisionkit"};
static const char prop_id[]="ID",prop_empty[]="IsEmpty";
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static MarvelOriginalRepresentativeRef S(const char*s){return (MarvelOriginalRepresentativeRef){s,s?1u:0u};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{
 char trace[128];size_t n,fail,lose;bool own,bad_literal,bad_target;int overlays,priority_count,literal_count,names,priorities;
 MarvelOriginalRepresentativeRef current;
 MarvelOriginalRenderListCtorOps render;MarvelOriginalColorOverlayCtorOps overlay;MarvelOriginalCollectionStringOps collection;
}F;
static bool step(F*f,char c){f->trace[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,const MarvelOriginalPlayfieldCtorRef*r){return ((F*)p)->own&&eq(r->playfield,R(0))&&eq(r->occurrence,R(1));}
static bool ownrender(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(4));}
static bool ownoverlay(void*p,MarvelOriginalRepresentativeRef r){F*f=p;return f->own&&eq(r,R(6+f->overlays-1));}
static bool ownid(void*p,MarvelOriginalRepresentativeRef r){F*f=p;return f->own&&eq(r,R(8+f->priority_count-1));}
#define NEW(name,code,num) static bool name(void*p,MarvelOriginalRepresentativeRef*out){*out=R(num);return step(p,code);}
NEW(layers,'l',2) NEW(tilesets,'t',3) NEW(items,'i',5)
#define WRITE(name,code,num) static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(eq(r,R(0))&&eq(v,R(num)));return step(p,code);}
WRITE(wlayers,'L',2) WRITE(wtilesets,'T',3) WRITE(wrender,'R',4) WRITE(wbg,'B',6) WRITE(wfg,'F',7)
static bool newrender(void*p,MarvelOriginalRepresentativeRef*out,const MarvelOriginalRenderListCtorOps**o){F*f=p;*out=R(4);*o=&f->render;return step(p,'r');}
static bool witems(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(ownrender(p,r)&&eq(v,R(5)));return step(p,'I');}
static bool renderbase(void*p,MarvelOriginalRepresentativeRef r){assert(ownrender(p,r));return step(p,'o');}
static bool newoverlay(void*p,MarvelOriginalRepresentativeRef*out,const MarvelOriginalColorOverlayCtorOps**o){F*f=p;*out=R(6+f->overlays++);*o=&f->overlay;return step(p,'a');}
static bool padding(void*p,MarvelOriginalRepresentativeRef r,int32_t n){assert(ownoverlay(p,r)&&n==32);return step(p,'p');}
static bool actorbase(void*p,MarvelOriginalRepresentativeRef r){assert(ownoverlay(p,r));return step(p,'b');}
static bool literal(void*p,const MarvelOriginalPlayfieldCtorRef*r,const char*str,MarvelOriginalRepresentativeRef*out,MarvelOriginalCollectionValue*value){F*f=p;assert(own(p,r)&&f->literal_count<6&&!strcmp(str,literals[f->literal_count]));*out=S(literals[f->literal_count]);value->token=R(20+f->literal_count++);if(f->bad_literal)value->token=R(39);return step(p,'s');}
static bool ownliteral(void*p,const MarvelOriginalPlayfieldCtorRef*r,const char*str,MarvelOriginalRepresentativeRef raw,MarvelOriginalCollectionValue value){F*f=p;return own(p,r)&&!strcmp(str,literals[f->literal_count-1])&&eq(raw,S(literals[f->literal_count-1]))&&eq(value.token,R(19+f->literal_count));}
static bool name(void*p,MarvelOriginalRepresentativeRef actor,MarvelOriginalRepresentativeRef raw){F*f=p;assert(ownoverlay(p,actor)&&eq(raw,S(literals[2*f->names])));++f->names;return step(p,'N');}
static bool newpriority(void*p,const MarvelOriginalPlayfieldCtorRef*r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(own(p,r));*out=R(8+f->priority_count++);return step(p,'n');}
static bool ownpriority(void*p,const MarvelOriginalPlayfieldCtorRef*r,MarvelOriginalRepresentativeRef id){return own(p,r)&&ownid(p,id);}
static bool idbase(void*p,MarvelOriginalRepresentativeRef id){assert(ownid(p,id));return step(p,'O');}
static bool target(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionStringSetTarget*out){F*f=p;assert(ownid(p,id));*out=f->bad_target?MARVEL_ORIGINAL_COLLECTION_STRING_SET_BASE:MARVEL_ORIGINAL_COLLECTION_STRING_SET_RENDER_PRIORITY_ID;return step(p,'u');}
static bool clear(void*p,MarvelOriginalRepresentativeRef id,bool v){assert(ownid(p,id)&&!v);return step(p,'c');}
static bool info(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef v){assert(ownid(p,id)&&!v.object&&!v.lifetime);return step(p,'h');}
static bool writeid(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue v){F*f=p;assert(ownid(p,id)&&eq(v.token,R(19+f->literal_count)));f->current=S(literals[f->literal_count-1]);return step(p,'q');}
static bool property(void*p,MarvelOriginalCollectionProperty v,MarvelOriginalRepresentativeRef*out){*out=S(v==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?prop_id:prop_empty);return step(p,v==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'j':'e');}
static bool equal(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){*out=a.object&&b.object&&!strcmp(a.object,b.object);return step(p,'x');}
static bool getid(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=p;assert(ownid(p,id));*out=f->current;return step(p,'y');}
static bool priority(void*p,MarvelOriginalRepresentativeRef actor,MarvelOriginalRepresentativeRef id){F*f=p;assert(ownoverlay(p,actor)&&ownid(p,id)&&eq(f->current,S(literals[2*f->priorities+1])));++f->priorities;return step(p,'P');}
static bool base(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(0)));return step(p,'Z');}
static void reset(F*f){
 memset(f,0,sizeof*f);f->own=true;
 f->render=(MarvelOriginalRenderListCtorOps){f,ownrender,items,witems,renderbase};
 f->overlay=(MarvelOriginalColorOverlayCtorOps){f,ownoverlay,padding,actorbase};
 f->collection=(MarvelOriginalCollectionStringOps){.setter={.collection={.ctx=f,.owns_collection_id=ownid,.write_id_value=writeid}},.owns_string_raise=ownid,.get_property_literal=property,.source_string_equal=equal,.virtual_get_id=getid,.resolve_virtual_set_target=target,.base_object_ctor=idbase,.owns_render_priority_id=ownid,.write_render_priority_cached=clear,.write_render_priority_info=info};
}
int main(void){
 F f;reset(&f);MarvelOriginalPlayfieldCtorRef r={R(0),R(1)};
 MarvelOriginalPlayfieldCtorOps o={&f,own,layers,wlayers,tilesets,wtilesets,newrender,wrender,newoverlay,literal,ownliteral,name,newpriority,ownpriority,&f.collection,priority,wbg,wfg,base};
 MarvelOriginalPlayfieldSpecialLayerBoundary b={0};
 const char*full="lLtTriIoRapbsNs nOuchqjjxyejxjjxyPBapbsNs nOuchqjjxyejxjjxyPFZss";
 char trace[128];size_t k=0;for(size_t i=0;i<strlen(full);i++)if(full[i]!=' ')trace[k++]=full[i];trace[k]=0;
 T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_AWAIT_SPECIAL_LAYER);
 if(strcmp(f.trace,trace))fprintf(stderr,"actual %s\n",f.trace);
 T(!strcmp(f.trace,trace)&&f.overlays==2&&f.names==2&&f.priorities==2);
 T(b.method==16502&&b.call_il==0x82&&b.callee==16527&&b.index==0&&eq(b.description,S(literals[4]))&&eq(b.filename,S(literals[5]))&&eq(b.actual.playfield,R(0))&&eq(b.actual.occurrence,R(1)));
 for(size_t i=1;i<=strlen(trace);i++){reset(&f);f.fail=i;b=(MarvelOriginalPlayfieldSpecialLayerBoundary){0};T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE&&!b.method&&f.n==i&&!strncmp(f.trace,trace,i));reset(&f);f.lose=i;T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE&&!b.method&&f.n==i&&!strncmp(f.trace,trace,i));}
 reset(&f);T(marvel_original_playfield_construct(&r,&o,false,NULL)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_LOGICAL_FALSE_PATH_COMPLETE&&f.n==strlen(trace)-2&&!strncmp(f.trace,trace,f.n));
 reset(&f);f.bad_literal=true;T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE&&!strcmp(f.trace,"lLtTriIoRapbs"));
 reset(&f);f.bad_target=true;T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE&&f.trace[f.n-1]=='u');
 reset(&f);f.render.ctx=NULL;T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE&&!strcmp(f.trace,"lLtTr"));
 reset(&f);f.overlay.ctx=NULL;T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE&&!strcmp(f.trace,"lLtTriIoRa"));
 reset(&f);f.collection.setter.collection.ctx=NULL;T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_INCOMPLETE&&f.trace[f.n-1]=='s');
 reset(&f);r.occurrence.lifetime++;T(marvel_original_playfield_construct(&r,&o,true,&b)==MARVEL_ORIGINAL_PLAYFIELD_CTOR_UNAVAILABLE&&!f.n);
 printf("PASS %u original Playfield logical construction checks\n",checks);
}
