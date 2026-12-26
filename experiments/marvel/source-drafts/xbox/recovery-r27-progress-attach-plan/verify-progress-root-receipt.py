#!/usr/bin/env python3
"""Host structural fixture against actual candidate runner's exact new gate.
Tests no emulation, input, consent, native write, or gameplay."""
import ast
from pathlib import Path
import sys
tree=ast.parse(Path(sys.argv[1]).read_text())
node=next(n for n in ast.walk(tree) if isinstance(n,ast.If) and any(
    isinstance(c,ast.Raise) and isinstance(c.exc,ast.Call) and c.exc.args and
    isinstance(c.exc.args[0],ast.Constant) and c.exc.args[0].value==
    'LOAD missing exact actual four retained original SaveGame source progress roots'
    for c in n.body))
reject=compile(ast.Expression(node.test),'<actual-native-receipt-gate>','eval')
r=[0]*624
r[301]=5;r[537]=4
r[608:624]=[0x53505231,1,1,4,4,4,4,4,244,4,4,4,1,1,1,1]
assert not eval(reject,{},dict(r=r))
for index in [301,537,539,*range(608,624)]:
    broken=r.copy();broken[index]^=1
    assert eval(reject,{},dict(r=broken)),index
print('actual extracted strict source root receipt predicate: one positive, 19 one-field negative fixtures PASS')
