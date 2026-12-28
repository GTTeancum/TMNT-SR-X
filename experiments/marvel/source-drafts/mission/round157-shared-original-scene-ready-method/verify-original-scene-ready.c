#include "marvel_original_scene_ready.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
/* Abstract retained-field and identity tokens only, not a product Scene. */
typedef struct Probe { int scene_token; bool field,live,ignore_true,fail_false,fail_set,fail_get; unsigned get_no,fail_get_no,death_get_no; char trace[32]; size_t n; } Probe;
static MarvelOriginalSceneReadyRef ref(Probe*p)
{return (MarvelOriginalSceneReadyRef){&p->scene_token,&p->field,17};}
static bool owns(void*v,const MarvelOriginalSceneReadyRef*r)
{Probe*p=v;MarvelOriginalSceneReadyRef expect=ref(p);return p->live&&marvel_original_scene_ready_same(r,&expect);}
static void mark(Probe*p,char c){assert(p->n+1<sizeof p->trace);p->trace[p->n++]=c;p->trace[p->n]=0;}
static bool get(void*v,const MarvelOriginalSceneReadyRef*r,bool*out)
{Probe*p=v;assert(owns(p,r));mark(p,'G');++p->get_no;if(p->fail_get||p->get_no==p->fail_get_no)return false;*out=p->field;if(p->get_no==p->death_get_no)p->live=false;return true;}
static bool set(void*v,const MarvelOriginalSceneReadyRef*r,bool value)
{Probe*p=v;assert(owns(p,r));mark(p,value?'T':'F');if(!(p->ignore_true&&value))p->field=value;return value?!p->fail_set:!p->fail_false;}
static MarvelOriginalSceneReadyOps ops(Probe*p){return (MarvelOriginalSceneReadyOps){p,owns,get,set};}
static void clear(Probe*p){p->n=0;p->trace[0]=0;p->get_no=0;}
static void trace(Probe*p,const char*s){assert(!strcmp(p->trace,s));}
int main(void){
    Probe p={.field=true,.live=true};MarvelOriginalSceneReadyOps op=ops(&p);MarvelOriginalSceneReadyRef r=ref(&p);
    MarvelOriginalSceneReadyOwner o={0};bool result=true;
    assert(marvel_original_scene_test_everyone_ready(&o,&r,&result)==MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE&&result);trace(&p,"");
    assert(marvel_original_scene_ready_construct(&o,&r,&op)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&!p.field);trace(&p,"F");
    assert(marvel_original_scene_ready_construct(&o,&r,&op)==MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE);trace(&p,"F");
    clear(&p);assert(marvel_original_scene_ready_read_current(&o,&r,&result)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&!result);trace(&p,"G");
    clear(&p);assert(marvel_original_scene_test_everyone_ready(&o,&r,&result)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&result&&p.field);trace(&p,"GTG");
    clear(&p);assert(marvel_original_scene_test_everyone_ready(&o,&r,&result)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&result);trace(&p,"G");
    p.field=false;clear(&p);assert(marvel_original_scene_ready_read_current(&o,&r,&result)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&!result&&!p.field);trace(&p,"G");
    /* Genuine reread result, not literal true even after successful setter. */
    p.ignore_true=true;clear(&p);result=true;assert(marvel_original_scene_test_everyone_ready(&o,&r,&result)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&!result);trace(&p,"GTG");
    clear(&p);MarvelOriginalSceneReadyRef wrong=r;wrong.lifetime++;result=true;assert(marvel_original_scene_test_everyone_ready(&o,&wrong,&result)==MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE&&result);trace(&p,"");
    wrong=r;wrong.ready_backing=&p.scene_token;assert(marvel_original_scene_ready_read_current(&o,&wrong,&result)==MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE&&result);trace(&p,"");
    Probe q={.field=true,.live=true};MarvelOriginalSceneReadyOps qo=ops(&q);MarvelOriginalSceneReadyRef qr=ref(&q);MarvelOriginalSceneReadyOwner qown={0};
    assert(marvel_original_scene_ready_construct(&qown,&qr,&qo)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&!q.field&&!p.field);trace(&q,"F");
    result=false;assert(marvel_original_scene_test_everyone_ready(&qown,&qr,&result)==MARVEL_ORIGINAL_SCENE_READY_RETURNED&&result&&q.field&&!p.field);trace(&q,"FGTG");
    for(unsigned fail_case=0;fail_case<5;++fail_case){
        Probe x={.live=true,.field=true};MarvelOriginalSceneReadyOps xo=ops(&x);MarvelOriginalSceneReadyRef xr=ref(&x);MarvelOriginalSceneReadyOwner xown={0};
        if(fail_case==0){x.fail_false=true;assert(marvel_original_scene_ready_construct(&xown,&xr,&xo)==MARVEL_ORIGINAL_SCENE_READY_INCOMPLETE);trace(&x,"F");}
        else{
            assert(marvel_original_scene_ready_construct(&xown,&xr,&xo)==MARVEL_ORIGINAL_SCENE_READY_RETURNED);clear(&x);
            if(fail_case==1)x.fail_get=true;
            if(fail_case==2)x.fail_set=true;
            if(fail_case==3)x.fail_get_no=2;
            if(fail_case==4)x.death_get_no=1;
            result=true;assert(marvel_original_scene_test_everyone_ready(&xown,&xr,&result)==MARVEL_ORIGINAL_SCENE_READY_INCOMPLETE&&result);
            trace(&x,fail_case==2?"GT":fail_case==3?"GTG":"G");
        }
        assert(xown.failed);size_t prior=x.n;result=true;assert(marvel_original_scene_test_everyone_ready(&xown,&xr,&result)==MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE&&result&&x.n==prior);
        assert(marvel_original_scene_ready_construct(&xown,&xr,&xo)==MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE&&x.n==prior);
    }
    Probe bad={.live=true};MarvelOriginalSceneReadyOps bo=ops(&bad);MarvelOriginalSceneReadyRef br=ref(&bad);MarvelOriginalSceneReadyOwner empty={0};bo.get_ready=0;
    assert(marvel_original_scene_ready_construct(&empty,&br,&bo)==MARVEL_ORIGINAL_SCENE_READY_UNAVAILABLE);trace(&bad,"");
    puts("PASS original Scene.Ready constructor/getter/setter/latch/current-read, null/mismatch/failure and independent identity checks; no product scene");
    return 0;
}
