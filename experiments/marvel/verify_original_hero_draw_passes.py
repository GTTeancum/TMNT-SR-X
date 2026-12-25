#!/usr/bin/env python3
"""Original release source anchors for Hero clip pass identity only.
No selected PlayerInfo, frame or native render is manufactured."""
import hashlib,sys
from pathlib import Path
import dnfile
from dncil.cil.body import CilMethodBody
from dncil.cil.body.reader import CilMethodBodyReaderBytes
def load(path,sha):
    b=Path(path).read_bytes();assert hashlib.sha256(b).hexdigest()==sha
    return dnfile.dnPE(data=b)
def method(p,i,n):
    m=p.net.mdtables.MethodDef.rows[i-1];assert str(m.Name)==n
    return {x.offset:x for x in CilMethodBody(CilMethodBodyReaderBytes(p.get_data(m.Rva,65536))).instructions}
def symbol(p,a,n):
    v=a.operand.value;assert str(p.net.mdtables.tables[v>>24].rows[(v&0xffffff)-1].Name)==n
def main(game,engine):
    g=load(game,'4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58')
    e=load(engine,'ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805')
    p=method(g,9705,'Render');symbol(g,p[0x12],'GetValue')
    assert p[0x17].opcode.name=='ldc.i4.3' and p[0x1a].opcode.name=='ret'
    symbol(g,p[0x2b],'RenderHeroSwapFX');assert p[0x31].operand.value==0x0600150f
    symbol(g,p[0x37],'_swapInFX');symbol(g,p[0x42],'Render')
    swap=method(g,9625,'RenderHeroSwapFX');symbol(g,swap[0x25],'_silhouettePaletteID')
    symbol(g,swap[0x30],'_heroSwapTrail');symbol(g,swap[0x36],'Render')
    # Independent swap-out animation is not a direct draw in this method.
    names=[str(g.net.mdtables.tables[x.operand.value>>24].rows[(x.operand.value&0xffffff)-1].Name)
           for x in swap.values() if x.opcode.name in ('call','callvirt','ldfld')]
    assert names.count('Render')==1 and '_heroSwapTrail' in names and not any('swapout' in n.lower() for n in names)
    c=method(g,5391,'Render')
    symbol(g,c[0x14],'get_ShouldRenderAnimator');symbol(g,c[0x5e],'Render')
    symbol(g,c[0x64],'get_ShouldRenderAnimator');symbol(g,c[0x6f],'get_IsVisibleOnScreen')
    symbol(g,c[0x7f],'get_VisibleAndRendered');symbol(g,c[0x8a],'_tintedFlashFX')
    symbol(g,c[0x8f],'get_Active');symbol(g,c[0x9d],'get_Animator');symbol(g,c[0xa3],'Render')
    symbol(g,c[0xf8],'_overlay');symbol(g,c[0x105],'get_Visible')
    symbol(g,c[0x118],'get_CurrentAnimationTextureID');symbol(g,c[0x11d],'set_CurrentAnimationTextureID')
    symbol(g,c[0x134],'get_Active');symbol(g,c[0x147],'get_Animator');symbol(g,c[0x14d],'Render')
    a=method(e,17769,'Render');symbol(e,a[2],'get_ShouldRenderAnimator')
    symbol(e,a[0x1f],'get_AnimatorOrientation');symbol(e,a[0x27],'get_Animator')
    symbol(e,a[0x32],'Render')
    h=method(g,5388,'RenderShadow');symbol(g,h[2],'get_IsVisibleOnScreen')
    symbol(g,h[0xa],'get_ShouldRenderShadow');symbol(g,h[0x13],'RenderShadowLayers')
    shadow=method(g,2388,'Render');symbol(g,shadow[0x19],'get_Visible')
    symbol(g,shadow[0x6e],'_blobAnimator');assert shadow[0x76].opcode.name=='ldc.i4.2'
    symbol(g,shadow[0xcb],'Render')
    web=method(g,9980,'Render')
    assert web[0xd].operand.value==0x060025e9
    symbol(g,web[0x13],'_webPullTipAnimator');symbol(g,web[0x18],'get_Visible')
    symbol(g,web[0x34],'_webPullTipAnimator');symbol(g,web[0x40],'Render')
    print('Original selected Hero actual render source pass anchors PASS (not a native frame)')
if __name__=='__main__':main(*sys.argv[1:])
