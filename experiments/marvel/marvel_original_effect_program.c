#include "marvel_original_effect_program.h"
#include <string.h>
#include <math.h>
#define PS 0xffff0300u
#define VS 0xfffe0300u
static uint32_t u32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static uint16_t u16(const uint8_t*p){return (uint16_t)p[0]|(uint16_t)p[1]<<8;}
static float f32(uint32_t u){float f;memcpy(&f,&u,4);return f;}
/* Shader EXP is 2^x. NXDK pdclib exp2f is an unimplemented assert
 * stub. x87 F2XM1 on a fractional exponent plus FSCALE on its integer
 * part evaluates mathematical base2, without an exp(x*ln2) substitute.
 * Proprietary GPU approximation bits are not claimed. */
static float shader_exp2(float x)
{
#if (defined(TMNX_XBOX) && defined(__i386__)) || defined(TMNX_MARVEL_TEST_X87_EXP2)
    if(!isfinite(x))return x<0?0.f:x;
    if(x>=128.f)return INFINITY;if(x<=-150.f)return 0.f;
    int i=(int)x;if((float)i>x)i--;
    float exponent=(float)i,frac=x-exponent,result;
    __asm__ volatile("flds %2\n\tflds %1\n\tf2xm1\n\tfld1\n\tfaddp\n\tfscale\n\tfstp %%st(1)\n\tfstps %0"
       : "=m"(result) : "m"(frac),"m"(exponent) : "st");
    return result;
#else
    return exp2f(x);
#endif
}
static unsigned type(uint32_t u){return ((u>>28)&7)|((u>>8)&24);}
static unsigned index(uint32_t u){return u&2047;}
static unsigned mask(uint32_t u){return (u>>16)&15;}
static const char* str_at(const uint8_t*p,size_t n,size_t off)
{return off<n&&memchr(p+off,0,n-off)?(const char*)p+off:NULL;}
static unsigned nargs(unsigned op)
{
    switch(op){
    case 1:case 6:case 14:case 19:case 35:return 2; /* MOV RCP EXP FRC ABS */
    case 2:case 5:case 9:case 10:case 11:case 12:case 32:return 3; /* ADD MUL DP4 MIN MAX SLT POW */
    case 4:case 18:case 88:return 4; /* MAD LRP CMP */
    case 31:return 2;case 65:return 1;case 66:return 3;case 81:return 5;
    default:return 0;
    }
}
static bool dest_ok(uint32_t x,bool pixel,bool decl){
    unsigned t=type(x),i=index(x);
    if(!(x&0x80000000u)||(x&0x0000e000u)||!mask(x)||(x&0x0f000000u)||((x>>20)&15)>1)return false;
    if(t==0)return !decl&&i<32;
    if(t==1)return decl&&i<MARVEL_SOURCE_SHADER_INPUT;
    if(t==2)return !decl&&i<MARVEL_SOURCE_SHADER_CONST; /* DEF only validated caller */
    if(t==10)return decl&&pixel&&i<8;
    return (pixel?t==8:t==6)&&i<MARVEL_SOURCE_SHADER_OUTPUT;
}
static bool src_ok(uint32_t x,bool sampler)
{
    unsigned t=type(x),i=index(x),mod=(x>>24)&15;
    if(!(x&0x80000000u)||(x&0x0000e000u)||(mod!=0&&mod!=1&&mod!=11))return false;
    if(sampler)return t==10&&i<8&&!mod;
    return (t==0&&i<32)||(t==1&&i<MARVEL_SOURCE_SHADER_INPUT)||(t==2&&i<MARVEL_SOURCE_SHADER_CONST);
}
static bool ctab(MarvelSourceShaderProgram*p,const uint8_t*data,size_t length,uint32_t version)
{
    if(length<32||memcmp(data,"CTAB",4))return false;
    data+=4;length-=4;
    if(u32(data)!=28||u32(data+8)!=version)return false;
    uint32_t n=u32(data+12),off=u32(data+16);
    const char*creator=str_at(data,length,u32(data+4)),*target=str_at(data,length,u32(data+24));
    if(!n||n>MARVEL_SOURCE_SHADER_PARAMS||off>length||n>(length-off)/20||!creator||!target||
       strcmp(target,version==PS?"ps_3_0":"vs_3_0"))return false;
    for(size_t i=0;i<n;i++){
        const uint8_t*x=data+off+i*20;const char*name=str_at(data,length,u32(x));
        uint16_t set=u16(x+4),index=u16(x+6),count=u16(x+8);
        if(!name||!*name||!count||(set!=2&&set!=3)||(set==2&&(unsigned)index+count>MARVEL_SOURCE_SHADER_CONST)||(set==3&&(count!=1||index>=8)))return false;
        for(size_t j=0;j<i;j++)if(!strcmp(p->parameters[j].name,name))return false;
        /* Retain exact source CTAB names and register spans; actual
         * parameter values are source call operands, not assumed defaults. */
        p->parameters[i]=(MarvelShaderParameter){name,set,index,count};
    }
    p->parameter_count=n;return true;
}
static bool parse(MarvelSourceShaderProgram*out,const uint8_t*b,size_t n,uint32_t signature)
{
    if(n<12||u32(b)!=signature)return false;
    MarvelSourceShaderProgram p={.pixel=signature==PS};size_t at=4;bool comment=false;
    while(at+4<=n){
        uint32_t w=u32(b+at);at+=4;unsigned op=w&65535;
        if(w==0x0000ffffu){
            if(!comment||!p.instructions||!p.parameter_count)return false;
            if(p.pixel&&!p.output_mask[0])return false;
            p.bytecode=(MarvelCookedBytes){b,at};p.accepted=true;*out=p;return true;
        }
        if(op==0xfffe){
            size_t count=(w>>16)&32767;
            if(comment||p.instructions||!count||count>(n-at)/4||!ctab(&p,b+at,count*4,signature))return false;
            comment=true;at+=count*4;continue;
        }
        unsigned count=(w>>24)&15;
        if(!comment||!count||count!=nargs(op)||count>(n-at)/4||(w&0xf0ff0000u)||p.instructions>=512)return false;
        uint32_t a[5];for(unsigned i=0;i<count;i++)a[i]=u32(b+at+4*i);
        if(op==31){
            if(!dest_ok(a[1],p.pixel,true))return false;
            unsigned t=type(a[1]),r=index(a[1]),m=mask(a[1]),semantic=a[0]&15,si=(a[0]>>16)&15;
            if(t==1){if(p.input_mask[r])return false;p.input_mask[r]=m;p.input_semantic[r]=semantic;p.input_semantic_index[r]=si;}
            else if(t==10){if(a[0]!=0x90000000u||p.sampler_mask&(1u<<r))return false;p.sampler_mask|=1u<<r;}
            else if(t==6){if(p.output_mask[r])return false;p.output_mask[r]=m;p.output_semantic[r]=semantic;p.output_semantic_index[r]=si;}
            else return false;
        }else if(op==81){
            if(!dest_ok(a[0],p.pixel,false)||type(a[0])!=2||mask(a[0])!=15)return false;
            for(unsigned i=1;i<5;i++)if(!isfinite(f32(a[i])))return false;
        }else{
            if(!dest_ok(a[0],p.pixel,false)||type(a[0])==2||(op==65&&(!p.pixel||type(a[0])!=0)))return false;
            for(unsigned i=1;i<count;i++)if(!src_ok(a[i],op==66&&i==2))return false;
            if(op==66&&(!p.pixel||!(p.sampler_mask&(1u<<index(a[2])))))return false;
            if(p.pixel&&type(a[0])==8)p.output_mask[index(a[0])]|=mask(a[0]);
        }
        ++p.instructions;at+=count*4;
    }
    return false;
}
bool marvel_original_effect_decode(MarvelOriginalEffectProgram*out,MarvelCookedBytes raw)
{
    if(!out||out->accepted||!raw.data||raw.size<128||raw.size>128*1024||raw.size%4||u32(raw.data)!=0xfeff0901u)return false;
    MarvelSourceShaderProgram vs={0},ps={0};
    /* Effect container contains also CTAB version DWORDs. Admit exactly
     * one complete bounded executable stream per shader stage, requiring
     * the genuine leading CTAB and exact END. Never scan to a partial end. */
    for(size_t i=4;i+12<=raw.size;i+=4){
        uint32_t signature=u32(raw.data+i);if(signature!=PS&&signature!=VS)continue;
        MarvelSourceShaderProgram p={0};if(!parse(&p,raw.data+i,raw.size-i,signature))continue;
        if(signature==PS){if(ps.accepted)return false;ps=p;}
        else{if(vs.accepted)return false;vs=p;}
    }
    if(!vs.accepted||!ps.accepted)return false;
    *out=(MarvelOriginalEffectProgram){.raw=raw,.vertex=vs,.pixel=ps,.accepted=true};return true;
}
static const MarvelShaderParameter* param(const MarvelSourceShaderProgram*p,const char*n,unsigned set)
{
    if(!p||!p->accepted||!n||!*n)return NULL;
    for(size_t i=0;i<p->parameter_count;i++)if(p->parameters[i].register_set==set&&!strcmp(p->parameters[i].name,n))return p->parameters+i;
    return NULL;
}
bool marvel_source_shader_bind_constant(const MarvelSourceShaderProgram*p,MarvelSourceShaderInvocation*x,const char*n,const MarvelShaderVec*v,size_t count)
{
    const MarvelShaderParameter*a=param(p,n,2);
    if(!x||!a||!v||a->count!=count)return false;
    for(size_t i=0;i<count;i++){
        unsigned k=a->index+i;if(x->constant_mask[k])return false;
        for(unsigned c=0;c<4;c++)if(!isfinite(v[i].c[c]))return false;
    }
    for(size_t i=0;i<count;i++){unsigned k=a->index+i;x->constants[k]=v[i];x->constant_mask[k]=15;}
    return true;
}
bool marvel_source_shader_bind_sampler(const MarvelSourceShaderProgram*p,MarvelSourceShaderInvocation*x,const char*n)
{
    const MarvelShaderParameter*a=param(p,n,3);
    if(!x||!a||x->samplers&(1u<<a->index)||!(p->sampler_mask&(1u<<a->index)))return false;
    x->samplers|=1u<<a->index;return true;
}
typedef struct {MarvelShaderVec r[32],c[MARVEL_SOURCE_SHADER_CONST];uint8_t rm[32],cm[MARVEL_SOURCE_SHADER_CONST];} Reg;
static bool read(const MarvelSourceShaderInvocation*x,const Reg*r,uint32_t t,unsigned c,float*out)
{
    unsigned i=index(t),m=(t>>24)&15,k=(t>>(16+c*2))&3;const MarvelShaderVec*v;unsigned valid;
    switch(type(t)){
    case 0:if(i>=32)return false;v=r->r+i;valid=r->rm[i];break;
    case 1:if(i>=MARVEL_SOURCE_SHADER_INPUT)return false;v=x->input+i;valid=x->input_mask[i];break;
    case 2:if(i>=MARVEL_SOURCE_SHADER_CONST)return false;v=r->c+i;valid=r->cm[i];break;
    default:return false;
    }
    if(!(valid&(1u<<k)))return false;float f=v->c[k];
    if(m==1)f=-f;else if(m==11)f=fabsf(f);else if(m)return false;
    *out=f;return true;
}
static bool write(Reg*r,MarvelSourceShaderResult*out,uint32_t t,const MarvelShaderVec*v)
{
    unsigned i=index(t),m=mask(t);MarvelShaderVec*d;uint8_t*valid;
    if(type(t)==0){if(i>=32)return false;d=r->r+i;valid=r->rm+i;}
    else if(type(t)==6||type(t)==8){if(i>=MARVEL_SOURCE_SHADER_OUTPUT)return false;d=out->output+i;valid=out->mask+i;}
    else return false;
    for(unsigned c=0;c<4;c++)if(m&(1u<<c)){
        float f=v->c[c];if((t>>20)&1)f=fminf(fmaxf(f,0),1);
        if(!isfinite(f))return false;d->c[c]=f;*valid|=1u<<c;
    }return true;
}
bool marvel_source_shader_execute(const MarvelSourceShaderProgram*p,const MarvelSourceShaderInvocation*x,MarvelSourceShaderResult*out)
{
    if(!p||!p->accepted||!x||!out||x->samplers!=p->sampler_mask||(x->samplers&&!x->sample))return false;
    for(size_t i=0;i<MARVEL_SOURCE_SHADER_INPUT;i++)if((x->input_mask[i]&p->input_mask[i])!=p->input_mask[i])return false;
    for(size_t i=0;i<p->parameter_count;i++){const MarvelShaderParameter*a=p->parameters+i;
        if(a->register_set==2)for(unsigned k=0;k<a->count;k++)if(x->constant_mask[a->index+k]!=15)return false;}
    Reg r={0};memcpy(r.c,x->constants,sizeof r.c);memcpy(r.cm,x->constant_mask,sizeof r.cm);memset(out,0,sizeof *out);
    const uint8_t*b=p->bytecode.data;size_t n=p->bytecode.size,at=4;
    while(at+4<=n){
        uint32_t w=u32(b+at);at+=4;unsigned op=w&65535;
        if(w==0x0000ffffu){
            for(unsigned i=0;i<MARVEL_SOURCE_SHADER_OUTPUT;i++)if((out->mask[i]&p->output_mask[i])!=p->output_mask[i])return false;
            return at==n;
        }
        size_t count=op==0xfffe?((w>>16)&32767):((w>>24)&15);
        if(!count||count>(n-at)/4)return false;
        if(op==0xfffe||op==31){at+=count*4;continue;}
        if(count>5||count!=nargs(op))return false;
        uint32_t a[5];for(unsigned i=0;i<count;i++)a[i]=u32(b+at+4*i);
        at+=count*4;
        if(op==81){unsigned k=index(a[0]);if(k>=MARVEL_SOURCE_SHADER_CONST||type(a[0])!=2)return false;for(unsigned c=0;c<4;c++)r.c[k].c[c]=f32(a[c+1]);r.cm[k]=15;continue;}
        if(op==65){
            unsigned i=index(a[0]);if(i>=32||r.rm[i]!=15)return false;
            for(unsigned k=0;k<4;k++)if(r.r[i].c[k]<0){out->discarded=true;return true;}
            continue;
        }
        MarvelShaderVec v={0};unsigned dm=mask(a[0]);
        if(op==66){
            float u,wv;if(!read(x,&r,a[1],0,&u)||!read(x,&r,a[1],1,&wv)||!isfinite(u)||!isfinite(wv)||
              index(a[2])>=8||!(x->samplers&(1u<<index(a[2])))||!x->sample(x->sample_ctx,index(a[2]),u,wv,&v))return false;
        }else if(op==9){
            float dot=0,s,t;for(unsigned k=0;k<4;k++){if(!read(x,&r,a[1],k,&s)||!read(x,&r,a[2],k,&t))return false;dot+=s*t;}
            for(unsigned k=0;k<4;k++)v.c[k]=dot;
        }else if(op==6||op==14||op==32){
            float s,t=0;if(!read(x,&r,a[1],0,&s)||(op==32&&!read(x,&r,a[2],0,&t)))return false;
            float value=op==6?1.f/s:op==14?shader_exp2(s):powf(fabsf(s),t);
            for(unsigned k=0;k<4;k++)v.c[k]=value;
        }else{
            for(unsigned k=0;k<4;k++)if(dm&(1u<<k)){
                float s,t=0,u=0;
                if(!read(x,&r,a[1],k,&s)||(count>=3&&!read(x,&r,a[2],k,&t))||(count>=4&&!read(x,&r,a[3],k,&u)))return false;
                switch(op){
                case 1:v.c[k]=s;break;case 2:v.c[k]=s+t;break;case 4:v.c[k]=s*t+u;break;case 5:v.c[k]=s*t;break;
                case 10:v.c[k]=fminf(s,t);break;case 11:v.c[k]=fmaxf(s,t);break;case 12:v.c[k]=s<t?1.f:0.f;break;
                case 18:v.c[k]=s*t+(1.f-s)*u;break;case 19:v.c[k]=s-floorf(s);break;
                case 35:v.c[k]=fabsf(s);break;case 88:v.c[k]=s>=0?t:u;break;default:return false;
                }
            }
        }
        if(!write(&r,out,a[0],&v))return false;
    }
    return false;
}
bool marvel_source_shader_point_clamp(const MarvelSourceShaderSurface*s,float u,float v,MarvelShaderVec*out)
{
    if(!s||!s->rgba||!s->width||!s->height||s->width>16384||s->height>16384||s->stride<s->width||s->height>SIZE_MAX/s->stride||!out||!isfinite(u)||!isfinite(v))return false;
    size_t x=u<=0?0:u>=1?s->width-1:(size_t)(u*s->width),y=v<=0?0:v>=1?s->height-1:(size_t)(v*s->height);
    if(x>=s->width||y>=s->height)return false;uint32_t rgba=s->rgba[y*s->stride+x];
    for(unsigned i=0;i<4;i++)out->c[i]=(float)((rgba>>(i*8))&255)/255.f;return true;
}
