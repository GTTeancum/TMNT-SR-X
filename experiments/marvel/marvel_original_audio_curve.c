#include "marvel_original_audio_curve.h"
#include <math.h>
#include <string.h>
/* Actual original ordinary fmodstudio.dll SHA256
 * e712751909b557cba378baeb605f20bea5e50dc2a540cca549a41338a63cd6a5.
 * CURV source loader A9A10 calls B61D0 -> DD8E0 (mode0 prepare),
 * DD6F0 integer timeline uses current point and DD950/DDA27 shape.
 * Math helper 10E610's finite SSE path is expf, range reduction by
 * 64/log(2) and the 64 standard powers 2^(j/64), polynomial residual.
 * These constants are mathematical, not source asset content. Preserve
 * exact floating-point intermediate precision (also on Xbox x87). */
static const double exp2_fraction[64]={
    0x1.0000000000000p+0, 0x1.02c9a3e778061p+0, 0x1.059b0d3158574p+0, 0x1.0874518759bc8p+0,
    0x1.0b5586cf9890fp+0, 0x1.0e3ec32d3d1a2p+0, 0x1.11301d0125b51p+0, 0x1.1429aaea92de0p+0,
    0x1.172b83c7d517bp+0, 0x1.1a35beb6fcb75p+0, 0x1.1d4873168b9aap+0, 0x1.2063b88628cd6p+0,
    0x1.2387a6e756238p+0, 0x1.26b4565e27cddp+0, 0x1.29e9df51fdee1p+0, 0x1.2d285a6e4030bp+0,
    0x1.306fe0a31b715p+0, 0x1.33c08b26416ffp+0, 0x1.371a7373aa9cbp+0, 0x1.3a7db34e59ff7p+0,
    0x1.3dea64c123422p+0, 0x1.4160a21f72e2ap+0, 0x1.44e086061892dp+0, 0x1.486a2b5c13cd0p+0,
    0x1.4bfdad5362a27p+0, 0x1.4f9b2769d2ca7p+0, 0x1.5342b569d4f82p+0, 0x1.56f4736b527dap+0,
    0x1.5ab07dd485429p+0, 0x1.5e76f15ad2148p+0, 0x1.6247eb03a5585p+0, 0x1.6623882552225p+0,
    0x1.6a09e667f3bcdp+0, 0x1.6dfb23c651a2fp+0, 0x1.71f75e8ec5f74p+0, 0x1.75feb564267c9p+0,
    0x1.7a11473eb0187p+0, 0x1.7e2f336cf4e62p+0, 0x1.82589994cce13p+0, 0x1.868d99b4492edp+0,
    0x1.8ace5422aa0dbp+0, 0x1.8f1ae99157736p+0, 0x1.93737b0cdc5e5p+0, 0x1.97d829fde4e50p+0,
    0x1.9c49182a3f090p+0, 0x1.a0c667b5de565p+0, 0x1.a5503b23e255dp+0, 0x1.a9e6b5579fdbfp+0,
    0x1.ae89f995ad3adp+0, 0x1.b33a2b84f15fbp+0, 0x1.b7f76f2fb5e47p+0, 0x1.bcc1e904bc1d2p+0,
    0x1.c199bdd85529cp+0, 0x1.c67f12e57d14bp+0, 0x1.cb720dcef9069p+0, 0x1.d072d4a07897cp+0,
    0x1.d5818dcfba487p+0, 0x1.da9e603db3285p+0, 0x1.dfc97337b9b5fp+0, 0x1.e502ee78b3ff6p+0,
    0x1.ea4afa2a490dap+0, 0x1.efa1bee615a27p+0, 0x1.f50765b6e4540p+0, 0x1.fa7c1819e90d8p+0
};
static float fround(float x){volatile float y=x;return y;}
static double dround(double x){volatile double y=x;return y;}
/* Original finite range is safely inside normal exponent bounds for
 * authored mode0 shapes [-1,1] and timeline fraction [0,1]. */
static float source_exp(float input)
{
    double x=(double)input,scaled=dround(x*0x1.71547652b82fep+6);
    int n=(int)scaled;if((double)n>scaled)n--;double fraction=dround(scaled-n);
    if(fraction>.5||(fraction==.5&&(n&1)))n++;
    unsigned i=(unsigned)n&63u;int exponent=(n-(int)i)/64;
    double rem=dround(x-dround((double)n*0x1.62e42fefa39efp-7));
    double poly=dround(dround(rem*0x1.5555555555555p-3)+0.5);
    double residual=dround(dround(dround(rem*rem)*poly)+rem);
    double z=dround(dround(residual*exp2_fraction[i])+exp2_fraction[i]);
    return fround((float)dround(ldexp(z,exponent)));
}
bool marvel_original_audio_curve_prepare(MarvelOriginalAudioCurve*c,const MarvelOriginalLayerCurvePoint p[2])
{
    if(!c||c->accepted||!p||p[0].position>=p[1].position||p[0].mode||p[1].mode||
       !isfinite(p[0].value)||!isfinite(p[1].value)||p[0].value<0||p[0].value>1||p[1].value<0||p[1].value>1||
       !isfinite(p[0].shape)||fabsf(p[0].shape)>1||!isfinite(p[1].shape)||fabsf(p[1].shape)>1)return false;
    MarvelOriginalAudioCurve t={.points={p[0],p[1]}};
    /* Original source shape threshold + exact scale stored in actual DLL. */
    if(fabsf(p[0].shape)>=0.005779999773949385f){t.a=fround(6.952197551727295f*p[0].shape);if(t.a!=0)t.inv=fround(1.f/fround(source_exp(t.a)-1.f));}
    t.accepted=isfinite(t.a)&&isfinite(t.inv);if(!t.accepted)return false;*c=t;return true;
}
bool marvel_original_audio_curve_eval(const MarvelOriginalAudioCurve*c,uint32_t at,float*out)
{
    if(!c||!c->accepted||!out)return false;
    const MarvelOriginalLayerCurvePoint*a=c->points,*b=a+1;
    if(at<a->position){*out=a->value;return true;}if(at>=b->position){*out=b->value;return true;}
    float x=fround(fround((float)(at-a->position))/fround((float)(b->position-a->position)));
    if(a->shape!=0&&c->a!=0)x=fround(fround(source_exp(fround(c->a*x))-1.f)*c->inv);
    *out=fround(fround(fround(b->value-a->value)*x)+a->value);
    return isfinite(*out)&&*out>=0&&*out<=1;
}

bool marvel_original_audio_curve_pcm16(float gain,int16_t sample,int16_t*out)
{
    if(!out||!isfinite(gain)||gain<0.f||gain>1.f)return false;
    /* Force binary32 even on Xbox x87. PCM16 * [0,1] is bounded and
     * truncating conversion always valid. Fraction +/-0.5 is exact;
     * an odd integral neighbor rounds away from zero on a midpoint. */
    float value=fround(gain*(float)sample);
    int32_t whole=(int32_t)value;
    float fraction=fround(value-(float)whole);
    if(fraction>.5f||(fraction==.5f&&whole%2))++whole;
    else if(fraction<-.5f||(fraction==-.5f&&whole%2))--whole;
    if(whole<INT16_MIN||whole>INT16_MAX)return false;
    *out=(int16_t)whole;
    return true;
}
