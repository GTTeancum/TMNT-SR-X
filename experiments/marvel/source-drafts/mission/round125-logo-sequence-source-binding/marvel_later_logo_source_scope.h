#ifndef MARVEL_LATER_LOGO_SOURCE_SCOPE_H
#define MARVEL_LATER_LOGO_SOURCE_SCOPE_H
#include <stdbool.h>
/* Pure scalar phase check only after actual main-thread current context,
   source row, ticket and worker absence have been independently proven. */
static inline bool marvel_later_logo_begin_scope(unsigned ordinal,unsigned next,unsigned current,bool second,bool third,bool inflight,bool replacing,bool loading){
 if(inflight||replacing||loading||ordinal!=next||ordinal!=current)return false;
 return ordinal==1?(!second&&!third):ordinal==2&&(second&&!third);
}
static inline bool marvel_second_logo_retained_phase(unsigned next,int inflight,unsigned current,bool ticking,bool third){
 return (next==1&&inflight==1&&current==1&&ticking)||(next==2&&inflight<0&&current==1)||
    (next==3&&inflight<0&&current==2&&third);
}
#endif
