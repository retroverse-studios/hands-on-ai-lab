# The first experiment, 2026-11-29: does XOR learn with whole numbers at all?
# Superseded by sims/nn_model.py, which is the specification. Kept for the record.
# Run: python3 sims/xor_fixed.py   (takes under a minute)
# XOR with integer-only maths as a 6507 would do it.
# activations: 0..255 means 0..1. weights: signed 16-bit, 8.8 (256 = 1.0).
# sigmoid: 256-entry ROM table indexed by clamp(sum/32)+128, i.e. input range -4..+4.
import math, random, sys
LUT=[min(255,max(0,round(255/(1+math.exp(-((i-128)/32)))))) for i in range(256)]
def sig(s):  # s in 8.8
    i=(s>>5)+128; i=0 if i<0 else 255 if i>255 else i; return LUT[i]
def run(H,seed,lr_shift=1,max_ep=5000):
    r=random.Random(seed)
    w1=[[r.randint(-256,256) for _ in range(3)] for _ in range(H)]  # 2 inputs + bias
    w2=[r.randint(-256,256) for _ in range(H+1)]
    data=[(0,0,0),(0,255,255),(255,0,255),(255,255,0)]
    for ep in range(max_ep):
        ok=0
        for a,b,t in data:
            x=[a,b,255]
            h=[sig(sum(w*xi for w,xi in zip(w1[j],x))>>8) for j in range(H)]
            hb=h+[255]
            o=sig(sum(w*hi for w,hi in zip(w2,hb))>>8)
            ok+= (o>127)==(t>127)
            d_o=((t-o)*((o*(255-o))>>8))>>8          # delta out, ~8-bit
            for j in range(H):
                d_h=((d_o*w2[j]>>8)*((h[j]*(255-h[j]))>>8))>>8
                for k in range(3): w1[j][k]+= (d_h*x[k]>>8)<<lr_shift
            for j in range(H+1): w2[j]+= (d_o*hb[j]>>8)<<lr_shift
            for row in w1+[w2]:
                for k in range(len(row)): row[k]=max(-32768,min(32767,row[k]))
        if ok==4: return ep
    return None
for H in (2,3,4):
  for lr in (1,2,3):
    res=[run(H,s,lr) for s in range(100)]
    good=[e for e in res if e is not None]
    print(f"hidden={H} lr=2^{lr}: learned {len(good)}/100", f"median epochs {sorted(good)[len(good)//2]}" if good else "")
