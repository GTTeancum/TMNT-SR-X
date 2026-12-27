#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert p.resolve()!=out.resolve() and not out.exists()
raw=p.read_bytes();assert hashlib.sha256(raw).hexdigest()=="29cefdb409158d71a8ba272c2aa7f38906ff5643f2d3b84aa950286ca0ad8502";source=raw.decode()
def R(s,a,z):
 assert s.count(a)==1;return s.replace(a,z)
source=R(source,'#if defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)\n#if defined(TMNX_MARVEL_MAIN_ONLY_HANDOFF_REGRESSION)','#if defined(TMNX_MARVEL_CANONICAL_PHYSICAL_TITLE_SOURCE) && !defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)\n#error "canonical source requires genuine physical title route"\n#endif\n#if defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)\n#if defined(TMNX_MARVEL_MAIN_ONLY_HANDOFF_REGRESSION)')
source=R(source,'    marvel_product_retained_main_title_route_owns_first(&a->retained_title_route,n,p,old);\n}\n#endif','''    marvel_product_retained_main_title_route_owns_first(&a->retained_title_route,n,p,old);
}
#ifdef TMNX_MARVEL_CANONICAL_PHYSICAL_TITLE_SOURCE
static bool root_canonical_title_join(void*u,const MarvelProductNativeTitleInput*n,const MarvelSourceInputRegistry*i,MarvelCanonicalTitleJoinPhase phase){NativeApp*a=u;
 return root(a)&&n==&a->title_input&&i==&a->data.input&&marvel_product_retained_main_title_route_owns_canonical(&a->retained_title_route,n,i,phase);
}
#endif
#endif''')
source=R(source,' a->title_input_ops.owns_actual_first_title_route=root_first_title_route;\n#endif',''' a->title_input_ops.owns_actual_first_title_route=root_first_title_route;
#ifdef TMNX_MARVEL_CANONICAL_PHYSICAL_TITLE_SOURCE
 a->title_input_ops.owns_actual_canonical_title_join=root_canonical_title_join;
#endif
#endif''')
b=source.encode();assert hashlib.sha256(b).hexdigest()=="8358c0e32a981fb36f8f5f6b6d5c05c2c1e7e4ceecaec38fbbc88be47d0a5c2b";out.write_bytes(b)
