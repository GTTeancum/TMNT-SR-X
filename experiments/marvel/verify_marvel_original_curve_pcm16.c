/* Source-only native PCM16 quantizer test. Compare the former host lrintf
 * under the exact default nearest-even conversion, including all
 * int16 sample values and midpoint/tiny/one endpoint gains. */
#include "marvel_original_audio_curve.h"
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
int main(void)
{
    if(fesetround(FE_TONEAREST))return 1;
    uint64_t checked=0;
    for(int32_t z=INT16_MIN;z<=INT16_MAX;z++){
        for(unsigned n=0;n<=256;n++){
            float gains[]={n/256.f, n/255.f, nextafterf(n/256.f,0.f),nextafterf(n/256.f,1.f)};
            for(size_t i=0;i<sizeof gains/sizeof gains[0];i++){
                float g=gains[i];if(g>1.f)continue;
                volatile float f=g*(float)z;
                int16_t q=0;if(!marvel_original_audio_curve_pcm16(g,(int16_t)z,&q)||q!=lrintf(f)){
                    fprintf(stderr,"sample %d gain %.9g got %d expected %ld\n",z,g,q,lrintf(f));return 2;}
                ++checked;
            }
        }
    }
    int16_t q;if(marvel_original_audio_curve_pcm16(NAN,0,&q)||marvel_original_audio_curve_pcm16(-1,0,&q)||marvel_original_audio_curve_pcm16(2,0,&q))return 3;
    printf("PCM16 nearest-even exact: %llu comparisons\n",(unsigned long long)checked);
    return 0;
}
