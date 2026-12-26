#!/usr/bin/env python3
"""Strict V27 host predicate from actual candidate runner; fixture only."""
import ast,sys
from pathlib import Path
tree=ast.parse(Path(sys.argv[1]).read_text())
node=next(n for n in ast.walk(tree) if isinstance(n,ast.If) and any(
    isinstance(c,ast.Raise) and isinstance(c.exc,ast.Call) and c.exc.args and
    isinstance(c.exc.args[0],ast.Constant) and c.exc.args[0].value==
    'LOAD missing exact retained same Main postboot actual source and completed render proof'
    for c in n.body))
reject=compile(ast.Expression(node.test),'<actual-native-handoff-receipt-gate>','eval')
r=[0]*656
r[299]=3010;r[453]=1;r[454]=63;r[487]=3100;r[488]=123456;r[489]=129600
r[537]=4;r[538]=1;r[539]=0
r[624:656]=[0x4d484f31,3010,3007,3099,123456,129600,900,1,1,3010,3007,1,
            3100,123456,129600,901,244,4,1,1,901,1,1,1,100,1,0,0,0,0,0,30]
assert not eval(reject,{},dict(r=r))
# Single-field mismatches, old/new identity, retained state, actual frame,
# exact source cube count, old preload/Save/no-consent and failure fields.
for i in (299,453,454,487,488,489,537,538,539,624,625,626,629,630,631,632,633,634,635,636,637,638,639,640,641,642,643,644,645,646,647,648,649,650,651,652,653,654):
 b=r.copy()
 if i in (630,643):b[i]=0
 if i==630:b[i]=901
 else:b[i]^=1 if i!=643 else 0
 assert eval(reject,{},dict(r=b)),i
print('actual extracted retained Main validator PASS one positive / 38 negative fixtures')
