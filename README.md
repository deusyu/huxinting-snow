<!-- 海外静态站 · Cloudflare Workers Static Assets -->
# 湖心亭看雪

**[入湖听雪](https://snow.dyu.sh/)**　·　[湖上一白](https://snow.dyu.sh/?t=33.96)　·　[见余大喜](https://snow.dyu.sh/?t=52.25)　·　[舟子喃喃](https://snow.dyu.sh/?t=73.42)　·　[备用入口](https://deusyu.github.io/huxinting-snow/)

[![暖窗、石桥与雪湖。点图进入三维场景](docs/west-lake.jpg)](https://snow.dyu.sh/)

> 莫说相公痴，更有痴似相公者。

张岱说自己「独往」。等船靠了岸，亭上却有两个人，连酒都温好了。

这是《陶庵梦忆》中《湖心亭看雪》的全文三维朗读。全程约 1 分 24 秒。点 **入湖听雪**，从一枚覆雪的莲花瓦当退到暖窗外。点 **亭中同席**，从童子温酒时入座。想从某一句开始，可以打开 **西湖游踪**。

## 西湖游踪

![西湖游踪，选中亭边的灯火，展开第四章](docs/atlas.jpg)

点图中的屋舍、长堤、亭子或小舟，再点 **从此处听**。也可以直接点原文中的一句。播放时打开左上角的小地图，能看到自己读到哪一章。按 Esc 收起图卷，回到打开它之前的播放状态。

卷首用 ↑ ↓ 选中入口，按回车进入。按 G 打开游踪图，用 ← → 换章。

## 在雪里停一停

- 点 **同行**，站到船上看长堤和灯火。快到岸时，透过两个檐柱之间的空隙就能看见炉边的人。点 **原镜头** 切回去，朗读不会中断。
- 拖动画面环看。滚轮或两指缩放，双击回到导演机位。暂停后依然可以转动视角。亭内近景会限制角度，给人物、手和酒盏留出空间。
- 点右上角的齿轮，可选原文、双语、关字幕，也可以只听配乐和水声。切换时保留进度。设备发热或画面卡顿时可选「流畅」。
- 播放条上的链环按钮会复制当前时间与视角。对方打开后停在这一刻，按播放继续听。
- 空格播放或暂停，左右键跳五秒，V 切换视角，C 切换字幕，M 静音，H 隐藏控件。触屏轻点画面也可收起或唤回控件。

## 两个人是怎么笑起来的

[![青衣客先看见来人](docs/guest.jpg)](https://snow.dyu.sh/?t=53.26) | [![褐衣客应声回头](docs/smile.jpg)](https://snow.dyu.sh/?t=54.88)
:---:|:---:
[青衣客放低杯子](https://snow.dyu.sh/?t=53.26) | [褐衣客接过那一眼](https://snow.dyu.sh/?t=54.88)

青衣客举着杯子，先动眼睛，再抬头。他笑了，侧头看同伴。褐衣客这才转向亭口，笑得眯起了眼。想看这两次反应之间的停顿，可以从[举杯前](https://snow.dyu.sh/?t=52.25)开始，关掉字幕看一遍。再从卷首选 **亭中同席**，看他们在一个镜头里先后抬眼。

![同席视角下，青衣客先举了杯，褐衣客还在看他](docs/together.jpg)

## 在本机运行

项目自带模型、字体和声音。需要支持 WebGL 2 和 gzip 解压流的现代浏览器。用 Python 3.10 或更新版本在仓库根目录执行以下命令，再打开[本机网页](http://127.0.0.1:8173/)。

```sh
python3 tools/site.py
python3 -m http.server 8173 --bind 127.0.0.1 --directory dist/live
```

如果要带到没有网络的地方，在仓库根目录运行 `python3 tools/offline.py`，把生成的 `build/offline/湖心亭看雪.html` 复制到电脑上，用浏览器打开。文件约 31 MiB，已包含模型、声音和字体。离线版的链环按钮只复制时间和视角名称。

网页全部资源约 24 MiB。室外用 Three.js 即时生成，亭内的几何与表演数据在朗读开始后预取。网页没有视频依赖。音频和字体都随站点提供。浏览器切到后台时暂停播放和绘制。

## 制作

- [湖面与行舟](site/lake.js)用同一片三维湖面串起暖窗、长堤、亭子和归舟。水中倒影用镜像摄影机绘制。
- [人物表演](src/performance.hpp)、[面部](src/heads.hpp)、[须发与冠饰](src/coiffure.hpp)、[衣袖](src/acting.hpp)和[酒器](src/cups.hpp)由程序建模。[镜头](src/blocking.hpp)按每秒 24 帧取样，在「见余大喜」一段保留逐帧的表情变化。[亭内渲染](site/interior.js)在 GPU 上合成各部分的姿态。网页采用简化后的网格和光照，与电影画面有差别。
- [书法题签](site/masthead.svg)、[雪湖游踪图](site/atlas.svg)、[亭徽](site/emblem.svg)和[菜单笔触](site/swash.svg)均为项目自带的矢量图。游踪图按故事顺序布局，地标间距不按实地比例绘制。
- [朗读与交互](site/snow.js)以音轨时间定位镜头和[27 组中英字幕](site/verses.json)。[场景重建说明](docs/build.md)列出了修改人物和发布网页的方法。

原文出自张岱《陶庵梦忆》。中文朗读用 ElevenLabs 合成，易错字经人工复听，配乐与环境声由程序合成。呈现方式受到[宝玉的《桃花源记》](https://github.com/JimLiu/taohuayuan)启发。湖景、人物、声音和动画均为本项目制作。

[Three.js](https://github.com/mrdoob/three.js) 使用 [MIT 许可](site/vendor/LICENSE.three.txt)。题字和字幕使用 [Ma Shan Zheng](https://github.com/google/fonts/tree/main/ofl/mashanzheng) 的字形子集，附 [SIL OFL 1.1](site/vendor/OFL.txt)。以上许可只适用于对应的第三方作品。
