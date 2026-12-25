/* Host x86/x64 math-only check of the actual native x87 implementation,
 * not actual proprietary shader hardware precision or guest rendering. */
#define TMNX_MARVEL_TEST_X87_EXP2 1
#include "marvel_original_effect_program.c"
#include <assert.h>
#include <stdio.h>
static uint32_t bits(float f){uint32_t x;memcpy(&x,&f,4);return x;}
int main(void){
    unsigned worst=0;
    for(int j=-150*4096;j<128*4096;j++){
        float x=(float)j/4096.f,a=shader_exp2(x),b=exp2f(x);
        unsigned u=bits(a),v=bits(b),d=u>v?u-v:v-u;
        if(d>worst)worst=d;
        assert(d<=1);
    }
    assert(shader_exp2(-150)==0.f&&shader_exp2(0)==1.f&&shader_exp2(10)==1024.f&&isinf(shader_exp2(128)));
    printf("x87 mathematical shader EXP verified %u lattice inputs, max %u float ULP against host exp2f, no guest/GPU parity claim\n",278u*4096u,worst);
}
