#include "marvel_original_camblock_end.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define OBJECT(T,n) struct T{int token;};static const T n={1}
OBJECT(MarvelOriginalCamBlock,self);OBJECT(MarvelOriginalWaveList,waves);OBJECT(MarvelOriginalWaveInfo,wave);
OBJECT(MarvelOriginalScene2d,scene);OBJECT(MarvelOriginalGroupId,gid);OBJECT(MarvelOriginalGameObjectGroup,group);
OBJECT(MarvelOriginalGroupMembers,members);OBJECT(MarvelOriginalMemberPair,pair);OBJECT(MarvelOriginalGameObjectData,data);
OBJECT(MarvelOriginalGameObject2d,recipient);OBJECT(MarvelOriginalMessageSystem,messaging);
struct MarvelOriginalWaveEnumerator{int token;};struct MarvelOriginalMemberEnumerator{int token;};
typedef struct F{char trace[256];size_t n,fail_at;unsigned nw,nm,wi,mi,sent,close_w,close_m;bool scene_null,system_null,null_recipient,missing_data;MarvelOriginalWaveEnumerator we;MarvelOriginalMemberEnumerator me;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail_at;}
static bool active(void*c,const MarvelOriginalScene2d**out){F*f=c;if(!visit(f,'A'))return false;*out=f->scene_null?NULL:&scene;return true;}
#define GET(fn,Tin,expected,Tout,value,event) static bool fn(void*c,const Tin*p,const Tout**out){F*f=c;assert(p==&expected);if(!visit(f,event))return false;*out=&value;return true;}
GET(list,MarvelOriginalCamBlock,self,MarvelOriginalWaveList,waves,'W')
GET(group_id,MarvelOriginalWaveInfo,wave,MarvelOriginalGroupId,gid,'I')
GET(group_get,MarvelOriginalGroupId,gid,MarvelOriginalGameObjectGroup,group,'G')
GET(member_list,MarvelOriginalGameObjectGroup,group,MarvelOriginalGroupMembers,members,'L')
static bool ow(void*c,const MarvelOriginalWaveList*p,MarvelOriginalWaveEnumerator**out){F*f=c;assert(p==&waves);if(!visit(f,'O'))return false;f->wi=0;*out=&f->we;return true;}
static bool mw(void*c,MarvelOriginalWaveEnumerator*e,bool*out){F*f=c;assert(e==&f->we);if(!visit(f,'w'))return false;*out=f->wi++<f->nw;return true;}
static bool cw(void*c,MarvelOriginalWaveEnumerator*e,const MarvelOriginalWaveInfo**out){F*f=c;assert(e==&f->we);if(!visit(f,'C'))return false;*out=&wave;return true;}
static bool dw(void*c,MarvelOriginalWaveEnumerator*e){F*f=c;assert(e==&f->we);++f->close_w;return visit(f,'Z');}
static bool om(void*c,const MarvelOriginalGroupMembers*p,MarvelOriginalMemberEnumerator**out){F*f=c;assert(p==&members);if(!visit(f,'M'))return false;f->mi=0;*out=&f->me;return true;}
static bool mm(void*c,MarvelOriginalMemberEnumerator*e,bool*out){F*f=c;assert(e==&f->me);if(!visit(f,'m'))return false;*out=f->mi++<f->nm;return true;}
static bool cm(void*c,MarvelOriginalMemberEnumerator*e,const MarvelOriginalMemberPair**out){F*f=c;assert(e==&f->me);if(!visit(f,'P'))return false;*out=&pair;return true;}
static bool dm(void*c,MarvelOriginalMemberEnumerator*e){F*f=c;assert(e==&f->me);++f->close_m;return visit(f,'z');}
static bool key(void*c,const MarvelOriginalMemberPair*p,MarvelOriginalWaveMemberGuid*out){F*f=c;assert(p==&pair);if(!visit(f,'K'))return false;memset(out,0,sizeof*out);out->bytes[0]=f->mi==2?2:1;return true;}
static bool lookup(void*c,const MarvelOriginalScene2d*s,MarvelOriginalWaveMemberGuid k,const MarvelOriginalGameObjectData**out){F*f=c;assert(s==&scene&&k.bytes[0]==(f->mi==2?2:1));if(!visit(f,'D'))return false;*out=f->missing_data&&k.bytes[0]==2?NULL:&data;return true;}
static bool system_get(void*c,const MarvelOriginalMessageSystem**out){F*f=c;if(!visit(f,'S'))return false;*out=f->system_null?NULL:&messaging;return true;}
static bool object_get(void*c,const MarvelOriginalGameObjectData*p,const MarvelOriginalGameObject2d**out){F*f=c;assert(p==&data);if(!visit(f,'R'))return false;*out=f->null_recipient&&f->mi==3?NULL:&recipient;return true;}
static bool send(void*c,const MarvelOriginalMessageSystem*m,const MarvelOriginalCamBlock*a,const MarvelOriginalGameObject2d*b,int32_t msg,const void*arg,bool net,bool another){F*f=c;assert(m==&messaging&&a==&self&&b==((f->null_recipient&&f->mi==3)?NULL:&recipient));assert(msg==37&&!arg&&!net&&!another);if(!visit(f,'T'))return false;++f->sent;return true;}
static const MarvelOriginalCamBlockEndOps ops={active,list,ow,mw,cw,dw,group_id,group_get,member_list,om,mm,cm,key,dm,lookup,system_get,object_get,send};
static unsigned checks;
static void verify(F f,const char*trace,bool ok,unsigned sent,unsigned dw_count,unsigned dm_count){assert(marvel_original_camblock_send_end(&ops,&f,&self)==ok);assert(!strcmp(f.trace,trace));assert(f.sent==sent&&f.close_w==dw_count&&f.close_m==dm_count);++checks;}
int main(void){
 const char*full="AWOwCIGLMmPKDSRTmPKDmPKDSRTmzwCIGLMmPKDSRTmPKDmPKDSRTmzwZ";
 F both={.nw=2,.nm=3,.missing_data=true,.null_recipient=true};
 verify(both,full,true,4,1,2);
 verify((F){.scene_null=true},"AWOwZ",true,0,1,0);
 verify((F){.nw=1,.scene_null=true},"AWOwCIGLMmzwZ",true,0,1,1);
 verify((F){.nw=1,.nm=1,.scene_null=true},"AWOwCIGLMmPKzZ",false,0,1,1);
 verify((F){.nw=1,.nm=1,.system_null=true},"AWOwCIGLMmPKDSRzZ",false,0,1,1);
 for(size_t i=1;i<=strlen(full);++i){
  F f=both;f.fail_at=i;char expected[256]={0};memcpy(expected,full,i);
  bool w_open=false,m_open=false;unsigned sent=0,dwc=0,dmc=0;
  for(size_t j=0;j<i;++j){char c=full[j];bool failed=j+1==i;if(c=='O'&&!failed)w_open=true;else if(c=='M'&&!failed)m_open=true;else if(c=='z'){m_open=false;++dmc;}else if(c=='Z'){w_open=false;++dwc;}else if(c=='T'&&!failed)++sent;}
  if(m_open){strcat(expected,"z");++dmc;}if(w_open){strcat(expected,"Z");++dwc;}
  verify(f,expected,false,sent,dwc,dmc);
 }
 assert(!marvel_original_camblock_send_end(NULL,NULL,&self));++checks;
 assert(!marvel_original_camblock_send_end(&ops,&both,NULL));++checks;
 printf("PASS %u shared end-of-camblock checks\n",checks);return 0;
}
