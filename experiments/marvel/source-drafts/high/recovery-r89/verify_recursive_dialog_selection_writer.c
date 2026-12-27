/* Host live-source snapshot fixture, not native class execution. Actual
   supplied MainMenu/Popup typed trees, same child EndRead order, genuine
   original typed reader metadata; no physical resource or cache claim. */
#include "marvel_recursive_menu_reader.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
static MarvelOriginalBinaryReader readers[399];
static const MarvelOriginalBinaryReader *resolve(MarvelCookedBytes tag){
 size_t n=0;const MarvelOriginalBinaryReaderSpec*s=marvel_original_binary_reader_specs(&n);
 for(size_t i=0;i<n;i++)if(marvel_cooked_string_equals(tag,s[i].name)){readers[i].source=s+i;readers[i].identity=i+1;return readers+i;}return NULL;
}
static uint8_t*decode(const char*file,size_t raw_n,size_t decoded_n){
 FILE*f=fopen(file,"rb");assert(f);uint8_t*raw=malloc(raw_n),*b=malloc(decoded_n+1);
 assert(raw&&b&&fread(raw,1,raw_n,f)==raw_n&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=(uInt)raw_n,.next_out=b,.avail_out=(uInt)decoded_n+1};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==raw_n&&z.total_out==decoded_n&&inflateEnd(&z)==Z_OK);free(raw);return b;
}
static unsigned dialogs,selections,children,unsupported;
static bool can_snapshot(const MarvelFrontendMenu*m,size_t n){
 if(!marvel_recursive_menu_type(m->nodes[n].base.reader_name))return false;
 for(size_t k=0;k<m->count;k++)if(m->nodes[k].parent==n&&!can_snapshot(m,k))return false;
 return true;
}
static bool snapshot(const MarvelFrontendMenu*m,MarvelRecursiveMenuRow*r,size_t i,bool child){
 const MarvelFrontendNode*t=m->nodes+i;MarvelRecursiveMenuRow*q=r+i;
 assert(!q->typed);
 MarvelRecursiveMenuType ty=marvel_recursive_menu_type(t->base.reader_name);assert(ty);
 *q=(MarvelRecursiveMenuRow){.typed=t,.type=ty,.reader=resolve(t->base.reader_name),.id=t->base.id,.name=t->base.name,.start_active=t->base.starts_active,.base_read=true,.read_complete=true,.data_size=t->source_data_size};
 assert(q->reader&&marvel_recursive_menu_split_properties(q,t->base.instance_properties));
 q->priority=(MarvelRecursiveMenuValue){.identity=1,.reader=resolve(t->priority_reader),.tag=t->priority_reader,.id=t->base.render_priority};assert(q->priority.reader);
 q->position[0]=t->base.x;q->position[1]=t->base.y;q->position[2]=t->base.z;q->field_count=t->field_count;assert(q->field_count<=34);
 for(size_t j=0;j<q->field_count;j++){
  q->fields[j]=m->fields[t->first_field+j];
  if(q->fields[j].source_reader[0].size)q->values[j]=(MarvelRecursiveMenuValue){.identity=2+j,.reader=resolve(q->fields[j].source_reader[0]),.tag=q->fields[j].source_reader[0],.id=q->fields[j].value.text};
 }
 q->child_capacity=t->child_count;if(t->child_count)q->children=calloc(t->child_count,sizeof *q->children);
 for(size_t k=0;k<m->count;k++)if(m->nodes[k].parent==i){assert(snapshot(m,r,k,true));q->children[q->child_count++]=r+k;}
 assert(q->child_count==t->child_count&&marvel_recursive_menu_serialize(q));
 assert(q->written==q->data_size&&q->written==t->source_body.size+4&&!memcmp(q->serialized+4,t->source_body.data,t->source_body.size));
 q->end_read=true;
 if(child)++children;else if(ty==MRM_DIALOG)++dialogs;else ++selections;
 return true;
}
static void test(const char*file,const char*k,size_t raw_n,size_t decoded_n){
 uint8_t*b=decode(file,raw_n,decoded_n);MarvelFrontendNode*n=calloc(38,sizeof*n);MarvelFrontendField*v=calloc(512,sizeof*v);assert(n&&v);
 MarvelFrontendMenu m={.nodes=n,.capacity=38,.fields=v,.field_capacity=512};
 assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},(MarvelCookedBytes){b,decoded_n},&m));
 MarvelRecursiveMenuRow*r=calloc(m.count,sizeof*r);assert(r);
 for(size_t i=0;i<m.count;i++){
  MarvelRecursiveMenuType ty=marvel_recursive_menu_type(n[i].base.reader_name);
  if(ty==MRM_DIALOG||ty==MRM_SELECTION){
   if(r[i].typed)continue;
   if(!can_snapshot(&m,i)){++unsupported;printf("Incomplete parent source row %zu not claimed\n",i);continue;}
   assert(snapshot(&m,r,i,false));
  }
 }
 for(size_t i=0;i<m.count;i++){free(r[i].serialized);free(r[i].children);}
 free(r);free(n);free(v);free(b);
}
int main(int argc,char**argv){
 assert(argc==3);
 test(argv[1],"Menu\\Project\\MainMenu",2814,19220);
 test(argv[2],"Menu\\Project\\Popup",1194,3452);
 assert(dialogs==5&&selections>=2&&children>=2&&selections+unsupported==6);
 printf("Actual source writer snapshots byte equal: Dialog %u, GameSelection %u, nested supported child rows %u. Original source body+length; host snapshot fixture only.\n",dialogs,selections,children);
 return 0;
}
