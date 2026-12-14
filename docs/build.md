# 重建湖心亭

## 时间和动作

| 全片时间 | 场景 |
| --- | --- |
| 0–15 秒 | 积雪、瓦檐和暖窗 |
| 15–22.5 秒 | 摇橹离岸，镜头靠近灯纸 |
| 22.5–46.5 秒 | 灯、舟、长堤、湖心亭依次入画 |
| 46.5–52.25 秒 | 炉火、童子、对坐的两人 |
| 52.25–57.08 秒 | 青衣客收杯，褐衣客回望，两人相邀 |
| 57.08–63.25 秒 | 握手、斟酒、三次落杯 |
| 63.25–69 秒 | 话别，镜头转向亭灯 |
| 69–83.708 秒 | 从船灯拉远，听舟子自语 |

网页和配音共用全片秒数。第 1116 帧入亭，第 1656 帧出亭，按第 0 帧为起点。近景以原有动作的局部坐标为基准，躯干、头、衣袖和杯盏分别运动。眼睑与嘴角等细小变化会额外保存形状差值。大多数时间点都可以直接定位，无需从头播放模拟。

## 两条观看路线

两条路线共用音轨和人物表演。网页里的构图可以独立于成片调整。默认镜头以瓦当、暖窗、灯笼为近景锚点，保留湖上长镜头。单语字幕在横屏时借左右留白竖排，双语字幕和窄屏使用横排。

- [同行](../site/voyage.js)从屋檐下走向湖边。15 秒后以船身为坐标原点，听到长堤时转向桥，接近石阶时从柱间望进亭内。归舟时回望舟子。他的下颌按朗读在 73.4 秒起的声音强弱驱动，头部独立转向。
- [同席](../site/seat.js)在 46.5 至 58.333 秒间连续观察两位客人，递手后接回举杯和告辞。卷首的「亭中同席」从 51.75 秒开始。用 `?t=53.42&view=guest` 可以直接停在青衣客扬眉的时刻。
- [靠岸时的三人](../site/welcome.js)来自入亭第一帧的简化静态模型。这个距离只需看见姿势和衣色。入亭后才切换到 540 个采样点的完整表演。

## 修改表演

直接看网页只需运行 [README](../README.md) 中的两条命令。要改变人物，先改 [src](../src) 中的动作和造型，再从仓库根目录重新生成亭内数据。需要 Python 3.10+ 和支持 C++17 的编译器，已在 macOS 的 Apple Clang 上验证。

```sh
python3 tools/interior.py
python3 tools/interior.py --approach
python3 tools/site.py
```

[预处理脚本](../tools/interior.py)从原始场景抽取可移植的几何和动作函数，用[网格处理](../tools/mesh.cpp)和[动作编码](../tools/interior.cpp)产出 `site/interior-stage.bin.gz`。第二条命令生成 `site/welcome.bin.gz`，仅更新靠岸时的三人和炉火。临时文件放在 `build/interior`。预处理依赖源文件中的具体函数和调用方式，改结构时需要一起检查提取规则。

建议在横屏和竖屏检查 49.4 秒的挑檐、53.26 秒的青衣客、54.88 秒的褐衣客、59 秒的壶嘴、60.8 秒的持杯手和 69 秒的灯。拖动后再回正，确认相机没有穿过人物。室外的镜头和光照在 [lake.js](../site/lake.js)，瓦当、乌篷和人物在 [details.js](../site/details.js)。修改后重新运行 `python3 tools/site.py` 即可。

## 离线验证

运行 `python3 tools/offline.py` 生成单个 HTML。关闭网络后在浏览器打开，分别检查「从头朗读」和「亭中同席」，试着切换声音、改成双语字幕、跳到归舟再回到卷首。单文件保留 Three.js 与字形许可，分享按钮不会复制本机路径。发布网站仍使用 `dist/live`。

## 发布到雪湖主站

[主站](https://snow.dyu.sh/)使用 Cloudflare Workers Static Assets，保留[独立的 GitHub Pages 入口](https://deusyu.github.io/huxinting-snow/)。两个站点从同一个 `dist/live` 目录发布。普通提交不会自动部署。

在具备相应权限并配置好 Wrangler 的环境中，从仓库根目录执行以下命令。第一次使用自己的域名时，请先修改 [wrangler.jsonc](../wrangler.jsonc) 中的项目名和域名，更新 [index.html](../site/index.html) 里的规范网址、分享封面以及 README 里的入口。不要把账号凭据写入仓库。

```sh
python3 tools/site.py
npx wrangler@4.151.2 deploy --dry-run
npx wrangler@4.151.2 deploy
```

构建会检查 27 组字幕、540 个亭内镜头样本、音频格式、资源依赖和发布目录。Cloudflare 负责自定义域名的 DNS 和 HTTPS 证书。站点没有服务端业务代码。

[静态资源服务器可能忽略音频的分段请求](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/#range-requests)。播放器按需完整读取所选的 M4A，约 2.6 MB，生成本地 Blob 地址供浏览器定位。切换到另一条音轨时会保留时间，切回时复用已读取的文件。

## 同步备用站点

在 GitHub Actions 里从 main 手动运行 [Publish West Lake](../.github/workflows/pages.yml)，只上传 `dist/live`。保留 GitHub Pages 的默认地址，便于以前的分享链接继续使用。

发布后应分别打开两个入口，试播[见余大喜](https://snow.dyu.sh/?t=52.25)，切到配乐，拖到归舟再切回朗读。用链环按钮分享视角，检查对方打开的链接是否仍停在所选时间和角度。
