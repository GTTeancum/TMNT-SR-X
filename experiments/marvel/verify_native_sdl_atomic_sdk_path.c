/* Host contract fixture: actual pinned SDL_atomic.c, compiled in its
 * existing HAVE_GCC_ATOMICS path. Not a guest or audio occurrence test. */
#include <SDL_atomic.h>
#include <assert.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
static SDL_atomic_t hits;
static SDL_atomic_t cas_hits;
static void *add(void *ignored)
{
    (void)ignored;
    for (unsigned i=0;i<100000;i++) {
        (void)SDL_AtomicAdd(&hits,1);
        int old;
        do { old=SDL_AtomicGet(&cas_hits); }
        while (!SDL_AtomicCAS(&cas_hits,old,old+1));
    }
    return NULL;
}
int main(void)
{
    SDL_atomic_t x={0}; int a=1,b=2; void *ptr=&a;
    assert(SDL_AtomicGet(&x)==0);
    assert(SDL_AtomicSet(&x,17)==0 && SDL_AtomicGet(&x)==17);
    assert(!SDL_AtomicCAS(&x,16,21) && SDL_AtomicGet(&x)==17);
    assert(SDL_AtomicCAS(&x,17,21) && SDL_AtomicGet(&x)==21);
    assert(SDL_AtomicAdd(&x,-5)==21 && SDL_AtomicGet(&x)==16);
    assert(SDL_AtomicGetPtr(&ptr)==&a);
    assert(!SDL_AtomicCASPtr(&ptr,&b,NULL) && SDL_AtomicGetPtr(&ptr)==&a);
    assert(SDL_AtomicSetPtr(&ptr,&b)==&a && SDL_AtomicGetPtr(&ptr)==&b);
    assert(SDL_AtomicCASPtr(&ptr,&b,NULL) && SDL_AtomicGetPtr(&ptr)==NULL);
    enum {N=4}; pthread_t t[N];
    for(unsigned i=0;i<N;i++) assert(!pthread_create(t+i,NULL,add,NULL));
    for(unsigned i=0;i<N;i++) assert(!pthread_join(t[i],NULL));
    assert(SDL_AtomicGet(&hits)==N*100000 && SDL_AtomicGet(&cas_hits)==N*100000);
    puts("actual pinned SDL atomics path contract: CAS negative, pointer, old value and 4-thread add/CAS PASS");
    return 0;
}
