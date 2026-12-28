#include "marvel_character_info_source_read.h"
#ifdef TMNX_MARVEL_CHARACTERINFO_SOURCE_READ
#include "marvel_source_sha256.h"
#include <stdlib.h>
#include <string.h>
typedef struct CtorSpec{unsigned field;uint32_t ctor;const char*arg;}CtorSpec;
static const CtorSpec ctor_specs[]={
#include "marvel_character_info_ctor_specs.inc"
};
_Static_assert(sizeof ctor_specs/sizeof *ctor_specs<=MARVEL_CHARACTER_SOURCE_CTOR_CAP,"ctor capacity");
static const char*lists[]={"MoveList","Attack","PowerAttack","ParryAttack","CharacterCustomSwap"};
static const unsigned list_fields[]={1630,1657,1665,1676,1728};
static const size_t counts[]={4,3,1,1,14};
static bool fail(MarvelCharacterInfoSourceRead*r){if(r)r->failed=true;return false;}
static bool in_span(MarvelCookedBytes outer,MarvelCookedBytes b){
 return b.data&&b.size&&(uintptr_t)b.data>=(uintptr_t)outer.data&&
 (uintptr_t)b.data-(uintptr_t)outer.data<=outer.size&&b.size<=outer.size-((uintptr_t)b.data-(uintptr_t)outer.data);
}
static bool scope(const MarvelCharacterInfoSourceRead*r){
 return r&&r->prepared&&!r->failed&&r->ops&&r->process&&r->binary&&r->process==r->binary->process&&r->item&&
 r->process->paris_object_scope==2&&!r->item->object&&!r->item->object_identity&&
 marvel_source_object_cache_owns_item(&r->process->typed_global,r->item)&&
 r->ops->owns_scope(r->ops->ctx,r);
}
static bool identity(MarvelCharacterInfoSourceRead*r,uint64_t*out){
 if(!scope(r)||!out||*out||!marvel_product_global_services_identity_begin(r->process->globals))return false;
 bool ok=*r->process->serial<UINT64_MAX;if(ok)*out=++*r->process->serial;
 return marvel_product_global_services_identity_end(r->process->globals)&&ok;
}
static int list_index(const char*field){if(field)for(int i=0;i<5;i++)if(!strcmp(field,lists[i]))return i;return -1;}
static bool source_exact(MarvelCookedBytes s){
 static const uint8_t expected[32]={0xbf,0x67,0xb8,0x13,0x22,0x3a,0xa2,0xea,0x63,0xdd,0x7c,0x8e,0xc8,0x4b,0xcc,0x08,0x48,0x35,0xb1,0x39,0x21,0x15,0x8b,0xfe,0xb0,0xe0,0x83,0x84,0x8d,0x11,0xe8,0x58};
 uint8_t h[32];if(!s.data||s.size!=10128)return false;marvel_source_sha256(s.data,s.size,h);return !memcmp(h,expected,sizeof h);
}
bool marvel_character_info_source_read_prepare(MarvelCharacterInfoSourceRead*r,const MarvelCharacterInfoSourceOps*o,
 MarvelOriginalBinaryReaders*b,const MarvelSourceObjectCacheItem*i,MarvelCookedBytes s,uint64_t content,
 MarvelStage01CharacterInfo*out,MarvelCookedRoleField**storage){
 if(!r||r->prepared||!o||!o->owns_scope||!o->read_actual_attack_list||!o->read_actual_editor||!b||!b->process||!i||
 !content||!out||out->character_info||!storage||*storage||!source_exact(s)||strcmp(i->key,"characters/phylavell"))return false;
 *r=(MarvelCharacterInfoSourceRead){.ops=o,.binary=b,.process=b->process,.item=i,.source=s,.content=content,
 .generation=b->generation,.out=out,.storage=storage,.prepared=true};
 return scope(r)||fail(r);
}
static bool root_ctor(MarvelCharacterInfoSourceRead*r){
 for(size_t i=0;i<sizeof ctor_specs/sizeof *ctor_specs;i++){
  const CtorSpec*c=ctor_specs+i;
  if(!identity(r,r->ctor_ids+i))return false;
  r->ctor_count=i+1;r->ctor_field=c->field;
  for(unsigned j=0;j<5;j++)if(c->field==list_fields[j])r->lists[j].identity=r->ctor_ids[i];
  /* Game #867 first actual AttackList.Singleton; no AttackList loaded at
     this source phase. Constructor preserves literal nameCache argument. */
  if(c->ctor==0x06000363u){uint64_t actual=UINT64_MAX;
   if(!r->ops->read_actual_attack_list(r->ops->ctx,r,c->field,&actual)||actual)return false;
   ++r->attack_reads;
  }
 }
 r->ctor_field=0;return r->attack_reads==5;
}
static bool speed_visit(void*u,const MarvelOriginalBinaryReaders*b,const MarvelSourceObjectCacheItem*i,MarvelCookedBytes t){
 MarvelCharacterInfoSourceRead*r=u;
 if(!scope(r)||!r->reading||r->binary!=b||r->item!=i||!r->current||r->current>r->object_count)return false;
 const MarvelCharacterSourceObject*x=&r->objects[r->current-1];
 return x->tag.data==t.data&&x->tag.size==t.size&&!x->reader&&!x->identity&&!x->complete&&x->parent&&
 !strcmp(x->owner,"SwapActionSettings")&&!strcmp(x->field,"ActionStartSpeed")&&
 !strcmp(r->objects[x->parent-1].owner,"SwapActionSettings");
}
static bool nested_tag(void*u,bool before,MarvelCookedBytes t,const char*owner,const char*field,size_t ordinal,const MarvelCookedRoleField*f){
 MarvelCharacterInfoSourceRead*r=u;
 if(!scope(r)||!r->reading||!in_span(r->source,t)||!owner)return false;
 if(before){
  if(f||r->object_count>=MARVEL_CHARACTER_SOURCE_OBJECTS)return false;
  size_t parent=r->current;
  MarvelCharacterSourceObject*x=&r->objects[r->object_count++];
  *x=(MarvelCharacterSourceObject){.tag=t,.owner=owner,.field=field,.ordinal=ordinal,.parent=parent,.first=r->count};
  r->current=r->object_count;
  if(marvel_cooked_string_equals(t,"Paris.Engine.Data.SpeedOnAxisReadWriter")){
   return marvel_original_binary_readers_speed_lookup(r->binary,r->item,t,r,speed_visit,&x->reader);
  }
  x->reader=marvel_original_binary_readers_retained(r->binary,t);
  if(!x->reader||!identity(r,&x->identity))return false;
  if(!parent){
   if(field||x->reader->reader_type.type_def!=155||x->reader->linked_type.type_def!=201||x->reader->linked_type.assembly!=1)return false;
   return root_ctor(r);
  }
  switch(x->reader->reader_type.type_def){
   case 146:x->ctor_count=1;break; /* #2394 AttackID */
   case 156:x->ctor_count=2;break; /* #2769 SwapTo, Sound */
   case 173:x->ctor_count=3;break; /* #1934 Name, Button, ExtraInfo */
   case 157:case 149:case 150:case 175:case 183:case 198:case 212:case 337:break;
   default:return false;
  }
  for(size_t j=0;j<x->ctor_count;j++)if(!identity(r,x->ctor_children+j))return false;
  return true;
 }
 if(!r->current||r->current>r->object_count)return false;
 MarvelCharacterSourceObject*x=&r->objects[r->current-1];
 if(x->complete||x->tag.data!=t.data||x->tag.size!=t.size||strcmp(x->owner,owner)||(x->field!=field&&(!x->field||!field||strcmp(x->field,field)))||x->ordinal!=ordinal||!x->reader)return false;
 if(x->reader==r->binary->speed_reader){
  if(!f||f->kind!=MARVEL_ROLE_F32||f->width!=3||!marvel_original_binary_readers_owns_speed(r->binary,x->reader)||
    !identity(r,&x->identity))return false;
  /* #18354 three ReadSingle, value ctor #18348 then box; source #923
     unbox.any and setter occur AFTER this completed nested reader. */
  memcpy(x->speed_bits,f->value.floatv,sizeof x->speed_bits);++r->speed_reads;
 }else if(!marvel_original_binary_readers_owns_registered(r->binary,x->reader))return false;
 x->last=r->count;x->complete=true;
 r->current=x->parent;
 /* Direct list entry #911 Add happens after complete nested EndRead,
    not on tag/constructor or first field. */
 int l=list_index(field);
 if(l>=0&&x->parent==1){
  MarvelCharacterSourceList*v=r->lists+l;
  if(!v->read||!v->identity||v->count!=ordinal||v->count>=v->declared||!x->identity)return false;
  v->member[v->count++]=x->identity;
 }
 return true;
}
static bool collect(void*u,const MarvelCookedRoleField*f){
 MarvelCharacterInfoSourceRead*r=u;
 if(!scope(r)||!r->reading||!r->current||!f||r->count>=MARVEL_CHARACTER_SOURCE_FIELDS)return false;
 if(f->kind==MARVEL_ROLE_LIST_COUNT){
  int i=list_index(f->name);if(i<0||f->depth||r->lists[i].read||f->value.count!=counts[i])return false;
  r->lists[i].declared=f->value.count;r->lists[i].read=true;
 }
 if(f->kind==MARVEL_ROLE_STRING&&!f->wire_type.data&&(!strcmp(f->name,"ShortName")||!strcmp(f->name,"FullName")||
 (!strcmp(f->owner,"MoveListInfo")&&(!strcmp(f->name,"Button")||!strcmp(f->name,"ExtraInfo")||!strcmp(f->name,"Name"))))){
  if(r->loc_count>=16||!identity(r,r->loc_ids+r->loc_count))return false;
  ++r->loc_count;
 }
 r->rows[r->count++]=*f;
 if(!strcmp(f->owner,"CharacterInfo")&&!strcmp(f->name,"AnimationSetPath")){
  bool editor=true;
  if(r->editor_read||r->editor_visit)return false;
  r->editor_visit=true;bool ok=r->ops->read_actual_editor(r->ops->ctx,r,&editor)&&!editor;r->editor_visit=false;
  if(!ok)return false;r->editor_read=true;
 }
 return true;
}
bool marvel_character_info_source_read(MarvelCharacterInfoSourceRead*r){
 if(!scope(r)||r->reading||r->complete||r->rows||r->count||r->object_count)return false;
 r->rows=calloc(MARVEL_CHARACTER_SOURCE_FIELDS,sizeof *r->rows);
 if(!r->rows)return fail(r);
 r->reading=true;
 bool ok=marvel_cooked_character_info_read_visits(r->source,collect,nested_tag,r);
 r->reading=false;
 if(!ok||r->current||!r->editor_read||r->attack_reads!=5||r->speed_reads!=9||r->binary->speed_visits!=9||
 r->object_count!=161||r->count!=280||r->ctor_count!=103||!r->objects[0].complete||!r->objects[0].identity||r->objects[0].parent||r->loc_count!=14)return fail(r);
 for(unsigned i=0;i<5;i++)if(!r->lists[i].read||r->lists[i].count!=counts[i])return fail(r);
 MarvelStage01CharacterInfo v={.character_info=r->objects[0].identity,.content_owner=r->generation,.source=r->source,.fields=r->rows,.count=r->count};
 const MarvelCookedRoleField*n=marvel_stage01_character_info_field(&v,"InternalName"),*a=marvel_stage01_character_info_field(&v,"ActorTemplate"),
 *b=marvel_stage01_character_info_field(&v,"AnimationSetPath");
 if(!n||!a||!b||!marvel_cooked_string_equals(n->value.text[0],"PhylaVell")||!a->value.text[0].size||!b->value.text[0].size)return fail(r);
 v.internal_name=n->value.text[0];v.actor_template=a->value.text[0];v.animator=b->value.text[0];
 *r->out=v;*r->storage=r->rows;r->complete=true;return true;
}
bool marvel_character_info_source_owns(const MarvelCharacterInfoSourceRead*r,const MarvelStage01CharacterInfo*v){
 if(!r||!r->prepared||r->failed||r->reading||!r->complete||r->current||!v||v!=r->out||!r->storage||!r->binary||*r->storage!=r->rows||
 v->fields!=r->rows||v->count!=r->count||v->source.data!=r->source.data||v->source.size!=r->source.size||
 v->character_info!=r->objects[0].identity||v->content_owner!=r->generation||r->object_count!=161||r->count!=280||r->ctor_count!=103||
 !marvel_original_binary_readers_owns_speed(r->binary,r->binary->speed_reader)||r->speed_reads!=9||r->attack_reads!=5||!r->editor_read)return false;
 for(size_t i=0;i<r->object_count;i++){
  const MarvelCharacterSourceObject*x=&r->objects[i];
  if(!x->complete||!x->identity||x->first>x->last||x->last>r->count||!in_span(r->source,x->tag)||
  (x->reader!=r->binary->speed_reader&&!marvel_original_binary_readers_owns_registered(r->binary,x->reader)))return false;
 }
 for(size_t i=0;i<5;i++){
  const MarvelCharacterSourceList*l=r->lists+i;
  if(!l->identity||!l->read||l->declared!=counts[i]||l->count!=counts[i])return false;
  for(size_t j=0;j<l->count;j++){
   bool found=false;for(size_t k=1;k<r->object_count;k++){
    const MarvelCharacterSourceObject*x=&r->objects[k];
    if(x->identity==l->member[j]&&x->parent==1&&x->ordinal==j&&x->field&&!strcmp(x->field,lists[i]))found=true;
   }
   if(!found)return false;
  }
 }
 return true;
}
#endif
