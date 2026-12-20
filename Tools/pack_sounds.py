#!/usr/bin/env python3
"""Build deterministic BPB2/FLAC banks from the credited source recordings.
Dependencies: numpy, scipy, soundfile. Original sources and licences: Sound/NOTICE.md.
"""
import argparse, io, json, re, struct, hashlib
from pathlib import Path
import numpy as np
import soundfile as sf
from scipy.signal import butter, sosfilt, resample_poly

RATE=44100

def pitch(name):
 m=re.search(r'([A-Ga-g])([#bs]?)(-?\d)',name)
 return (int(m[3])+1)*12+dict(C=0,D=2,E=4,F=5,G=7,A=9,B=11)[m[1].upper()]+({'#':1,'s':1,'b':-1}.get(m[2],0))

def prepare(x,rate,seconds):
 x=np.asarray(x,dtype=np.float64)
 if x.ndim==1:x=x[:,None]
 x=x[:int(seconds*rate)]
 x=sosfilt(butter(2,25,'highpass',fs=rate,output='sos'),x,axis=0)
 if rate!=RATE:
  from math import gcd
  g=gcd(rate,RATE);x=resample_poly(x,RATE//g,rate//g,axis=0)
 n=min(len(x)//3,int(RATE*.06));x[-n:]*=np.linspace(1,0,n)[:,None]**2
 return x.astype(np.float32)

def write(path,items):
 meta=[]
 with path.open('wb') as f:
  f.write(b'BPB2'+struct.pack('<II',1,len(items)))
  for info,x,source in items:
   x=np.clip(x,-.98,.98);b=io.BytesIO();sf.write(b,x,RATE,format='FLAC',subtype='PCM_16');blob=b.getvalue()
   kind,root,art,lo,hi,rr=info
   f.write(struct.pack('<10I',kind,root,art,lo,hi,rr,RATE,len(x),x.shape[1],len(blob)));f.write(blob)
   meta.append(dict(kind=kind,root=root,art=art,velocity=[lo,hi],round_robin=rr,frames=len(x),channels=x.shape[1],source=source))
 return dict(file=path.name,count=len(items),bytes=path.stat().st_size,sha256=hashlib.sha256(path.read_bytes()).hexdigest(),samples=meta)

def main():
 p=argparse.ArgumentParser();p.add_argument('--guitar',type=Path,required=True);p.add_argument('--bass',type=Path,required=True);p.add_argument('--drums',type=Path,required=True);p.add_argument('--out',type=Path,required=True);a=p.parse_args();a.out.mkdir(parents=True,exist_ok=True)
 guitar=[]
 for f in sorted(a.guitar.rglob('*.flac')):
  x,rate=sf.read(f);x=prepare(x,rate,6);soft='soft' in f.stem;rr=int(f.stem.split('_')[-1])-1
  guitar.append(((0,pitch(f.stem),0,1 if soft else 93,92 if soft else 127,rr),x,f.name))
 # Preserve dynamic relationships and take-to-take variation by using one scale for each instrument.
 peak=max(np.max(abs(x)) for _,x,_ in guitar)
 guitar=[(m,x*(.78/peak),s) for m,x,s in guitar]
 bass=[]
 for f in sorted(a.bass.glob('*.wav')):
  x,rate=sf.read(f);x=prepare(x,rate,4.2);pick=f.name.startswith('babyblue');layer=f.stem.split('_')[-2]
  lo,hi=(1,94) if layer in ('f','mf') else (95,127)
  if not pick:lo,hi=(1,94) if layer=='mf' else (95,127)
  # The source maps are intentionally an octave above the recorded fundamental.
  # Correct the root for standard concert-pitch MIDI: b1.wav is a sounding B0 (MIDI 23).
  bass.append(((2 if pick else 1,pitch(f.name)-12,0,lo,hi,int(f.stem.split('rr')[-1])-1),x,f.name))
 for kind in (1,2):
  peak=max(np.max(abs(x)) for m,x,_ in bass if m[0]==kind)
  bass=[(m,x*(.78/peak) if m[0]==kind else x,s) for m,x,s in bass]
 records={}
 with a.drums.open('rb') as f:
  assert f.read(4)==b'GPL3';count=struct.unpack('<I',f.read(4))[0]
  for _ in range(count):
   kit,art,i,n,rate,frames=struct.unpack('<4BII',f.read(12));streams=[]
   for stem in range(3):
    size=struct.unpack('<I',f.read(4))[0];blob=f.read(size);streams.append(sf.read(io.BytesIO(blob),always_2d=True,dtype='float32')[0])
   records.setdefault((kit,art),[]).append((i,n,rate,streams))
 drums=[];mapping=[36,38,42,46,51,49,50,43,37,44,None,53,57,47,52,40]
 for (kit,art),takes in sorted(records.items()):
  if mapping[art] is None:continue
  takes.sort();n=len(takes)
  for layer,quantile in enumerate((.17,.48,.84)):
   center=round(quantile*(n-1))
   for rr in range(min(3,n)):
    idx=max(0,min(n-1,center+rr-1));_,_,rate,streams=takes[idx]
    direct,oh,room=streams;x=.78*direct+.42*oh+.20*room
    x=prepare(x,rate,6.2)
    drums.append(((3+kit,mapping[art],0,(1,55,90)[layer],(54,89,127)[layer],rr),x,f'Live.gpb:kit={kit},art={art},take={idx}'))
 peak=max(np.max(abs(x)) for _,x,_ in drums)
 drums=[(m,x*(.86/peak),s) for m,x,s in drums]
 manifest=[write(a.out/'Guitar.bpb',guitar),write(a.out/'Bass.bpb',bass),write(a.out/'Drums.bpb',drums)]
 (a.out/'manifest.json').write_text(json.dumps(dict(format='BPB2',rate=RATE,banks=manifest),indent=2)+'\n')
 print([(x['file'],x['count'],round(x['bytes']/1048576,1)) for x in manifest])
if __name__=='__main__':main()
