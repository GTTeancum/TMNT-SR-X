#include "cooked_stage01_character_info.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <zlib.h>
typedef struct Receipt {
 size_t fields,begins,ends,depth,lists[5],speed,loc;
 const char*owners[4];MarvelCookedBytes tags[4];
 bool editor_path,disabled;
} Receipt;
static const char*names[]={"MoveList","Attack","PowerAttack","ParryAttack","CharacterCustomSwap"};
static int list_i(const char*n){for(int i=0;i<5;i++)if(n&&!strcmp(n,names[i]))return i;return -1;}
static bool field(void*u,const MarvelCookedRoleField*f){
 Receipt*r=u;assert(r->depth);r->fields++;
 if(f->kind==MARVEL_ROLE_LIST_COUNT){int k=list_i(f->name);assert(k>=0);r->lists[k]=f->value.count;}
 if(!strcmp(f->name,"AnimationSetPath"))r->editor_path=true;
 if(!strcmp(f->name,"Disabled"))r->disabled=f->value.flag;
 if(!strcmp(f->name,"InternalName"))assert(marvel_cooked_string_equals(f->value.text[0],"PhylaVell"));
 if(f->kind==MARVEL_ROLE_STRING&&!f->wire_type.data&&(!strcmp(f->name,"ShortName")||!strcmp(f->name,"FullName")||
 (!strcmp(f->owner,"MoveListInfo")&&(!strcmp(f->name,"Button")||!strcmp(f->name,"ExtraInfo")||!strcmp(f->name,"Name")))))r->loc++;
 return true;
}
static bool visit(void*u,bool before,MarvelCookedBytes t,const char*owner,const char*key,size_t ordinal,const MarvelCookedRoleField*f){
 (void)ordinal;Receipt*r=u;
 if(before){assert(r->depth<4);r->owners[r->depth]=owner;r->tags[r->depth++]=t;r->begins++;return true;}
 assert(r->depth);r->depth--;assert(!strcmp(r->owners[r->depth],owner));assert(r->tags[r->depth].data==t.data&&r->tags[r->depth].size==t.size);
 if(marvel_cooked_string_equals(t,"Paris.Engine.Data.SpeedOnAxisReadWriter")){assert(f&&f->width==3&&f->kind==MARVEL_ROLE_F32&&r->depth==2&&!strcmp(key,"ActionStartSpeed"));r->speed++;}
 r->ends++;return true;
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 unsigned char raw[1597],decoded[10128];assert(fread(raw,1,sizeof raw,f)==sizeof raw&&fgetc(f)==EOF);fclose(f);
 z_stream z={.next_in=raw,.avail_in=sizeof raw,.next_out=decoded,.avail_out=sizeof decoded};
 assert(inflateInit2(&z,-15)==Z_OK);assert(inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==sizeof raw&&z.total_out==sizeof decoded);
 assert(inflateEnd(&z)==Z_OK);
 Receipt r={0};assert(marvel_cooked_character_info_read_visits((MarvelCookedBytes){decoded,sizeof decoded},field,visit,&r));
 printf("fields=%zu begins=%zu ends=%zu lists=%zu/%zu/%zu/%zu/%zu speed=%zu loc=%zu editor_path=%d disabled=%d\n",
 r.fields,r.begins,r.ends,r.lists[0],r.lists[1],r.lists[2],r.lists[3],r.lists[4],r.speed,r.loc,r.editor_path,r.disabled);
 assert(r.fields==280&&r.begins==161&&r.depth==0&&r.begins==r.ends&&r.speed==9&&r.loc==14&&r.editor_path&&!r.disabled);
 assert(r.lists[0]==4&&r.lists[1]==3&&r.lists[2]==1&&r.lists[3]==1&&r.lists[4]==14);
 /* All one-byte truncations must fail; no parent cache/publication exists
    in this independent parser/ordered callback fixture. */
 for(size_t n=0;n<sizeof decoded;n++){Receipt bad={0};assert(!marvel_cooked_character_info_read_visits((MarvelCookedBytes){decoded,n},field,visit,&bad));}
 printf("all %zu truncated inputs refused\n",sizeof decoded);
 return 0;
}
