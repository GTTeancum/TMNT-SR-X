#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert not out.exists();out.mkdir(parents=True)
h=(p/'marvel_product_menu_control_runtime.h').read_text();c=(p/'marvel_product_menu_control_runtime.c').read_text()
def r(s,a,b):assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
key='typedef struct MarvelProductMenuControlRuntimeRow{'
h=r(h,key,'''typedef struct MarvelProductMissionRenderStepOps {
 void*ctx;
 bool(*owns_actual_install)(void*,const MarvelNativeMenuControl*);
 bool(*owns_actual_render)(void*,const MarvelNativeMenuControl*,float x,float y,float depth);
 /* Original delegate #1885 has no position parameter. Actual renderer
    current target/offset and same typed Mission dictionary own this. */
 bool(*render_actual_lines)(void*,const MarvelNativeMenuControl*);
} MarvelProductMissionRenderStepOps;
'''+key)
key=' MarvelProductMenuSelectionOwner *selection;';h=r(h,key,key+'\n const MarvelProductMissionRenderStepOps *mission_render_step;')
key='bool marvel_product_menu_controls_set_colors(MarvelProductMenuControlRuntime*,const MarvelNativeMenuControl*,uint32_t,uint32_t);'
h=r(h,key,key+'''
/* #1881 installs original RenderLines delegate only after base Init.
 * No constructor-time delegate or synthetic line rendering. */
bool marvel_product_menu_controls_bind_mission_render_step(MarvelProductMenuControlRuntime*,const MarvelNativeMenuControl*,const MarvelProductMissionRenderStepOps*);
bool marvel_product_menu_controls_draw_mission_render_step(void*,const MarvelNativeMenuControl*,float,float,float);
''')
c=r(c,'static bool basic(','''static bool mission_render_step(const MarvelNativeMenuControl*n){
 return type(n,T(RenderStepControl))&&n->typed&&n->ordinal==3&&n->source==n->typed->nodes+3&&
    n->typed->count==92&&n->typed->field_count==920&&marvel_cooked_string_equals(n->typed->key,"Menu\\\\Project\\\\MissionSelect")&&
    marvel_cooked_string_equals(n->source->base.name,"RenderLines")&&n->source->parent==2&&
    !n->source->field_count&&!n->source->child_count&&
    marvel_cooked_string_equals(n->typed->nodes[2].base.name,"StoryGroup");
}
static bool basic(''')
c=r(c,' }else if(!basic(n))return fail(r); /* unsupported source virtual class */',''' }else if(!basic(n)&&!mission_render_step(n))return fail(r); /* unsupported source virtual class */
 /* #13813 RenderStepControl constructor only calls MenuObject.ctor.
    CLR null actual delegate remains null until original #1881 setter. */''')
c+='''\nbool marvel_product_menu_controls_bind_mission_render_step(MarvelProductMenuControlRuntime*r,const MarvelNativeMenuControl*n,const MarvelProductMissionRenderStepOps*h)
{
 MarvelProductMenuControlRuntimeRow*q=row(r,n);
 if(!q||!mission_render_step(n)||q->node!=n||!q->constructed||!q->initialized||!q->derived||q->resets||
    q->mission_render_step||!r->tree->source_initialized||!h||!h->ctx||!h->owns_actual_install||!h->owns_actual_render||
    !h->render_actual_lines||!h->owns_actual_install(h->ctx,n))return false;
 q->mission_render_step=h;return true;
}
bool marvel_product_menu_controls_draw_mission_render_step(void*u,const MarvelNativeMenuControl*n,float x,float y,float depth)
{
 MarvelProductMenuControlRuntimeRow*q=row(u,n);
 if(!q||!mission_render_step(n)||q->node!=n||!q->derived||!q->resets||!q->mission_render_step||
    !isfinite(x)||!isfinite(y)||!isfinite(depth))return false;
 const MarvelProductMissionRenderStepOps*h=q->mission_render_step;
 /* #13812 first performs base MenuObject.Render (presenter), then
    invokes the actual bound delegate. No fake empty callback. */
 return h->owns_actual_render(h->ctx,n,x,y,depth)&&h->render_actual_lines(h->ctx,n);
}
'''
# Exact presenter file name selected by provided source predecessor hash.
sources=[x for x in p.glob('*.c') if hashlib.sha256(x.read_bytes()).hexdigest().startswith('d32dee52')]
assert len(sources)==1,sources
q=sources[0];s=q.read_text()
s=r(s,'    }else if(type(n,T(RenderStepControl))){\n        if(!p->ops->draw_render_step(p->ops->ctx,n,x,y,depth))return false;\n    }else if(!type(n,T(GroupControl))&&!type(n,T(SubMenuControl)))return false;','    }else if(!type(n,T(GroupControl))&&!type(n,T(SubMenuControl))&&!type(n,T(RenderStepControl)))return false;')
key='    /* SubMenuControl.Render #14416: base MenuObject.Render first, THEN'
s=r(s,key,'    /* RenderStepControl.Render #13812 calls base MenuObject.Render\n     * first, then invokes the source delegate (if installed). */\n    if(type(n,T(RenderStepControl)))return p->ops->draw_render_step(p->ops->ctx,n,x,y,depth);\n'+key)
for n,v,e in [('marvel_product_menu_control_runtime.h',h,'35035e28fe3438be12e4dcadc49c861e5ae6abebb44e28bf380d10f7b74c6c6a'),('marvel_product_menu_control_runtime.c',c,'4b217505a5a3e3969641b88afabde31be49ab3fc19b9fbd981f92eaf180a0b65'),(q.name,s,'d76fe0bb19bb741cf97aa3575e61a0664d79665cbfd5e3bb8a48d55549de7217')]:
 b=v.encode();assert hashlib.sha256(b).hexdigest()==e,(n,hashlib.sha256(b).hexdigest());(out/n).write_bytes(b)
