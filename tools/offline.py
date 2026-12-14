"""Build a single HTML reader for file:// use. Python 3.10+, no npm or network."""
from base64 import b64encode
from collections import Counter
import html
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
SITE = ROOT / "site"
OUT = ROOT / "build" / "offline" / "湖心亭看雪.html"
# Both standard ESM import declarations (including re-exports) and import().
MODULE = re.compile(r"""(?:\bfrom\s*|\bimport\s*(?:\(\s*)?)(['"])(\.[./][^'"]+\.js)\1""")
MODEL = re.compile(r"""fetch\(\s*new URL\(\s*['"](\./[\w./-]+\.bin\.gz)['"]\s*,\s*import\.meta\.url\s*\)\s*\)""")
SVG = re.compile(r"""(?:(?P<attr>\b(?:src|href))\s*=\s*|\burl\(\s*)
                     (?P<quote>['"]?)(?:\./)?(?P<file>[\w.-]+(?:/[\w.-]+)*\.svg)
                     (?P=quote)(?(attr)(?=[\s/>])|\s*\))""", re.I | re.X)

# Keep the large payloads outside the executable script. Only decode the
# requested scene and soundtrack. Older WebKit uses the chunked atob path.
READ = """
async function embedded(path){
  const el=document.getElementById(path)
  const encoded=el.tagName==='A'?el.getAttribute('href').split(',')[1]:el.textContent
  if(Uint8Array.fromBase64)return new Response(Uint8Array.fromBase64(encoded))
  const bytes=new Uint8Array(encoded.length/4*3-(encoded.endsWith('==')?2:encoded.endsWith('=')?1:0))
  for(let i=0,n=0;i<encoded.length;i+=32768){
    const chunk=atob(encoded.slice(i,i+32768))
    for(let j=0;j<chunk.length;j++)bytes[n++]=chunk.charCodeAt(j)
  }
  return new Response(bytes)
}
"""
COPY = """$('copy').onclick=async()=>{
  const stamp=clock(now())
  const text='《湖心亭看雪》 '+stamp+' · '+(view==='guest'?'同行':'原镜头')
  try{await navigator.clipboard.writeText(text);notice('已复制 '+stamp+' 的时间和视角')}
  catch{window.prompt('复制此刻的时间和视角',text)}
}"""


def exact(text, old, new):
    if text.count(old) != 1:
        raise ValueError(f"Update the offline template for {old!r}")
    return text.replace(old, new)


def asset(name):
    path = SITE / name
    if not path.resolve().is_relative_to(SITE) or not path.is_file():
        raise ValueError(f"Missing or invalid source asset {name}")
    return b64encode(path.read_bytes()).decode("ascii")


def js(value):
    return json.dumps(value, ensure_ascii=False).replace("<", r"\u003c")


def embed_svg(page):
    """Inline single uses directly. Share repeated artwork across CSS and HTML."""
    counts = Counter(m["file"] for m in SVG.finditer(page))
    repeated = [name for name, count in counts.items() if count > 1]
    shared = {name: i for i, name in enumerate(repeated)}

    def uri(name):
        return "data:image/svg+xml;base64," + asset(name)

    def replace(m):
        name, attr = m["file"], m["attr"]
        if name in shared:
            i = shared[name]
            return f'data-art-{attr}="{i}"' if attr else f"var(--art-{i})"
        return f'{attr}="{uri(name)}"' if attr else f'url({uri(name)})'

    page = SVG.sub(replace, page)
    if not shared:
        return page
    # Resolve aliases while parsing, before the larger audio and scene blocks.
    data = js([uri(name) for name in shared])
    script = """<script>
{
  const art = """ + data + """
  art.forEach((url,i)=>document.documentElement.style.setProperty('--art-'+i,'url('+url+')'))
  for(const attribute of ['src','href']){
    const key='data-art-'+attribute
    for(const el of document.querySelectorAll('['+key+']'))el.setAttribute(attribute,art[el.getAttribute(key)])
  }
}
</script>"""
    return exact(page, "<noscript>", script + "\n<noscript>")


def entry(src):
    # file:// history.replaceState can throw SecurityError. This page has no
    # address to share and never copies its location or a private file path.
    src = exact(src, ";history.replaceState(null,'',location.pathname)", "")
    start = src.index("$('copy').onclick=")
    end = src.index("\n}", start) + 2
    src = src[:start] + COPY + src[end:]
    cue_line = next(line for line in src.splitlines() if line.startswith("const verses = await fetch("))
    src = exact(src, cue_line, "const verses = " + js(json.loads((SITE / "verses.json").read_text())))
    return exact(src, "fetch(mixes[i])", "embedded(mixes[i])")


def bundle():
    # Emit leaf modules first. Each dependency has one object URL, so the
    # scene and geometry helpers share a single instance of Three.js.
    modules = {}
    payloads = {"./lake.m4a"}
    lines = ["const moduleURL=parts=>URL.createObjectURL(new Blob(parts,{type:'text/javascript'}))"]
    visiting = set()

    def include(path):
        path = path.resolve()
        if not path.is_relative_to(SITE) or path in visiting:
            raise ValueError(f"Unexpected import path or dependency cycle: {path.name}")
        if path in modules:
            return modules[path]
        visiting.add(path)
        src = path.read_text(encoding="utf-8")
        if path.name == "snow.js":
            src = entry(src)

        def binary(match):
            name = "./" + (path.parent / match[1]).resolve().relative_to(SITE).as_posix()
            payloads.add(name)
            return f"embedded({js(name)})"

        src = MODEL.sub(binary, src)
        if "embedded(" in src:
            src = READ + src
        if "vendor" not in path.parts and re.search(r"\bfetch\s*\(|import\.meta\.url", src):
            raise ValueError(f"Unhandled data dependency in {path.name}")
        parts, start = [], 0
        for dep in MODULE.finditer(src):
            key = include(path.parent / dep[2])
            parts.extend((js(src[start:dep.start(2)]), key))
            start = dep.end(2)
        parts.append(js(src[start:]))
        ident = f"m{len(modules)}"
        lines.append(f"const {ident}=moduleURL([{','.join(parts)}])")
        visiting.remove(path)
        modules[path] = ident
        return ident

    main = include(SITE / "snow.js")
    lines.append(f"await import({main})")
    data = [f'<script type="application/octet-stream" id="{name}">{asset(name)}</script>'
            for name in sorted(payloads)]
    return "\n".join(data + ['<script type="module">', *lines, '</script>'])


def package():
    page = (SITE / "index.html").read_text(encoding="utf-8")
    css = (SITE / "snow.css").read_text(encoding="utf-8")
    for file, mime in (("cover.jpg", "image/jpeg"), ("vendor/brush.woff2", "font/woff2")):
        css = exact(css, "./" + file, "data:" + mime + ";base64," + asset(file))
    page = exact(page, "<title>湖心亭看雪 · 张岱</title>", "<title>湖心亭看雪 · 张岱 · 离线版</title>")
    page = re.sub(r'^<(?:link rel="(?:canonical|preload|modulepreload)"|meta (?:property="og:|name="twitter:)).*\n', '', page, flags=re.M)
    page = exact(page, '<link rel="stylesheet" href="./snow.css">', '<style>' + css + '</style>')
    page = embed_svg(page)
    page = exact(page, '<script type="module" src="./snow.js"></script>', '')
    page = exact(page, 'title="复制此刻的链接" aria-label="分享此刻"', 'title="复制时间和视角" aria-label="复制时间和视角"')
    page = re.sub(r'<a href="https://github\.com/[^"]+"[^>]*>[^<]+</a>', '<span>离线版</span>', page)
    # A text-only browser can still play the original recording. Use this same
    # base64 copy for the interactive audio track rather than storing it twice.
    original = asset("reading.m4a")
    fallback = ('<noscript><style>body>:not(#listen){display:none!important}</style></noscript>'
                '<p id="listen">请在支持 JavaScript 和 WebGL 2 的浏览器打开。'
                f'<a id="./reading.m4a" href="data:audio/mp4;base64,{original}" download="湖心亭看雪.m4a">收听全文</a></p>'
                '<script>document.getElementById("listen").hidden=true</script>')
    page, n = re.subn(r'<noscript>.*?</noscript>', lambda _: fallback, page)
    if n != 1:
        raise ValueError("Expected a single fallback audio player")
    credits = "\n".join((SITE / "vendor" / f).read_text(encoding="utf-8")
                        for f in ("LICENSE.three.txt", "OFL.txt"))
    page = exact(page, "</body>", '<pre hidden id="licenses">' + html.escape(credits) +
                 '</pre>\n' + bundle() + '\n</body>')
    if re.search(r"""(?:href|src)=["'](?:https?:|file:|\./)|url\(\./|/Users/|/private/""", page):
        raise ValueError("Unexpected remote or local file dependency")
    if OUT.resolve() != OUT:
        raise ValueError("Linked output path")
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(page, encoding="utf-8")
    print(f"{OUT.relative_to(ROOT)}  {OUT.stat().st_size / 2**20:.2f} MiB")


if __name__ == "__main__":
    package()
