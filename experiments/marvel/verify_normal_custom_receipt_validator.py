#!/usr/bin/env python3
"""Host-only AST validator fixture; no game asset, native source or media execution."""
import ast,pathlib,sys
t=ast.parse(pathlib.Path(sys.argv[1]).read_text())
nodes=[n for n in ast.walk(t) if isinstance(n,ast.If) and any(isinstance(x,ast.Raise) and 'LOAD missing exact natural normal Main receipt' in ast.unparse(x) for x in n.body)]
assert len(nodes)==1
test=compile(ast.Expression(nodes[0].test),'<host validator AST>','eval')
r=[0]*576
r[2]=0x4e424c31;r[3]=29;r[299]=123;r[300]=2;r[308]=0;r[368]=r[299]
for i in [472,481,485,486,473,482,487,491,492,493,494,495,500,501,502,503,504,505]:r[i]=1
r[475]=r[489]=480*270;r[484]=640*360;r[478]=r[490]=5755;r[479]=r[496]=r[498]=4787200
r[367]=r[487];r[365]=r[488];r[366]=r[489]
def rejected(w):return eval(test,{'r':w,'pcm':w[479]|(w[480]<<32)})
assert not rejected(r)
for idx,val in [(475,640*360),(484,480*270),(484,0),(489,640*360),(490,5754),(496,4787199),(498,4787201),(485,0),(506,1),(303,1),(368,124),(486,0),(3,28)]:
 w=r.copy();w[idx]=val;assert rejected(w),(idx,val)
print('Host validator positive fixture accepted; 13 negative receipt mutations rejected.')
