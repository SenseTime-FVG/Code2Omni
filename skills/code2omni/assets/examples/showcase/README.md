# Code2Omni examples · 随包示例

Run these commands from the installed skill directory, alongside `SKILL.md`. In a source checkout, first run `cd skills/code2omni`. Use fresh output names.

在包含 `SKILL.md` 的目录执行。若从源码仓库开始，先进入 `skills/code2omni`。输出路径请使用新文件名。

```sh
OMNI=scripts/omni.mjs
CASES=assets/examples/showcase
node "$OMNI" preview "$CASES/typewriter/scene.zh.svg" -o typewriter.html
node "$OMNI" verify "$CASES/typewriter/scene.en.svg" -o typewriter-en.json
```

## Symphony

**一场交响乐是如何诞生的？ · 欢乐颂 / Inside an orchestra — Ode to Joy**

[![交响乐正式成片](symphony/cover.jpg)](https://lucy-0207.github.io/Code2Omni/media/ode.mp4)

[完整中文成片 · 1080p](https://lucy-0207.github.io/Code2Omni/media/ode.mp4) · [Full English film · 1080p](https://lucy-0207.github.io/Code2Omni/media/ode-en-master-1080p.mp4) · [互动时间轴 / Interactive timeline](https://lucy-0207.github.io/Code2Omni/enables.html#concert)

[中文原生场景 / Native SVG](symphony/scene.zh.svg) · [普通话旁白校样 / Natural voice proof](symphony/voice-natural.zh.svg) · [中文字幕](symphony/captions.zh.srt) · [原始时间标记](symphony/timeline.json) · [Credits / 署名](symphony/CREDITS.zh.txt)

In this 60-second music-education film, different orchestral groups take turns with the motif, while the narrator, camera, instrumental attacks and actions share explicit timing relationships. The bundled score is an exact copy of the authored native SVG: 2,880,000 samples at 48 kHz, 361 events and 403 authored objects. The high-quality finished 1080p film is served by the public project site, not duplicated in the Skill. Blender rendered the final characters, hands, stage and lighting, so the native score does not reconstruct the final film frame for frame. The Mandarin natural-phrasing proof and original timing sidecars are provided separately. The English master is a separately authored existing film; no new English voice engine is shipped.

该作品用《欢乐颂》的教学编配讲解乐团声部，旁白、运镜、乐器起音与演奏动作共享明确的时序。完整 60 秒成片可在项目主页观看，随包 SVG 保留原始简化三维场景与可编辑的音轨、镜头和动作依赖；最终高品质舞台和人物由 Blender 渲染，不能把原生预览等同于成片。普通话自然连读校样与原始字幕、时间标记独立附上。创作新项目时优先借鉴这里的声部叙事、段落切换、共享标记与构图，不照抄人物或乐谱。

```sh
node "$OMNI" verify "$CASES/symphony/scene.zh.svg" -o concert.json
```

## Inside a typewriter · 打字机

[中文场景](typewriter/scene.zh.svg) · [English scene](typewriter/scene.en.svg) · [中文字幕](typewriter/captions.zh.srt) · [English captions](typewriter/captions.en.srt) · [Still](typewriter/cover.jpg) · [Credits](typewriter/CREDITS.zh.txt)

The 37.76-second scene includes the artwork and audio. The key and typebar both start at 4.896 s. The sound tracks start 32 ms early to accommodate the recorded timing within these particular MDCT blocks. The prominent strike lands at 16.240 s. The film adds grain and optical falloff.

中文第 17 字「按」和英文第 10 词 “Press” 都在 4.896 秒。按键和字锤分别引用这个时刻。只把按键 `press` 的时长从 985 ms 改到 1185 ms，触底声 `keyBottom` 就会延后 200 ms。字锤仍在 16.240 秒抵纸。音效预留的 32 ms 只适用于这些声音帧。

## How a stitch is made · 缝纫机

[中文声音稿](lockstitch/scene.zh.svg) · [English audio score](lockstitch/scene.en.svg) · [中文字幕](lockstitch/captions.zh.srt) · [English captions](lockstitch/captions.en.srt) · [Still](lockstitch/cover.jpg) · [Credits](lockstitch/CREDITS.zh.txt)

The two 28.64-second SVGs carry speech, timing markers and mechanical Foley. The still shows a separate Canvas cutaway. The English SRT follows the film’s 14 phrases, with adjacent cues trimmed to avoid overlap. Automatic word grouping in the SVG can differ.

这两份稿件可试听旁白与机械声。封面中的针、线和旋梭由独立的 Canvas 程序绘制。中文第 37 字「钩」从 11.200 秒开始，梭道声 `race` 通过 `voice.word(37)-200ms` 提前进入。

```sh
node "$OMNI" render "$CASES/lockstitch/scene.zh.svg" -o lockstitch.wav
```

## A singing postcard · 会唱歌的明信片

[Scene / 场景](singing-postcard/scene.svg) · [Frames / 分镜](singing-postcard/cover.jpg) · [Sail edit / 前帆改色](singing-postcard/jib.patch)

| Input · 输入 | Result · 转换结果 |
| --- | --- |
| [Riviera PNG](singing-postcard/input/riviera.png) | [Editable drawing / 分组画稿](singing-postcard/converted/riviera.svg) |
| [Wind WAV](singing-postcard/input/wind.wav) | [Lossy audio / 有损声音](singing-postcard/converted/wind.svg) |
| [La marée douce · MusicXML](singing-postcard/input/tide.musicxml) | [Playable score / 有声乐谱](singing-postcard/converted/tide.svg) · [Score scene / 乐谱源码](singing-postcard/converted/tide-scene.svg) |

The 17.5-second scene uses nine melody notes twice, first on piano and then on electric piano. The second pass begins at `n9.end`. To compare colors without changing the mix, make a copy and edit just the `jib` fill.

第 3 秒钢琴进入，第 9 秒电钢琴接过旋律。复制场景后把前帆 `jib` 的填色从 `#ee7250` 改成 `#3154a5`，在 7.750 秒对照。颜色变化不会改动混音。

```sh
CARD="$CASES/singing-postcard"
node "$OMNI" preview "$CARD/scene.svg" -o postcard.html
node "$OMNI" score2svg "$CARD/input/tide.musicxml" -o tide.svg
```

## Verification · 核验

Run `node scripts/regression.mjs` to check the seven scene hashes, durations, object and event counts, and non-silent mixes against the [verification record](verification.json). Manual caption artwork is separate from the compiler’s automatic caption count.

源码中保留普通话 Audio-CMN 与英文 CMU ARCTIC BDL 的来源和改编说明。复用素材时请保留相应署名和许可。自动测试检查时间和混音，画面与语音质量仍需实际观看和试听。
