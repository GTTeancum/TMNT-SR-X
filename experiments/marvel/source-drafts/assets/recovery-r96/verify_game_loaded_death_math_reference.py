"""Independent source IL math fingerprint for actual typed GameSettings fields.
No native source object or artwork generated."""
import math,struct,hashlib
def f(v):return struct.unpack('<f',struct.pack('<f',v))[0]
def clamp(x):return min(f(1),max(f(0),x))
def snap(x,n):
    v=f(x*f(max(n,1)))
    # Original #12394 Math.Round(double, MidpointRounding.AwayFromZero).
    return f(f(math.copysign(math.floor(abs(v)+.5),v))/f(max(n,1)))
def lerp(a,b,t):
    t=clamp(t)
    return bytes(min(255,max(0,int(f(f(a[i])+f(f(f(b[i])-f(a[i]))*t))))) for i in range(4))
step=f(.01);start=f(.5);blend=f(0);hold=f(.1);end=f(0);fade=f(.15)
smooth=math.ceil(float(f(f(f(f(start+blend)+hold)+f(end*1))/step)))
dim=math.ceil(float(f(fade/step)))
assert (smooth,dim)==(61,16)
pre=[255,0,0,127];other=[0,0,0,84]
a=[]
for i in range(smooth):
    t=f(f(i)*step)
    if t<start:a.append(lerp(pre,other,snap(clamp(f(t/start)),16)))
    else:a.append(lerp(other,other,f(1)))
b=[lerp(other,other,clamp(f(f(f(i)*step)/fade))) for i in range(dim)]
for v,want in [(a,'7d3afe5a9cca4659b83a139847ae655f81a48a4e78a25046ddefdc00055587e7'),(b,'8baeb396dbf0843017ece44a348f3c4cbb268926dcfa17092768e0c098da8f17'),(a+b,'db28002253b29126dcc7b9c30dfa29037c9aeaa3a698d30083a6c98a335efef7')]:
    assert hashlib.sha256(b''.join(v)).hexdigest()==want
print('Independent actual source authored settings float32/AwayFromZero/Color.Lerp reference 61+16=77 hashes PASS')
