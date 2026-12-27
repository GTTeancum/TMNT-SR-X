/* Actual named Main/Popup raw source fixture. Source writer operates on
   independent host retained field/child snapshots; no actual native
   reader runtime, physical lease or source constructor claim. */
#include "marvel_recursive_menu_reader.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <zlib.h>
static MarvelOriginalBinaryReader readers[399];
static const MarvelOriginalBinaryReader *resolve(MarvelCookedBytes tag){
 size_t n=0;const MarvelOriginalBinaryReaderSpec*s=marvel_original_binary_reader_specs(&n);
 for(size_t i=0;i<n;i++)if(marvel_cooked_string_equals(tag,s[i].name)){readers[i].source=s+i;return readers+i;}return NULL;
}
static int pass,box,nine,anim,groups;
static void test(const char*file,const char*k,size_t raw_n,size_t decoded_n){
 FILE*f=fopen(file,"rb");assert(f);uint8_t*raw=malloc(raw_n),*b=malloc(decoded_n+1);assert(raw&&b&&fread(raw,1,raw_n,f)==raw_n&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=(uInt)raw_n,.next_out=b,.avail_out=(uInt)decoded_n+1};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==raw_n&&z.total_out==decoded_n&&inflateEnd(&z)==Z_OK);free(raw);
 MarvelFrontendNode*n=calloc(38,sizeof*n);MarvelFrontendField*v=calloc(512,sizeof*v);assert(n&&v);
 MarvelFrontendMenu m={.nodes=n,.capacity=38,.fields=v,.field_capacity=512};
 assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},(MarvelCookedBytes){b,decoded_n},&m));
 MarvelMainMenuReadPlan*plan=calloc(1,sizeof*plan);assert(plan&&marvel_main_gamemenu_build_read_plan(plan,&m));
 for(size_t i=0;i<m.count;i++){
  const MarvelFrontendNode*t=n+i;MarvelRecursiveMenuType type=marvel_recursive_menu_type(t->base.reader_name);if(type==MRM_GROUP)++groups;
  if(!type||t->child_count)continue; /* do not pretend unsupported children */
  MarvelRecursiveMenuRow q={.typed=t,.type=type,.reader=resolve(t->base.reader_name),.id=t->base.id,.name=t->base.name,.start_active=t->base.starts_active,.base_read=true,.read_complete=true,.data_size=t->source_data_size};
  assert(q.reader&&marvel_recursive_menu_split_properties(&q,t->base.instance_properties));
  q.priority=(MarvelRecursiveMenuValue){.identity=1,.reader=resolve(t->priority_reader),.tag=t->priority_reader,.id=t->base.render_priority};assert(q.priority.reader);
  q.position[0]=t->base.x;q.position[1]=t->base.y;q.position[2]=t->base.z;q.field_count=t->field_count;assert(q.field_count<=9);
  for(size_t j=0;j<q.field_count;j++){
   q.fields[j]=v[t->first_field+j];
   if(q.fields[j].source_reader[0].size)q.values[j]=(MarvelRecursiveMenuValue){.identity=2+j,.reader=resolve(q.fields[j].source_reader[0]),.tag=q.fields[j].source_reader[0],.id=q.fields[j].value.text};
  }
  assert(marvel_recursive_menu_serialize(&q));
  assert(q.written==q.data_size&&q.written==t->source_body.size+4&&
   q.serialized[0]==(uint8_t)q.data_size&&q.serialized[1]==(uint8_t)(q.data_size>>8)&&!memcmp(q.serialized+4,t->source_body.data,t->source_body.size));
  ++pass;box+=type==MRM_BOX;nine+=type==MRM_NINE;anim+=type==MRM_ANIM;
  /* Mutated independent source native backing produces a different live
     Write snapshot; original immutable raw source body unchanged. */
  if(type==MRM_BOX&&!strcmp(k,"Menu\\Project\\Popup")){
   free(q.serialized);q.serialized=NULL;q.written=0;q.position[0]+=1.f;
   assert(marvel_recursive_menu_serialize(&q)&&q.written==q.data_size&&memcmp(q.serialized+4,t->source_body.data,t->source_body.size));
  }
  free(q.serialized);
 }
 if(!strcmp(k,"Menu\\Project\\MainMenu"))assert(m.count==38&&plan->count==400&&groups==5);
 else assert(m.count==7&&m.roots==6&&m.field_count==114);
 printf("%s actual source %zu control rows, %zu root entries, %zu original reader/append events\n",k,m.count,m.roots,plan->count);
 free(plan);free(n);free(v);free(b);
}
int main(int argc,char**argv){
 assert(argc==3);test(argv[1],"Menu\\Project\\MainMenu",2814,19220);test(argv[2],"Menu\\Project\\Popup",1194,3452);
 printf("Actual %d supported leaf live-field writer snapshots byte-equal to original source bodies (+source size): %d ColoredBox, %d NinePatch, %d Animated. %d Group source constructors inventoried; no incomplete parent snapshot. Host fixture only.\n",pass,box,nine,anim,groups);
 return 0;
}
