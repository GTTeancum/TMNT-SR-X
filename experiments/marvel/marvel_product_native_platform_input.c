#include "marvel_product_native_platform_input.h"
#include <string.h>
static const char*const names[8]={"playermoveanalogup","playermoveanalogdown","playermoveanalogleft","playermoveanalogright","playermovedigitalup","playermovedigitaldown","playermovedigitalleft","playermovedigitalright"};
static const char dest[]="playermoveanalog";
static bool paris(void*u,uint64_t id){MarvelNativePlatformInput*n=u;return n&&n->prepared&&id&&id==n->core->process->paris&&marvel_product_process_ctor_owns(n->core->process,MARVEL_CTOR_PARIS_ENGINE,id);}
static bool visit(void*u,MarvelPlatformControllerCaller c,uint64_t v){MarvelNativePlatformInput*n=u;if(!n||!v||!paris(n,n->core->process->paris))return false;
 if(c==MARVEL_PLATFORM_INITIALIZE)return marvel_product_global_services_step_current(n->core->globals,MARVEL_GLOBAL_PLATFORM_INIT)&&n->core->platform->platform_init==v;
 return c==MARVEL_PLATFORM_UPDATE&&n->source->owns_actual_update&&n->source->owns_actual_update(n->source->ctx,v);
}
static bool ready(void*u,bool*out){MarvelNativePlatformInput*n=u;if(!n||!out||!n->core->input->input_initialized||!marvel_product_input_ctor_owns(n->core->input,MARVEL_CTOR_INPUT_INIT,n->core->input->input_manager))return false;*out=true;return true;}
static bool plugged(void*u,int32_t*t,uint64_t*i){
 MarvelNativePlatformInput*n=u;TmnxOriginalPadSample p[4];unsigned count=0;bool xid=false;
 if(!n||!t||!i||!tmnxOriginalPadTopology(&count,&xid)||count!=4||!xid)return false;
 for(unsigned j=0;j<4;++j)if(!tmnxOriginalPadRead(j,p+j)||!p[j].scan_epoch||p[j].scan_epoch!=p[0].scan_epoch||(p[j].attached&&!p[j].attachment_generation))return false;
 n->scan=p[0].scan_epoch;n->type=-1;n->instance=0;
 for(unsigned j=0;j<4;++j)if(p[j].attached){n->type=(int32_t)j;n->instance=p[j].attachment_generation;break;}
 *t=n->type;*i=n->instance;return true;
}
static bool local(void*u,size_t*out){MarvelNativePlatformInput*n=u;MarvelStage01ProductGlobalData*d=n->core->globals->data;if(!out||!d||!d->players_constructed||d->players.failed||d->players.class_empty_only)return false;
 *out=0;for(size_t j=0;j<d->players.count;++j)if(d->players.rows[j].live&&d->players.rows[j].local)++*out;return true;
}
static bool add(void*u,int32_t t,uint64_t i,bool initial,uint64_t*out){
 MarvelNativePlatformInput*n=u;
 if(!n||!initial||!n->source->add_player||!((t==n->type&&i==n->instance&&t>=0)||(t==6&&!i&&n->type==-1&&n->controller->input_retry==0)))return false;
 return n->source->add_player(n->source->ctx,t,i,initial,out);
}
static bool owns(void*u,uint64_t id,int32_t t,uint64_t i){MarvelNativePlatformInput*n=u;return n&&n->source->owns_player&&n->source->owns_player(n->source->ctx,id,t,i);}
static bool alias(void*u,const char*a,const char*t){MarvelNativePlatformInput*n=u;size_t j=n->alias_count;if(j>=8||!a||!t||strcmp(a,names[j])||strcmp(t,dest)||!n->core->globals->data->input.ready)return false;n->aliases[j]=names[j];n->target[j]=dest;++n->alias_count;return true;}
static bool alias_owns(void*u,const char*a,const char*t){MarvelNativePlatformInput*n=u;for(size_t j=0;j<n->alias_count;++j)if(!strcmp(a,n->aliases[j])&&!strcmp(t,n->target[j]))return true;return false;}
bool marvel_native_platform_input_prepare(MarvelNativePlatformInput*n,const MarvelNativePlatformInputOps*o,MarvelProductNativeCoreServices*c,MarvelProductPlatformController*p){
 if(!n||n->prepared||!o||!c||!p||!c->prepared||!c->globals->constructed)return false;
 n->source=o;n->core=c;n->controller=p;n->prepared=true;n->ops=(MarvelProductPlatformControllerOps){n,paris,visit,ready,plugged,local,add,owns,alias,alias_owns};
 return marvel_product_platform_controller_prepare(p,&n->ops,c->process->paris);
}
