# 统一作品格式

图形、动画和声音事件放入一份 UTF-8 SVG。纯音频同样可以用时间轴编排[乐器和音效](../generate/music-sound.md)，省略可见图形。用 `render` 导出 WAV，只有需要逐帧系数或独立音频播放器时才查[音频 SVG](audio-svg.md)。

在使用音画扩展的 SVG 根元素上声明 `xmlns="http://www.w3.org/2000/svg"` 和 `xmlns:omni="urn:code2omni:1"`。声音与字幕放入 `metadata` 内的 `omni:timeline`。可见图形放在 `metadata` 外，动画写在目标图形内。

- 拍三维视频时，按[三维制作](../generate/cinema.md)在 metadata 内并列写一条 omni:timeline 和一个 omni:scene3d。下列原生图形与动画规则适用于矢量叠加层。
- 使用原生 SVG 和受限 SMIL 子集。声明默认图形命名空间，扩展统一使用 `omni` 前缀。静态图和没有声音的原生动画可以省略 metadata 和扩展命名空间。
- 只允许一条 omni:timeline，必须写 dur。总时长最多 60s，不能截掉任一事件尾部。无总时间轴时取动画最晚结束时间，至少 1s。
- 每个声音事件必须有唯一 id。图形、动作与声音共享标识符，首字符为英文字母或下划线，后续可加数字和短横线。引用动作时间要用动画本身的 id。
- 用十进制字面量，时长用 s 或 ms。时间引用见 [同步规则](sync.md)。SVG 数据内不执行脚本，不写循环、函数、JS、CSS、DOCTYPE、CDATA、外链或位图。复杂的自绘逻辑放在[作品模块](../generate/authored.md)中，时间轴可用 visual 声明配套文件名。独立锚点可直接在时间轴中写 `<omni:cue id="touch" begin=".5s" dur=".2s"/>`。重复图形可用本地 use。声音直写见 [音频 SVG](audio-svg.md)，它的独立播放器由工具封装，和本页的创作源码分开。文本中的 & 和 < 分别写成 `&amp;` 和 `&lt;`。
- 每份文档最多 100 万个字符、5,000 个节点、256 个声音事件。其中 `omni:mdct` 最多 32 条，所有声音事件时长之和最多 180 秒。
- 旁白和对白使用 [MDCT 声音帧](../generate/speech.md)。新写普通话旁白时标出字位并显式设置 `phrasing="natural"`。录音转换、音效和音乐不添加连读参数。

## 字幕

在 `omni:timeline` 上选择字幕方式。视频默认带字幕。纯音频导出 WAV 不含字幕，若另做盲听预览，设置 `subtitles="off"`，避免自动出现的乐器名泄露答案。无声动画要写定时字幕时也加时间轴，声明根元素的 `xmlns:omni`。

| `subtitles` | 用法 |
|---|---|
| `auto`（默认） | 从 `omni:mdct` 的 `caption` 或字词生成字幕。给无词段落写定时提示，避免只靠乐器名、声音名或标题。 |
| `manual` | 自己在原生 SVG 或三维相机 `caption` 中完整排字幕，关闭自动推断。适合旧稿保留自定义排版。 |
| `off` | 无字幕视频或盲听预览使用。关闭生成字幕及相机字幕。已有 SVG 文字仍会显示，另行移除手绘字幕，保留必要的画面标注。 |

定时提示写在 `omni:timeline` 内，例如 `<omni:caption begin="swing.end" dur="1.8s">钟声响起。</omni:caption>`。每条最多 80 字，`begin` 支持[事件引用](sync.md)，`dur` 包含整个显示时间。只写一句能读完的短句，结尾留在时间轴内。参见[旁白与纯演奏示例](../generate/video.md#给视频配字幕)。

## 原生图形

- 支持 svg、title、desc、defs、g、rect、circle、ellipse、path、line、polyline、polygon、text、tspan、linearGradient、radialGradient、stop、clipPath。使用元素属性。在 defs 内定义渐变，再用 fill="url(#gold)" 引用。
- 支持本地 use 引用、pattern 和 filter。滤镜原语限 feGaussianBlur、feTurbulence、feDisplacementMap、feColorMatrix。避免循环引用，只用本地 href="#id"。不支持 style、外部字体或 image。在目标设备检查文字排版。
