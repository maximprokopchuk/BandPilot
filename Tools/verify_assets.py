#!/usr/bin/env python3
import hashlib,json,struct
from pathlib import Path
root=Path(__file__).resolve().parents[1]/'Sound'
manifest=json.loads((root/'manifest.json').read_text())
for bank in manifest['banks']:
 p=root/bank['file'];assert hashlib.sha256(p.read_bytes()).hexdigest()==bank['sha256'],f'checksum: {p}'
 with p.open('rb') as f:
  assert f.read(4)==b'BPB2';version,count=struct.unpack('<II',f.read(8));assert version==1 and count==bank['count']
  for _ in range(count):
   info=struct.unpack('<10I',f.read(40));assert info[-1]>0 and f.read(4)==b'fLaC';f.seek(info[-1]-4,1)
  assert f.read()==b''
print('PASS: all sample-bank checksums, headers and FLAC signatures')
