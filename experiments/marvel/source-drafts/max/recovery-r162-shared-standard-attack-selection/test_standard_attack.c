/* Abstract source callback fixture only: no gameplay actors or input. */
#include "marvel_original_standard_attack.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

enum { OWN=1,RESOLVE,HAMMER,SPECIAL,BASE_LIST,HAMMER_LIST,COUNT,ITEM };
enum { ACTOR=1,HERO=2,CHAR=3,BASE=4,HAMMER_COMBO=5,ROW=40 };
typedef struct Fixture {
    MarvelOriginalStandardAttackCall call;
    MarvelOriginalStandardAttackOps ops;
    int event[24],fail_at,wrong_list_at,list_reads,count_reads;
    unsigned n,resolved_attack,resolved_count;
    int32_t counts[2],index;
    MarvelOriginalStandardAttackRef hammer,special,base,combo,row,used;
    bool null_row;
} Fixture;
static bool hit(Fixture*f,const MarvelOriginalStandardAttackCall*c,int e){
    assert(c==&f->call&&f->n<sizeof(f->event)/sizeof(*f->event));
    f->event[f->n++]=e;return f->fail_at!=(int)f->n;
}
static bool owns(void*u,const MarvelOriginalStandardAttackCall*c){
    Fixture*f=u;return hit(f,c,OWN)&&c->actor==ACTOR&&c->fixed_hero==HERO&&c->character_info==CHAR&&c->source_visit==21;
}
static bool resolve(void*u,const MarvelOriginalStandardAttackCall*c,unsigned declared,unsigned*out){
    Fixture*f=u;if(!hit(f,c,RESOLVE))return false;
    assert(declared==MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE||declared==MARVEL_SOURCE_METHOD_STANDARD_COUNT_BASE);
    *out=declared==MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE?f->resolved_attack:f->resolved_count;return true;
}
static bool hammer(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef*out){
    Fixture*f=u;if(!hit(f,c,HAMMER))return false;*out=f->hammer;return true;
}
static bool special(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef*out){
    Fixture*f=u;if(!hit(f,c,SPECIAL))return false;*out=f->special;return true;
}
static bool read_list(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackList k,MarvelOriginalStandardAttackRef*out){
    Fixture*f=u;assert(k==MARVEL_ORIGINAL_STANDARD_COMBO||k==MARVEL_ORIGINAL_HAMMER_COMBO);
    if(!hit(f,c,k==MARVEL_ORIGINAL_STANDARD_COMBO?BASE_LIST:HAMMER_LIST))return false;
    f->list_reads++;*out=f->list_reads==f->wrong_list_at?99:k==MARVEL_ORIGINAL_STANDARD_COMBO?f->base:f->combo;return true;
}
static bool read_count(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef ref,int32_t*out){
    Fixture*f=u;if(!hit(f,c,COUNT))return false;assert(ref==BASE||ref==HAMMER_COMBO);
    assert(f->count_reads<2);*out=f->counts[f->count_reads++];return true;
}
static bool read_item(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef ref,int32_t i,MarvelOriginalStandardAttackRef*out){
    Fixture*f=u;if(!hit(f,c,ITEM))return false;assert(ref==BASE||ref==HAMMER_COMBO);
    assert(f->count_reads&&i>=0&&i<f->counts[f->count_reads-1]);
    f->used=ref;f->index=i;*out=f->null_row?0:f->row+(uint64_t)i;return true;
}
static void init(Fixture*f){
    *f=(Fixture){0};
    f->call=(MarvelOriginalStandardAttackCall){ACTOR,HERO,CHAR,21};
    f->ops=(MarvelOriginalStandardAttackOps){f,owns,resolve,hammer,special,read_list,read_count,read_item};
    f->resolved_attack=MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE;
    f->resolved_count=MARVEL_SOURCE_METHOD_STANDARD_COUNT_BASE;
    f->base=BASE;f->combo=HAMMER_COMBO;f->row=ROW;f->counts[0]=f->counts[1]=3;
}
static void derived(Fixture*f){
    f->resolved_attack=MARVEL_SOURCE_METHOD_STANDARD_ATTACK_HAMMER;
    f->resolved_count=MARVEL_SOURCE_METHOD_STANDARD_COUNT_HAMMER;
}
static void expect(Fixture*f,const int*events,size_t n){assert(f->n==n&&!memcmp(f->event,events,n*sizeof(*events)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
static bool attack(Fixture*f,int32_t step,MarvelOriginalStandardAttackRef*r){
    return marvel_original_player_get_standard_attack(&f->ops,&f->call,step,r);
}
static bool count(Fixture*f,int32_t*r){
    return marvel_original_player_get_standard_attack_count(&f->ops,&f->call,r);
}
int main(void){
    Fixture f;MarvelOriginalStandardAttackRef r;int32_t num;unsigned n=0;
    init(&f);assert(attack(&f,0,&r)&&r==ROW&&f.used==BASE&&f.index==0);EXPECT(&f,OWN,RESOLVE,BASE_LIST,BASE_LIST,COUNT,BASE_LIST,COUNT,BASE_LIST,ITEM);n++;
    init(&f);assert(attack(&f,INT32_MAX,&r)&&r==ROW+2&&f.index==2);n++;
    init(&f);assert(attack(&f,INT32_MIN,&r)&&!r);EXPECT(&f,OWN,RESOLVE,BASE_LIST,BASE_LIST,COUNT,BASE_LIST,COUNT);n++;
    init(&f);f.base=0;assert(attack(&f,0,&r)&&!r);EXPECT(&f,OWN,RESOLVE,BASE_LIST);n++;
    init(&f);f.counts[0]=0;assert(attack(&f,0,&r)&&!r);EXPECT(&f,OWN,RESOLVE,BASE_LIST,BASE_LIST,COUNT);n++;
    init(&f);f.counts[1]=1;assert(attack(&f,2,&r)&&r==ROW&&f.index==0);n++;
    init(&f);f.counts[1]=0;assert(attack(&f,2,&r)&&!r);EXPECT(&f,OWN,RESOLVE,BASE_LIST,BASE_LIST,COUNT,BASE_LIST,COUNT);n++;
    init(&f);f.null_row=true;assert(attack(&f,1,&r)&&!r&&f.used==BASE&&f.index==1);n++;
    init(&f);assert(count(&f,&num)&&num==3);EXPECT(&f,OWN,RESOLVE,BASE_LIST,BASE_LIST,COUNT);n++;
    init(&f);f.base=0;assert(count(&f,&num)&&num==0);EXPECT(&f,OWN,RESOLVE,BASE_LIST);n++;
    init(&f);derived(&f);assert(attack(&f,INT32_MAX,&r)&&r==ROW+2&&f.used==HAMMER_COMBO&&f.index==2);
    EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,HAMMER_LIST,HAMMER_LIST,COUNT,ITEM);n++;
    init(&f);derived(&f);f.hammer=77;assert(attack(&f,1,&r)&&r==ROW+1&&f.used==BASE);
    EXPECT(&f,OWN,RESOLVE,HAMMER,BASE_LIST,BASE_LIST,COUNT,BASE_LIST,COUNT,BASE_LIST,ITEM);n++;
    init(&f);derived(&f);f.special=77;assert(attack(&f,1,&r)&&r==ROW+1&&f.used==BASE);
    EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,BASE_LIST,BASE_LIST,COUNT,BASE_LIST,COUNT,BASE_LIST,ITEM);n++;
    init(&f);derived(&f);assert(count(&f,&num)&&num==3);EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,HAMMER_LIST,COUNT);n++;
    init(&f);derived(&f);f.hammer=77;assert(count(&f,&num)&&num==3);EXPECT(&f,OWN,RESOLVE,HAMMER,BASE_LIST,BASE_LIST,COUNT);n++;
    init(&f);derived(&f);f.special=77;assert(count(&f,&num)&&num==3);EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,BASE_LIST,BASE_LIST,COUNT);n++;
    init(&f);derived(&f);f.null_row=true;assert(attack(&f,1,&r)&&!r&&f.used==HAMMER_COMBO);n++;
    init(&f);derived(&f);f.combo=0;assert(!attack(&f,0,&r)&&!r);EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,HAMMER_LIST);n++;
    init(&f);derived(&f);f.combo=0;assert(!count(&f,&num)&&!num);EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,HAMMER_LIST);n++;
    init(&f);derived(&f);f.counts[0]=0;assert(!attack(&f,0,&r)&&!r);EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,HAMMER_LIST,HAMMER_LIST,COUNT);n++;
    init(&f);derived(&f);f.counts[0]=0;assert(count(&f,&num)&&num==0);EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,HAMMER_LIST,COUNT);n++;
    init(&f);derived(&f);assert(!attack(&f,-1,&r)&&!r);EXPECT(&f,OWN,RESOLVE,HAMMER,SPECIAL,HAMMER_LIST,HAMMER_LIST,COUNT);n++;
    init(&f);f.resolved_attack=1;assert(!attack(&f,0,&r)&&!r);EXPECT(&f,OWN,RESOLVE);n++;
    init(&f);f.resolved_count=MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE;assert(!count(&f,&num)&&!num);EXPECT(&f,OWN,RESOLVE);n++;
    init(&f);f.counts[0]=-1;assert(!attack(&f,0,&r)&&!r);EXPECT(&f,OWN,RESOLVE,BASE_LIST,BASE_LIST,COUNT);n++;
    for(int k=2;k<=4;k++){
        init(&f);f.wrong_list_at=k;assert(!attack(&f,0,&r)&&!r);n++;
    }
    init(&f);derived(&f);f.wrong_list_at=2;assert(!attack(&f,0,&r)&&!r);n++;
    const int lengths[]={9,8,5,6};
    for(int scenario=0;scenario<4;scenario++)for(int k=1;k<=lengths[scenario];k++){
        init(&f);if(scenario%2)derived(&f);f.fail_at=k;
        if(scenario<2)assert(!attack(&f,1,&r)&&!r);else assert(!count(&f,&num)&&!num);
        assert(f.n==(unsigned)k);n++;
    }
    init(&f);f.ops.hammer_projectile=NULL;assert(attack(&f,0,&r)&&r==ROW);n++;
    init(&f);derived(&f);f.ops.hammer_projectile=NULL;assert(!attack(&f,0,&r)&&!r);n++;
    init(&f);derived(&f);f.hammer=77;f.ops.special_projectile=NULL;assert(attack(&f,0,&r)&&r==ROW&&f.used==BASE);n++;
    init(&f);derived(&f);f.ops.special_projectile=NULL;assert(!attack(&f,0,&r)&&!r);n++;
    init(&f);f.call.character_info=0;assert(!attack(&f,0,&r)&&!r&&!f.n);n++;
    printf("PASS: %u exact original shared standard attack/count callback/order/negative fixture checks; no product actor or input\n",n);
}
