"""Build a WebGL performance from the same procedural stage used by the movie."""
from pathlib import Path
import gzip, re, os, struct, subprocess, shutil, sys

root = Path(__file__).resolve().parents[1]
os.chdir(root)
work = Path("build/interior")
work.mkdir(parents=True, exist_ok=True)

def read(file):
    return Path("src", file).read_text()

# Change varying topology to zero-area surfaces where an eyelid closes or a
# glass drains. Rigid spaces keep the compression focused on soft tissues.
src = re.sub(r"^(#import|#include <(simd|png)|#include \"metal.hpp).*$", "", read("pavilion.mm"), flags=re.M)
src = src.replace("using F=simd_float4;", "struct F{float x,y,z,w;};")
src = src.replace('#include "heads.hpp"', '''
struct Part{U at,i; Axis a; float tolerance;};
vector<Part> parts;
void joint(Axis a,float tol=.12f){
 if(parts.size() && parts.back().at==vert.size()) parts.pop_back();
 parts.push_back({U(vert.size()),U(ix.size()),a,tol});
}
#define PAVILION_DETAIL
#include "heads.hpp"''')
(work/'stage.hpp').write_text(src)

heads = read("heads.hpp").replace('if(f<0||abs(r)>.5f+19*s||abs(u)>.282f+24*s)return;', '')
heads = heads.replace('if(lift>.025f)', '').replace('if(r>.005f)', '')
heads = heads.replace('near?270:120','near?220:120').replace('near?204:88','near?181:88')
heads = heads.replace('near?88:36','near?59:36').replace('near?26:12','near?20:12')
(work/'coiffure.hpp').write_text(read("coiffure.hpp"))
heads = heads.replace('skull();ear(-1);ear(1);eyes(-1);eyes(1);mouth();beard();hair();',
 'joint(a,.023);skull();ear(-1);ear(1);joint(a,.012);eyes(-1);eyes(1);joint(a,.009);mouth();joint(a,.036);beard();hair();')
# The HXI6 reader locates the iris controls by the eye part. Do not
# silently combine the face into one piece when the source is refactored.
if heads.count('joint(a,') != 4:
    raise SystemExit("Check the four Face.draw() boundaries before exporting.")
(work/'heads.hpp').write_text(heads)

act = read("acting.hpp")
act = re.sub(r'int count=\(id==0.+?;', 'int count=2450;', act)
act = act.replace('lowerCoat(b,cloth,id);','joint(b); lowerCoat(b,cloth,id); joint(b);')
act = act.replace('V guide=un(cross(tangent(1),Y));','joint(world.at(wrist),.22); V guide=un(cross(tangent(1),Y));')
act = act.replace('a=a.at(O,0,0,twist);','a=a.at(O,0,0,twist); joint(a,.061);')
act = act.replace('cup(a,fill);','cup(a,fill); joint(a,.044);')
act = act.replace('Material cotton=', 'joint(b,.06); Material cotton=')
act = act.replace('lathe(b,{{1,35,28}', 'joint(b,.45); lathe(b,{{1,35,28}')
(work/'acting.hpp').write_text(act)
props = read('props.hpp').replace('if(level<=.002f)return;', 'joint(a,.11); if(level<=.002f)level=-.25;')
props = props.replace('if(macro && level>.52f)', 'if(false)').replace('int n=macro?236:101,ny=macro?62:22;', 'joint(a); int n=macro?132:101,ny=macro?32:22;')
props = props.replace('bool close=T>=67.25f&&','bool close=')
props = props.replace('float phase=a.p.x', 'joint(a,.11); float phase=a.p.x')
props = props.replace('static void railing(){','static void railing(){joint(world);').replace('float pull=sm(56.87,57.67,T);','joint(world); float pull=sm(56.87,57.67,T);')
props = props.replace('bool macro=T<48.24f;', 'bool macro=true;')
props = props.replace(' start=vert.size();\n lathe(lid,',' joint(lid); start=vert.size();\n lathe(lid,')
props = props.replace('// Wrought iron handle', 'joint(world); // Wrought iron handle')
(work/'props.hpp').write_text(props)
cups = read('cups.hpp').replace('if(T<59.54)pourFromFlask(level);','')
cups = cups.replace('size_t start=vert.size();','joint(b); size_t start=vert.size();')
cups = cups.replace('ball(b.at({-10,9,1})','joint(b); ball(b.at({-10,9,1})')
cups = cups.replace('if(startV<endV){','joint(world,.055); {').replace('float r=.12f+.276f*hold(58.535,58.69,58.94,59.154);','float r=startV<endV?.12f+.276f*hold(58.535,58.69,58.94,59.154):0;')
cups = cups.replace('if(T>59.055&&T<59.214){','if(false){')
cups = cups.replace(' servingTray();',' joint(world); servingTray();')
(work/'cups.hpp').write_text(cups)
block = read('blocking.hpp').split(' lens.steam=')[0].replace('  arrival();','').replace('  traveller();','')
block = block.replace('look(', 'record(').replace('void stage()', '''
V target;
float spanWidth;
void record(V e,V a,float w,float d,V s){target=a; spanWidth=w;look(e,a,w,d,s);}
void stage()''')
(work/'blocking.hpp').write_text(block+'}\n')
# The lake needs only a coarse, seated group at the instant of arrival.
if sys.argv[1:]==["--approach"]:
    exe=work/"approach"
    subprocess.run([os.environ.get('CXX','c++'), '-I'+str(work), '-Isrc', '-O2', '-Wno-narrowing',
                    '-std=c++17', '-DLAKE_VIEW', 'tools/mesh.cpp', '-o', str(exe)], check=True)
    raw=subprocess.check_output([str(exe)])
    asset=Path("site/welcome.bin.gz")
    with (work/'welcome.gz').open('wb') as out:
        with gzip.GzipFile(filename='',fileobj=out,mode='wb',mtime=0,compresslevel=9) as zipped:
            zipped.write(raw)
    os.replace(work/'welcome.gz',asset)
    print(asset,asset.stat().st_size)
    sys.exit(0)
keep_camera = sys.argv[1:]==["--keep-camera"]
if sys.argv[1:] and not keep_camera:
    sys.exit("Usage: python3 tools/interior.py [--keep-camera | --approach]")

asset=Path("site/interior-stage.bin.gz")
if keep_camera:
    # HXI5 and HXI6 both begin with a four-word header and a track of
    # (eye.xyz, target.xyz, span). Avoid platform-specific rounding changes.
    track=struct.Struct(f'<{540*7}f')
    if not asset.is_file():
        sys.exit("The previous interior-stage.bin.gz is required with --keep-camera")
    with gzip.open(asset,'rb') as previous:
        version, frames, _, _ = struct.unpack('<IIII', previous.read(16))
        if version not in (0x35495848,0x36495848) or frames!=540:
            sys.exit("Expected a 540-frame HXI5 or HXI6 camera track")
        camera=previous.read(track.size)

# Reuse the compact vertex format, clustering and ambient shadows.
mesh = Path('tools/mesh.cpp').read_text().split('int main()')[0]
mesh = mesh.replace('void simplify(){','vector<U> id;\nvoid simplify(){id.clear();')
mesh = mesh.replace(' vector<U> id;','')
mesh = mesh.replace('void simplify(){','void simplify(float tolerance){')
mesh = mesh.replace('float stride=size[m];','float stride=size[m]; if(m==GLAZE)stride=.076; if(m==SILK)stride=.49;')
mesh = mesh.replace('stride=.32f;', 'stride=.158f;')
mesh = mesh.replace('stride=.24f;', 'stride=.087f;')
# Distinct roots and the two edges of a tapered hair must survive welding.
mesh = mesh.replace('uint64_t code=(m<<3)', 'if(tolerance<.04)stride=min(stride,.076f); uint64_t code=(m<<3)')
mesh = mesh.replace('auto it=cells.emplace', 'if(m==EYE||m==GLOW||tolerance<.02||(m==HAIR && tolerance<.04)||(m==HAIR && v.p.y<65 && v.p.y>39))code=0x8000000000000000ULL|id.size(); auto it=cells.emplace')
(work/'mesh.hpp').write_text(mesh)
exe=work/'generate'
subprocess.run([os.environ.get('CXX','c++'), '-I'+str(work), '-Isrc','-O3','-Wno-narrowing','-std=c++17','tools/interior.cpp','-o',str(exe)],check=True)
with (work/'motion.bin').open('wb') as fp:
    subprocess.run([str(exe)], stdout=fp,check=True)
if keep_camera:
    with (work/'motion.bin').open('r+b') as fp:
        if struct.unpack('<II',fp.read(8))!=(0x36495848,540):
            sys.exit("Check the generated camera track layout")
        fp.seek(16)
        generated=fp.read(track.size)
        if not all(abs(a-b)<.00002 for a,b in zip(track.unpack(generated),track.unpack(camera))):
            sys.exit("Camera has changed beyond rounding tolerance. Check the shot before replacing it.")
        fp.seek(16)
        fp.write(camera)
with (work/'motion.bin').open('rb') as fp, (work/'motion.gz').open('wb') as out:
    with gzip.GzipFile(fileobj=out, mode='wb',mtime=0, compresslevel=6) as zipped:
        shutil.copyfileobj(fp,zipped)
os.replace(work/'motion.gz',asset)
print(asset,asset.stat().st_size)
