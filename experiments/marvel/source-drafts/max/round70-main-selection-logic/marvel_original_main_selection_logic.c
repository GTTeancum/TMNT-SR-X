#include "marvel_original_main_selection_logic.h"
static bool base_write(MarvelOriginalSelectionPlan*p,int32_t b){
 if(p->base_count>=sizeof p->base/sizeof *p->base)return false;
 p->base[p->base_count++]=b;p->result_base=b;return true;
}
static bool update_base(const MarvelOriginalSelectionFlags*a,int32_t count,int32_t max,MarvelOriginalSelectionPlan*p){
 int32_t before=0;
 for(int32_t i=0;i<count;i++)if(!a[i].hidden&&i>=p->result_base&&i<p->result)++before;
 const int32_t offset=1;
 bool near_end=before>=max-offset;
 if(before<(count<offset?count:offset)||near_end){
  int32_t next=p->result,after=near_end?offset:max-offset-1,last=p->result;
  for(int32_t i=p->result+1;i<count&&after>0;i++)if(!a[i].hidden){--after;last=i;}
  before=0;
  for(int32_t i=last;i>=0&&before<max;i--)if(!a[i].hidden){next=i;++before;}
  return base_write(p,next);
 }
 if(p->result<p->result_base+offset){
  int32_t next=p->result,remaining=offset;
  for(int32_t i=p->result-1;i>=0&&remaining>0;i--)if(!a[i].hidden){--remaining;next=i;}
  return base_write(p,next);
 }
 return true;
}
static bool setter(const MarvelOriginalSelectionFlags*a,int32_t count,int32_t max,int32_t request,bool none,MarvelOriginalSelectionPlan*p){
 if(p->selected_count>=sizeof p->selected/sizeof *p->selected)return false;
 int32_t direction=request-p->result;
 if(direction==0||direction>1||direction< -1)direction=1;
 p->result=request<0?count-1:request>=count?0:request;
 p->selected[p->selected_count++]=p->result;
 if(!none&&(a[p->result].hidden||a[p->result].disabled))
  if(!setter(a,count,max,p->result+direction,false,p))return false;
 return update_base(a,count,max,p);
}
bool marvel_original_main_selection_plan(const MarvelOriginalSelectionFlags*a,size_t count,int32_t max,int32_t selected,int32_t base,int32_t requested,MarvelOriginalSelectionPlan*out){
 if(!out||!a||!count||count>MARVEL_MAIN_SELECTION_PLAN_MAX||max<=0||max>MARVEL_MAIN_SELECTION_PLAN_MAX||
   selected<0||(size_t)selected>=count||base<0||(size_t)base>=count||requested< -1||requested>(int32_t)count)return false;
 bool none=true;for(size_t i=0;i<count;i++)if(!a[i].hidden&&!a[i].disabled){none=false;break;}
 MarvelOriginalSelectionPlan p={.result=selected,.result_base=base};
 if(!setter(a,(int32_t)count,max,requested,none,&p))return false;
 *out=p;return true;
}
