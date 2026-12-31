# 编辑与验收

## 新作品如何判断完成

以用户的具体要求为准。在制作早期选代表画面并实际查看 PNG。长视频至少看一个主体近景、最难动作的接触前后、场景切换与整体构图。检查最终 MP4 中相同的时刻，保留简短验收记录。静态图与纯声音只检查对应媒介。

- 暂时遮住标题、字幕和物件名，主体还能认出来吗？形状、比例、材质和细节是否符合要求？出现程序调试物、缺失模型或同一个基础形状代替多种不同主体时，补写[造型与动作](../generate/authored.md)，重取相同机位复核。
- 暂停机位，部件是否真的变形、转动或与其他物体接触？声音、字位与可见接触点是否一致？检查高低点、遮挡、前后帧的位移和反应，不能把灯光闪烁、标签变化或镜头移动当作主体表演。
- verify 的 objects 是 ID 数。cinema.actions 统计内置运动，cues 是时间标记。对于要求动作的作品，只有机位与标记时检查自绘代码或动画是否落实到物件。数量不能证明画质。画面不匹配时先改造成偏差的代码再看，保留实测证据。无法修复或用户限定一次出稿时，明确哪些仍是预览。
- 交付前用随作品提供的文件和命令，在新路径重建一张有意义的关键帧。漏交绘制代码、字体、数据或其他必要资源时补齐，不依赖工作机上的旧项目。

## 先识别文件

同样是 SVG，文件内部可能是图形、场景源码、可播放乐谱或独立的音频播放器。只读 XML，不执行外来脚本。按下表顺序判断。

| 在文件中看到 | 检查方式 | 编辑与导出 |
|---|---|---|
| `<audio xmlns="urn:audio-mdct" …>` | `decode` 只提取音轨并解码 | `pack` 重封装或自动降调，`decode -o` 导出单声道 WAV。修改原字位或切换 A/B 需回到原稿。 |
| `score2svg` 输出的乐谱，含 `code2omni-score-player` | 用同版 `verify` 核对演奏和高亮，`render` 可导出 WAV | 要编排、导出 MP4、流式播放或 `pack`，用原谱数据重新运行 [`score2svg --scene`](../convert/score.md#转换与检查)，另存场景源码。 |
| `omni:scene3d` | 先 `verify` 确认三维物件、切点和音轨 | 按[三维制作](../generate/cinema.md)用 `frame` 和 `render` 检查 PNG、MP4，保留源稿 |
| `omni:timeline`、`animate` 或 `animateTransform` | `check` 检查结构与时间依赖，`verify` 还会实际混音 | `preview` 导出音画 HTML，`render` 导出立体声 WAV、无声 SVG 或带声 MP4，`pack` 导出音频 SVG。多份原生 SVG 连播见[流式同步](sync.md#流式同步)。 |
| 原生静态图形 | 有原图时用 `image2svg`，无原图时用 `check` | 选择对象 ID 修改路径、颜色、图层。对照源图检查轮廓、比例、文字和遮挡。 |

遇到旧版非 MDCT 旁白，保留原件。按[迁移说明](../generate/speech.md#迁移旧旁白)重写为声音帧，再核对字词序号、字幕与引用。若只需声音，可先用旧版导出 WAV，再按[录音转换](../convert/audio.md)处理。

## 常用命令

以下按任务选用。`scene.svg` 是原生二维场景源文件，`voice.svg` 是独立音频播放器。

```sh
node "$OMNI" check scene.svg
node "$OMNI" verify scene.svg -o timing.json
node "$OMNI" preview scene.svg -o preview.html
node "$OMNI" render scene.svg -o mix.wav
node "$OMNI" render scene.svg -o silent.svg
node "$OMNI" pack scene.svg -o voice.svg
node "$OMNI" decode voice.svg
node "$OMNI" decode voice.svg -o voice.wav
```

## 取帧与目视复核

有新画面就查看实际渲染结果。用 `frame` 从单份源 SVG 取一张 PNG。它复用 MP4 的插值逻辑，保留透明背景。取帧需要 [sharp](#导出与检查-mp4)，会编译场景，无需编码视频。没有 sharp 时可看静态 SVG，原生二维场景也可用 `preview` 暂停回看。三维画面还需 C++17 编译器。无法查看时如实注明。仅运行 `check`、`verify` 或生成图片文件都不算目视。

```sh
node "$OMNI" frame scene.svg -o small.png --width 320
node "$OMNI" frame scene.svg --at 1.2 -o contact.png
```

- `--at` 是镜头内秒数，默认 0。用 `verify` 的采样位置除以 48000 取关键时刻。将命令里的 1.2 秒换成要检查的实际时刻。尺寸上限同 MP4，`--width` 用偶数。
- **静态画面**先缩小检查主体、视线方向与背景干扰，再按交付尺寸看边缘、图层穿插、材质和字形。忠实转换改用原图做基准。
- **动画**再看首帧、动作前一帧、落点和反应后。按目标帧率选择实际可见的帧，镜头结束时刻本身可能不在成片里。检查有无提前露出结果、突然跳位、碰空或反应被遮住。播放一遍确认速度感。交付 MP4 时复查导出片的字体、透明区和切点。
- **字幕**逐句对照 `verify` 的 `captions` 与实际台词。检查首字、跨镜、最长一句和末字后的画面，确认没有漏句、重叠、裁切或遮住关键动作。纯演奏和无声段落检查提示是否跟着声部或动作出现。除用户要求无字幕外，若看不到字幕，按[示例](../generate/video.md#给视频配字幕)补齐后复验。
- 允许修订时在副本修正最影响观感的一处，再取相同时刻比较。只改美术就保持音轨与锚点。要求一次出稿时仅检查并记录问题，不重写。

## 导出与检查 MP4

按顺序传入一个或多个独立场景 SVG。安装可从命令行调用的 FFmpeg，确认有 libx264 和 AAC 编码器。若本机或 Codex 缓存已有可加载的 sharp，跳过安装。否则在包含 `scripts/omni.mjs` 的目录执行 `npm install --no-save sharp`，再回到作品目录。

```sh
ffmpeg -hide_banner -encoders | grep -E 'libx264| aac '
node "$OMNI" render a.svg b.svg -o movie.mp4 --fps 30 --width 1280 --height 720 --crf 18
cat a.svg b.svg | node "$OMNI" stream - -o from-pipe.mp4
ffprobe -v error -show_streams -show_format -of json movie.mp4
```

- 帧率 `--fps` 为 1 至 120 的整数，默认 30。`--crf` 为 0 至 51 的整数，默认 18。输出尺寸默认取首个 `viewBox` 的宽高并向上取偶数，只指定一边时按该比例推算另一边。每边须为 2 至 4,096 的偶数，总像素不能超过 4,096 × 2,160。
- 画幅全片固定，透明区填黑。避免为根节点宽高添加动画。插值使用统一单位，颜色优先用十六进制或 `rgb()`，颜色不支持 `additive="sum"`。导出后复查字体、滤镜和关键画面。
- 管道输入时逐镜编码，全部输入成功结束后才生成最终文件。预留临时视频和 PCM 所需的磁盘空间。需要边接收边播放时使用[浏览器接收器](sync.md#浏览器接收器)。
- 用 ffprobe 核对画面为 H.264、`yuv420p`，音轨为 48 kHz 双声道 AAC。无声场景也包含静音音轨。含 `source="real59"` 的作品在 `format.tags.comment` 中应有音源署名。
- 以各镜头 `verify` 的总采样数之和计算全片帧数，`ceil(总采样数 × fps / 48000)`。全片共用帧时钟，切镜与动画起点落到下一可用视频帧，短于一帧的动作可能不可见。

## 局部修改

只改节奏时，先试着用一句话描述应该一起变化的对象。比如「让右岸早一点回答，左岸照旧」，改[答句首音的等待](../generate/music-sound.md#用六个音写一问一答)，再对比两侧的音符、翅膀和闪光。先检查一个应该跟着变的点，再检查一个应该保持不动的点。

用户要求改文案时，先按[编剧示范](../generate/narration.md)连读目标段落和前后句。若只是改配音、校时或导出，沿用原话。换台词时，按 [MDCT 声音帧](../generate/speech.md) 一起改字位标记、增益和频率系数，同步校对 `caption` 和受影响的 `word(n)` 引用。

1. 保存原始文件和检查结果。在副本上定位目标 ID，查找相关的 `begin`、`omni:begin`、`href` 和 `url(#…)`。
2. 修改颜色时保持动画和声音参数。修改动作时长后保留共享锚点。修改旁白时重新检查字位序号和停顿，按 [同步规则](sync.md) 计算实际时刻。单次出稿实验的修改版需与首稿分开。
3. 对比编辑前后的事件与导出文件。只在确实完成后说明试听或视觉检查结果。工具尚未自动比较依赖或增量重算。

## 读检查结果

- `verify` 的 `start`、`end`、`words` 是 48 kHz 时间轴上的绝对采样位置。`line` 指向源行。找不到锚点时核对 ID 和字位，引用成环时让起始事件使用绝对时间，超时则为余音和停顿留足总长。
- `captions` 列出生成的字幕及其起止采样位置。手绘 SVG 字幕不会重复列入，直接看渲染帧。原生 HTML、流式播放、MP4 和取帧应在同一时刻显示相同字幕。三维视频看 MP4 和取帧。
- `audio.peak` 是混音峰值，`silent` 表示没有超过一个 16 位量化单位的信号。`firstAudibleSample` 用同一阈值，不能代替人耳判断。静态图和纯动画无声是正常情况。
- `decode` 读取 16 kHz V2 数据，核对 `profile`、`samples`、`duration`、`silent`、`peak`。`frames` 仅统计实际写入的 `cosine` 行数，不能用它推算时长。以 `samples / rate` 为准。
- 用浏览器单独打开本工具生成的播放器，检查播放、重播及同步。对话缩略图通常无法播放声音。单份原生场景预览用 `preview`，多份原生场景连播用 `stream`。交付视频时保留可编辑的场景源码。

## 快速回归

需要验证安装或改动时，在技能根目录执行 `node scripts/regression.mjs`。随包[离线检查](../../scripts/regression.mjs)会改变落点、词间停顿和回答间隔，分别检查哪些对象应随之移动、哪些应保持原位。只检查数据和内存混音，听感需另行复核。

## 技术样例

复现问题或验证安装时，按核验项打开对应文件。创作新内容时按[生成任务](../../SKILL.md#生成)选择模板。下表的时间以原文件为准，试改参数时先复制一份。

| 核验项 | 文件 | 预期结果 |
|---|---|---|
| 接触与发声 | [落点](../../scripts/fixtures/start.svg)、[撞钟](../../scripts/fixtures/bell.svg) | 在 1.2 秒，前者的 `drop.end` 与琴音、字幕起点一致，后者的 `swing.end` 与钟声 `ring` 起点一致，采样索引均为 57,600。 |
| 轮廓接触 | [鹤喙触水](../../scripts/fixtures/crane.svg) | 在第 1.5 秒（`dip.end`）取帧，喙尖触水，`touch` 和 `wake` 同时开始。 |
| 字位与多级引用 | [点亮](../../scripts/fixtures/cue.svg)、[风铃](../../scripts/fixtures/chimes.svg) | 前者的琴音和灯光对齐“亮”字的 `guide.word(2)`。在 `# 停顿` 后增加 6 行 `_`，三者一起延后 192 ms。后者的 `mid` 和 `lightMid` 对齐第二个字，`swayMid` 再引用 `lightMid.begin`。 |
| 跨镜计时 | [音高练习](../../scripts/fixtures/word.svg) | 三个琴音和圆点动画对齐[三个字位](sync.md#示例字位)。接在撞钟之后导出时，总长 9 秒，30 fps 共 270 帧，第二镜首字在全片 5.450 秒。 |
| 局部改时 | [萤火虫](../../scripts/fixtures/fireflies.svg)、[最后一位客人](../../scripts/fixtures/last-customer.svg) | 把 `ask3.end+1.1s` 改成 `ask3.end+0.5s`，回答提早 0.6 秒，问句不变。把 `roll.end+240ms` 改成 `roll.end+540ms`，开门推迟 0.3 秒，车铃与刹车不动。 |
| 旁白重音 | [双音色原稿](../../scripts/fixtures/onepass.svg) | `line.word(6)` 与 `accent` 均从采样位置 67,584 开始，即 1.408 秒。 |
| 分层音画 | [星尘的琴弦](../../scripts/fixtures/waves.svg)、[第一声](../../scripts/fixtures/orrery.svg) | 涟漪和琴声共用 0.8 秒的起点，三维镜头的五次火花跟随五次起音。 |
| 句级连读 | [屋外细雨沙沙](../../scripts/fixtures/rain-voice.svg) | 删除 `phrasing` 和 `inhale` 对照。两版时长 3.296 秒，气口 256 ms，“远”和显色都在 1.728 秒。 |
| 普通话气口 | [MDCT 声音帧](../../scripts/fixtures/breath.svg) | 共 11 个字位。逗号停 64 ms，第六字“好”从 0.992 秒开始。 |
| 三维触点 | [触键](../../scripts/fixtures/cinema.svg) | `fall.end` 在 1.3 秒，反弹、琴音、亮灯与第二机位同时开始。 |
| 三维调度 | [齿轮](../../scripts/fixtures/gears.svg)、[车窗视差](../../scripts/fixtures/parallax.svg) | 将齿轮场景的 `start` 从 6 秒改成 6.5 秒，`runA`、`lap` 和 `finish` 均推迟 0.5 秒。车窗场景的 `measure` 段中，画幅宽 1280 像素时，近树和远灯塔分别平移 512、128 像素。 |
