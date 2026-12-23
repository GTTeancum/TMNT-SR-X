"""Strict full source ParticleSystemProjectReadWriter #2087 fields.
Schema is explicit original setter/read order from serializers #2057,
#2063, #2069 and #2075. Preserve every field and source list ordinal.
No source/native execution or stock emitter assumptions.
"""
import struct,zlib,argparse,json,hashlib
from pathlib import Path

SCHEMA = {'ParticleEmitterInstance': [('AttachToSystem', 'b'), ('ClusterID', 'i'), ('EmitterInstanceDelay', 'f'), ('Offset', 'fff'), ('PatternID', 'i'), ('Stopped', 'b')], 'ParticleInstance': [('Angle', 'ff'), ('AngleScatter', 'ff'), ('AngleSpreadMax', 'ff'), ('AngleSpreadMin', 'ff'), ('AngleSpreadPerExtraParticle', 'ff'), ('AttachSpawnPointToSystem', 'b'), ('AttachToSystem', 'b'), ('BounceEnabled', 'b'), ('BounceLimitMax', 'i'), ('BounceLimitMin', 'i'), ('BouncePerpendicularSpeedRatioMax', 'f'), ('BouncePerpendicularSpeedRatioMin', 'f'), ('BounceSurfaceSpeedRatioMax', 'f'), ('BounceSurfaceSpeedRatioMin', 'f'), ('Disabled', 'b'), ('Hidden', 'b'), ('HorizontalFlipped', 'b'), ('Offset', 'fff'), ('OffsetStep', 'fff'), ('ParticleInstanceDelay', 'f'), ('PatternID', 'i'), ('Priority', 'priority'), ('RotationAngle', 'f'), ('RotationClockwise', 'b'), ('RotationDelayMax', 'f'), ('RotationDelayMin', 'f'), ('SpawnChance', 'f'), ('SpawnExtraParticlesPerEmit', 'i'), ('SpawnIntervalMax', 'f'), ('SpawnIntervalMin', 'f'), ('SpawnMaxLoops', 'i'), ('SpawnRangeMax', 'fff'), ('SpawnRangeMin', 'fff'), ('SpawnScatter', 'fff'), ('SpawnShape', 'i'), ('SpeedRatioMax', 'f'), ('SpeedRatioMin', 'f'), ('TargetEnabled', 'b'), ('TargetOffset', 'fff'), ('TimeLimitOverrideEnabled', 'b'), ('TimeLimitOverrideMax', 'f'), ('TimeLimitOverrideMin', 'f'), ('VerticalFlipped', 'b')], 'ParticlePattern': [('AnimationPath', 's'), ('AudioMesssageEnabled', 'b'), ('BlinkNearDeath', 'b'), ('Disabled', 'b'), ('DisappearAtEndSpeed', 'b'), ('DisappearAtTarget', 'b'), ('EnableMidSpeedAdjust', 'b'), ('EndAngularSpeed', 'ff'), ('EndAnimation', 'animation'), ('EndAnimationEnabled', 'b'), ('EndHoldLastFrame', 'b'), ('EndScale', 'f'), ('EndSpeed', 'fff'), ('GravityAccel', 'fff'), ('GravityEndSpeed', 'fff'), ('GravityStartSpeedMax', 'fff'), ('GravityStartSpeedMin', 'fff'), ('Hidden', 'b'), ('IdleAnimation', 'animation'), ('IdleAnimationLoopCount', 'i'), ('IdleHoldLastFrame', 'b'), ('MidAccel', 'fff'), ('MidAccelDelay', 'f'), ('MidAngularAccel', 'ff'), ('MidAngularSpeed', 'ff'), ('MidSpeed', 'fff'), ('Name', 's'), ('RotationSnap90', 'b'), ('RotationSpeed', 'f'), ('ScaleSpeed', 'f'), ('SpawnEmitterOnDeathClusterID', 'i'), ('SpawnEmitterOnStartClusterID', 'i'), ('StartAccel', 'fff'), ('StartAccelDelay', 'f'), ('StartAngularAccel', 'ff'), ('StartAngularSpeed', 'ff'), ('StartAnimation', 'animation'), ('StartAnimationEnabled', 'b'), ('StartScale', 'f'), ('StartScaleDelay', 'f'), ('StartSpeed', 'fff'), ('TimeLimitMax', 'f'), ('TimeLimitMin', 'f')]}

class Reader:
    def __init__(self, data):self.data=data;self.at=0
    def take(self,n):
        if n<0 or self.at+n>len(self.data):raise ValueError("truncated source particle project")
        a=self.data[self.at:self.at+n];self.at+=n;return a
    def i(self):return struct.unpack("<i",self.take(4))[0]
    def f(self):return struct.unpack("<f",self.take(4))[0]
    def b(self):
        v=self.take(1)[0]
        if v not in (0,1):raise ValueError("invalid boolean")
        return bool(v)
    def s(self):
        n=0
        for shift in range(0,35,7):
            v=self.take(1)[0];n|=(v&127)<<shift
            if not v&128:return self.take(n).decode("utf-8")
        raise ValueError("invalid managed string")
    def tag(self,name):
        if self.s()!="ParisSerializer."+name+"ReadWriter":raise ValueError("wrong typed reader "+name)
    def count(self):
        n=self.i()
        if n<0 or n>100000:raise ValueError("invalid source list extent")
        return n
    def animation(self):
        self.tag("AnimationID");return self.s()
    def priority(self):
        self.tag("RenderPriorityID");return self.s()
    def row(self,name):
        self.tag(name)
        out={}
        for field,kind in SCHEMA[name]:
            if kind in ("priority","animation"):value=getattr(self,kind)()
            else:
                values=[getattr(self,k)() for k in kind];value=values[0] if len(values)==1 else values
            out[field]=value
        return out
    def emitter_pattern(self):
        self.tag("ParticleEmitterPattern")
        out=dict(EmitterClassDelay=self.f(),Looping=self.b(),Name=self.s())
        out["ParticleInstances"]=[self.row("ParticleInstance") for _ in range(self.count())]
        out["Stopped"]=self.b();return out

def parse(data):
    r=Reader(data);r.tag("ParticleSystemProject")
    root=dict(EmitterInstances=[r.row("ParticleEmitterInstance") for _ in range(r.count())],
              EmitterPatterns=[r.emitter_pattern() for _ in range(r.count())],
              ParticlePatterns=[r.row("ParticlePattern") for _ in range(r.count())])
    if r.at!=len(data):raise ValueError("trailing particle project data")
    return root

def decode(path):
    z=zlib.decompressobj(-15);data=z.decompress(Path(path).read_bytes(),128*1024*1024)
    if not z.eof or z.unused_data or z.unconsumed_tail:raise ValueError("incomplete source transport")
    return data
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("project",nargs="+",type=Path)
    p.add_argument("--private-receipt",type=Path);a=p.parse_args();out={}
    for path in a.project:
        data=decode(path);root=parse(data)
        row=dict(decoded_sha256=hashlib.sha256(data).hexdigest(),decoded_bytes=len(data),source=root)
        out[str(path)]=row
        print(path.name,"typed EOF",len(data),"emitters",len(root["EmitterInstances"]),
              "emitter patterns",len(root["EmitterPatterns"]),"particle patterns",len(root["ParticlePatterns"]),
              "animator keys",sorted({p["AnimationPath"] for p in root["ParticlePatterns"] if p["AnimationPath"]}))
        try:parse(data[:-1])
        except ValueError:pass
        else:raise AssertionError("truncation unexpectedly accepted")
    if a.private_receipt:a.private_receipt.write_text(json.dumps(out,indent=2)+"\n")
