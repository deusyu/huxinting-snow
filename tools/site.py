"""Validate and stage just the real-time site. Run with a standard Python 3.10+."""
import gzip
import json
import re
import struct
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT/'site'
OUT = ROOT/'dist'/'live'
FILES = """index.html snow.css snow.js seal.svg cover.jpg
atlas.svg masthead.svg swash.svg emblem.svg
lake.js geometry.js voyage.js details.js welcome.js welcome.bin.gz seat.js interior.js interior-stage.bin.gz verses.json reading.m4a lake.m4a
vendor/three.core.js vendor/three.module.js vendor/LICENSE.three.txt
vendor/OFL.txt vendor/brush.woff2""".split()

def require(ok,message):
    if not ok:
        raise SystemExit(message)

def package():
    for name in FILES:
        path=SRC/name
        require(path.is_file() and path.resolve()==path and path.stat().st_size>0, f'Missing or linked asset {name}')
    cues=json.loads((SRC/'verses.json').read_text())
    require(len(cues)==27 and all(set(c)=={'zh','en','start','end'} and c['zh'] and c['en'] and
            (cues[i-1]['end'] if i else 0)<=c['start']<c['end']<=2009/24 for i,c in enumerate(cues)), 'Verse timing error')
    require(cues[18]['zh'].startswith('见余大喜') and cues[18]['start']==53, 'Check performance sync')
    for name in ('reading.m4a','lake.m4a'):
        m=(SRC/name).read_bytes()
        require(m[4:8]==b'ftyp' and b'soun' in m and b'vide' not in m and len(m)>1000000, 'Expected full audio '+name)
    with gzip.open(SRC/'interior-stage.bin.gz','rb') as f:
        magic,frames,groups=struct.unpack('<III',f.read(12))
        require((magic,frames)==(0x33495848,540) and groups>0 and len(f.read())>1000000, 'Bad pavilion data')
    with gzip.open(SRC/'welcome.bin.gz','rb') as f:
        magic,points,indices=struct.unpack('<III',f.read(12))
        require(magic==0x31465848 and points>0 and indices>0 and indices%3==0 and
                len(f.read())==12+points*16+indices*4,'Bad pavilion approach')
    for name in FILES:
        if name.startswith('vendor/') or not name.endswith(('.js','.html','.css')): continue
        text=(SRC/name).read_text()
        require(not re.search(r'<video\b|\.(mp4|webm|mov)\b|/Users/|/private/',text,re.I),f'Unexpected media or absolute path in {name}')
        for link in re.findall(r"""['"(]\./([-\w./]+\.\w+)""",text):
            require(link in FILES,f'{link} in {name} is missing')
    require(OUT.resolve()==OUT,'Linked destination')
    OUT.mkdir(parents=True,exist_ok=True)
    for item in OUT.rglob('*'):
        rel=str(item.relative_to(OUT))
        require(not item.is_symlink() and (rel in FILES or rel=='vendor'), f'Unexpected file in build: {rel}')
    for name in FILES:
        (OUT/name).parent.mkdir(exist_ok=True)
        shutil.copyfile(SRC/name,OUT/name)
    total=sum((OUT/name).stat().st_size for name in FILES)
    print(f'{len(FILES)} files, {len(cues)} verses, {frames} camera samples, {groups} groups, {total/2**20:.2f} MiB in dist/live')
if __name__=='__main__':
    package()
