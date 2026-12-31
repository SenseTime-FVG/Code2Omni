---
name: code2omni
description: 用 Code2Omni 生成可编辑的 SVG 图像、无声视频、旁白、音效、音乐或同步音视频。可直接生成或启用导演模式。用 MDCT 声音帧合成普通话旁白，支持句内连读和换气。也用于将录音、图片、五线谱或 MusicXML 转成 SVG，或修改、检查、导出已有作品。普通问答和通用转码无需启用。
metadata:
  title: Code2Omni
  description_short: 把画面、动作、旁白、音乐和字幕写进同一份 SVG，按字词或动作同步。也能将五线谱变成可播放的乐谱。
  version: 2.0.0-rc.1
  author: zhangluning
  tags: [SVG, 音画同步, 视频, 音频, 五线谱, 三维动画]
---

# Code2Omni

先按交付目标选入口。创作新内容用「生成」，保留已有素材并改写为 SVG 用「转换」。只读命中的说明，保留用户指定的台词、分镜、时长和格式。

## 生成

- **图像** 生成一张可编辑的静态图。[图像](references/generate/image.md)
- **视频** 生成无声动态画面。网页用原生动画，需要空间运镜时选三维。[视频](references/generate/video.md) [原生动作](references/generate/image.md#动作) [三维](references/generate/cinema.md) [多层画面与字位同步](references/generate/layers.md)
- **音频**
  - **旁白** 保留定稿；新写台词先确认连续稿纯听也能理解，再安排镜头、字位与 MDCT 合成。[文案](references/generate/narration.md) [MDCT 声音帧](references/generate/speech.md)
  - **音效/音乐** 编排环境声、动作声、节奏或乐曲。[音效与音乐](references/generate/music-sound.md)
- **音视频** 把画面和需要的旁白、音效或音乐写在同一份 SVG、同一条时间轴上。[音画编排](references/generate/audiovisual.md) [同步](references/shared/sync.md)

用户说“视频”时，按内容判断是否需要声音。有讲解、对白、配乐或音效就走音视频。视频和音视频默认带[字幕](references/generate/video.md#给视频配字幕)，用户可关闭。

### 创作画面

1. 先把用户指定的主体、关键动作和观看角度对应起来。为插画、角色、材质、空间或复杂动作创作时，先读[美术参考](references/shared/art.md)，再查一个与本作最难画的细节相关的参考。简单图标、已有作品原样导出和纯音频跳过。
2. 由你编写本作的造型和动作。优先用原生 SVG 路径、分层、运动与遮挡。需要三维视角时按[三维制作](references/generate/cinema.md)搭景。内置形状或特效无法表现主体、运动或材质时，主动阅读[自绘与逐帧渲染](references/generate/authored.md)，在作品目录编写绘制程序并接入同一份 SVG。不要把能力限制在预设里。无需用户另行要求编程或提供模型。
3. 在长片导出前先做难度最高的短镜头。用工具实际看清主体近景、关键动作前后和全景。按[验收](references/shared/review.md)修到无需标签也能识别主体和动作，再扩展到其余镜头。用户允许的抽象风格照常保留。

## 转换

- **音频** 录音转可播放的音频 SVG。保留原件，说明有损编码。MusicXML 走读谱。[录音](references/convert/audio.md) [读谱](references/convert/score.md)
- **图像** 按图重绘可编辑 SVG。五线谱图片或 PDF 要听演奏时走读谱，只保留版面时重绘。[重绘](references/convert/image.md) [读谱](references/convert/score.md) [欢乐颂转谱](references/convert/score.md#欢乐颂转换案例)
- **视频** 预留入口。当前无法从成片还原可编辑场景，说明限制并保留原片。

## 生成选项

### 导演模式

所有生成任务都可手动开关。用户指定时遵循选择，未指定时根据提示词判断。转换保留原作，跳过编排。

- **关闭 Direct** 用户已说清怎么做，或直接呈现就能满足要求。直接写作品。
- **开启 Directed** 需要设计观看顺序、叙事、节奏或声部关系。读[导演编排](references/generate/directing.md)，在首份 SVG 内用简短注释记下安排，接着写作品。只在用户要求先审时单独交分镜。

### MDCT 旁白

旁白和对白只用 `omni:mdct`，由本地代码解码并混音，不接外部 TTS。新写普通话旁白时，用声韵参考或原创系数写整句声音帧，标出字位，显式加 `phrasing="natural"`。按需在至少 160 ms 的安静停顿中用 `inhale` 加轻吸气。保留旧谱的原有参数，未标字位的录音、音效和音乐不加连读。

字幕可用中文或英文。随包声韵字典仅覆盖普通话。已有其他语言的录音可走[录音转换](references/convert/audio.md)。旧版非 MDCT 旁白按[迁移说明](references/generate/speech.md#迁移旧旁白)处理。

## 精选创作案例

用户明确要求复用或改编时按指定范围保留。其余新作先依据需求搭建当前作品，按需在[精选案例](assets/examples/showcase/README.md)中选最贴切的一个，仅参考相关事件引用、结构或技巧。重新设计主体、动作、镜头、台词和声音。不要搜索工作目录以外的旧项目、下载同题成片或替换原稿的标题和版本号交付。无关示例跳过。

| 创作难点 | 参考 |
|---|---|
| 多声部、演奏动作、镜头与旁白的联动 | [交响乐](assets/examples/showcase/symphony/scene.zh.svg) |
| 一句话触发零件运动、接触与拟音 | [打字机](assets/examples/showcase/typewriter/scene.zh.svg) |
| 连续的机械讲解与动作声 | [缝纫机声音稿](assets/examples/showcase/lockstitch/scene.zh.svg)，剖面需要重新绘制 |
| 手绘插画、局部编辑与素材组合 | [明信片](assets/examples/showcase/singing-postcard/scene.svg) |

[如何借鉴精选案例](references/generate/templates.md)。回归测试样本位于 `scripts/fixtures/`，只用于执行程序的技术核验，不作为画面或叙事参考。

## 执行与交付

- 已有作品只需修改、检查或导出时，直接查[编辑与验收](references/shared/review.md)。编写源稿查[场景语法](references/shared/scene.md)，写频谱或封装声音查[音频格式](references/shared/audio-svg.md)。
- 使用 Node.js 22.13+，将 `OMNI` 设为本目录 [omni.mjs](scripts/omni.mjs) 的绝对路径。保留原件，输出到新路径。
- 要求一次出稿时，先备齐输入与参考，写完仅检查、封装、导出。失败保留首稿并报告。导演模式不决定调用次数。严格一次模型请求须提前备齐上下文，用调用日志核实。
- 静态图用 `check`，场景用 `verify`，转换按对应说明复核。技术通过只说明能编译。按需求逐项检查实际画面、字幕和声音，发现缺失就修改并复看。明确区分已实现、未实现、未核验；不能将占位预览称为完成。
- 自绘作品交主 SVG、所需绘制源码、资源、复现命令和目标成片，先在新目录验证可重建。默认图片和转换交 SVG，音频交 WAV，视频与音视频交源 SVG 和可播放 HTML，三维交源 SVG 和 MP4。原生多段见[流式同步](references/shared/sync.md#流式同步)。
