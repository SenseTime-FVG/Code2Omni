<div align="center">

# Code2Omni

**One Language, One Timeline, Multiple Modalities.**

[项目主页](https://lucy-0207.github.io/Code2Omni/) · [互动演示](https://lucy-0207.github.io/Code2Omni/enables.html) · [快速开始](#怎么用) · [English](README.md)

</div>

**Code2Omni 是一个多模态创作 Skill。** 通过统一的 SVG 表示和共享时间轴，生成、转换与编辑图像、动画、语音、音乐和音效。加载 Skill 即可使用，无需针对 Code2Omni 训练新模型。

## 作品预览

<p align="center"><a href="https://lucy-0207.github.io/Code2Omni/media/ode.mp4"><img width="86%" src="skills/code2omni/assets/examples/showcase/symphony/cover.jpg" alt="一场交响乐是如何诞生的？ · 欢乐颂"></a><br><b>一场交响乐是如何诞生的？ · 欢乐颂</b></p>

[完整成片 · 60 秒 · 1080p](https://lucy-0207.github.io/Code2Omni/media/ode.mp4) · [互动时间轴](https://lucy-0207.github.io/Code2Omni/enables.html#concert) · [可编辑 SVG 原稿](skills/code2omni/assets/examples/showcase/symphony/scene.zh.svg) · [案例源稿](skills/code2omni/assets/examples/showcase/README.md)

通过同一条时间轴连接讲解、乐器起音、演奏动作和镜头切换。成片由 Blender 完成舞台与人物渲染，随包原稿保留可编辑的原生音轨、动作和镜头时序。

<table>
<tr>

<td width="33%" align="center" valign="top"><a href="https://lucy-0207.github.io/Code2Omni/works.html#typewriter"><img width="100%" src="skills/code2omni/assets/examples/showcase/typewriter/cover.jpg" alt="打字机的 T 键与连杆"><br><b>打字机如何印出一个字？</b></a><br><a href="https://lucy-0207.github.io/Code2Omni/works.html#typewriter">互动演示 ↗</a></td>
<td width="33%" align="center" valign="top"><a href="https://lucy-0207.github.io/Code2Omni/enables.html#sewing"><img width="100%" src="skills/code2omni/assets/examples/showcase/lockstitch/cover.jpg" alt="旋梭钩住红色面线"><br><b>缝纫机如何缝出一针？</b></a><br><a href="https://lucy-0207.github.io/Code2Omni/enables.html#sewing">互动演示 ↗</a></td>
<td width="33%" align="center" valign="top"><a href="https://lucy-0207.github.io/Code2Omni/enables.html"><img width="100%" src="skills/code2omni/assets/examples/showcase/singing-postcard/cover.jpg" alt="一张会唱歌的明信片"><br><b>一张会唱歌的明信片</b></a><br><a href="skills/code2omni/assets/examples/showcase/singing-postcard/scene.svg">可编辑原稿 ↗</a></td>
</tr>
</table>

[更多案例、可编辑源码与制作说明](skills/code2omni/assets/examples/showcase/README.md)

## 能做什么

Code2Omni 支持两类工作：**从零生成**新的内容，以及**将已有素材转换**为可编辑的 SVG。

### 生成

- **图像**：生成可编辑的静态 SVG 图像，保留图形对象和图层结构。[图像](skills/code2omni/references/generate/image.md)
- **视频**：生成无声动画。二维作品使用原生 SVG 动画，需要空间运镜时可使用三维场景与相机，复杂造型可编写独立的绘制模块。[视频](skills/code2omni/references/generate/video.md) · [三维](skills/code2omni/references/generate/cinema.md) · [自绘](skills/code2omni/references/generate/authored.md)
- **音频**：
  - **旁白**：根据文稿编排普通话语音，用本地 MDCT 声音帧合成，保留字位、停连和强弱控制。[文案](skills/code2omni/references/generate/narration.md) · [MDCT 声音帧](skills/code2omni/references/generate/speech.md)
  - **音效与音乐**：编排环境声、动作声、节奏和音乐，控制事件的起止与参数。[音效与音乐](skills/code2omni/references/generate/music-sound.md)
- **音视频**：在同一份 SVG、同一条时间轴上联合描述画面、旁白、音效和音乐，建立字位、音符与视觉动作之间的时间关系。[音画编排](skills/code2omni/references/generate/audiovisual.md) · [共享时间轴](skills/code2omni/references/shared/sync.md)

视频和音视频默认带字幕，用户可关闭。提供 [Direct / Directed 创作模式](skills/code2omni/references/generate/directing.md) 以及对人物、插画与场景的 [美术参考](skills/code2omni/references/shared/art.md)。

### 转换

- **音频 → SVG**：将已有录音编码为可播放的音频 SVG。编码有损，需保留原录音。[录音转换](skills/code2omni/references/convert/audio.md)
- **图像 → SVG**：按原图重绘为结构化、可编辑的图形对象，而不是把位图直接嵌进 SVG。[图像重绘](skills/code2omni/references/convert/image.md)
- **乐谱 → 有声 SVG**：读取 MusicXML 或转写五线谱图片、PDF 中的音符与时值，生成可播放的乐谱；只保留版面时按图像重绘。[读谱](skills/code2omni/references/convert/score.md)
- **视频 → 可编辑场景**：预留入口，当前尚不支持从普通成片自动逆向重建可编辑场景。

**编辑与复用**：修改颜色、动作、语速或音量，替换音乐或复用场景；通过时间引用保持相关事件同步。[编辑、检查与导出](skills/code2omni/references/shared/review.md)

图像与转换结果保存为 **SVG**，音频交付 **WAV**，视频与音视频保留源 SVG 和可播放 HTML，并支持 [导出 MP4](skills/code2omni/references/shared/review.md)。自绘场景同时提供绘制程序、必要资源和 MP4，供本地复现。

## 怎么用

以 Codex 为例。安装 Node.js 22.13+；浏览器预览无需安装 npm 项目依赖。MP4 导出另需 FFmpeg 与 sharp，原生三维导出另需 C++17 编译器。

### 1. 安装到项目

在目标项目根目录执行：

```sh
git clone https://github.com/SenseTime-FVG/Code2Omni.git Code2Omni
mkdir -p .agents/skills
test ! -e .agents/skills/code2omni && cp -R Code2Omni/skills/code2omni .agents/skills/code2omni
```

如果已有仓库压缩包，将其中的 `skills/code2omni/` 完整目录放入 `.agents/skills/code2omni/`，确认 `SKILL.md` 直接位于其中。先验证随包案例：

```sh
SKILL=.agents/skills/code2omni
node "$SKILL/scripts/omni.mjs" preview "$SKILL/assets/examples/showcase/typewriter/scene.zh.svg" -o typewriter.html
```

浏览器打开生成的 HTML 即可试听，无需 API 密钥。

### 2. 描述你想做的作品

在项目中新开一个 Codex 会话。制作动画时，可以先说明主题和时长，再描述画面和声音如何配合，最后指定输出格式。

> 用 Code2Omni 做一段 15 秒的动画，讲解打字机怎样在纸上印出一个字母。
>
> 旁白说到「按下」时，T 键开始下沉。接着用慢镜头展示字锤抬起的过程。字锤碰到色带的瞬间，响起一声清脆的敲击声，纸上同时出现字母 T。
>
> 配普通话旁白和中文字幕，给我能在浏览器里播放的 HTML 和可编辑的 SVG 源文件。

### 3. 预览并修改

用浏览器打开生成的 HTML，点击播放。需要修改时，在同一会话里说明想改哪里、哪些内容要保持不变。

> 把字锤抬起的过程延长半秒。敲击声和字母 T 仍然要在字锤碰到色带时出现。旁白和字幕的时间保持不变。

保留 SVG 源文件，之后就可以在此基础上继续修改。需要分享成片时，可以让 Codex [导出 MP4](skills/code2omni/references/shared/review.md)。

## 代码结构

```
README.md
README.zh-CN.md
LICENSE
THIRD_PARTY.md
skills/code2omni/
  SKILL.md          # 给模型看的创作入口
  references/       # 生成、转换、同步及编辑规范
  assets/
    examples/       # 精选作品和源文件
    conversions/    # 转换输入
    style-guides/   # 美术参考
    upstream/       # 可选画风引擎
  scripts/
    omni.mjs        # 独立编译、合成、预览与导出工具
    cinema/         # 原生三维执行组件
    regression.mjs # 离线回归检查
    fixtures/      # 技术测试数据
  LICENSE
  THIRD_PARTY.md
  licenses/         # 依赖与素材许可
```

可在仓库根目录运行 `node skills/code2omni/scripts/regression.mjs` 验证时序与混音。

## Contributors

<table>
  <tr>
    <td align="center" width="140">
      <a href="https://github.com/Lucy-0207"><img src="https://avatars.githubusercontent.com/u/122145680?v=4&amp;s=192" width="96" height="96" alt="Lucy-0207"/></a><br/>
      <a href="https://github.com/Lucy-0207">Lucy-0207</a>
    </td>
    <td align="center" width="140">
      <a href="https://github.com/JeffLu123456"><img src="https://avatars.githubusercontent.com/u/91300594?v=4&amp;s=192" width="96" height="96" alt="JeffLu123456"/></a><br/>
      <a href="https://github.com/JeffLu123456">JeffLu123456</a>
    </td>
    <td align="center" width="140">
      <a href="https://github.com/guohewei"><img src="https://avatars.githubusercontent.com/u/76649774?v=4&amp;s=192" width="96" height="96" alt="guohewei"/></a><br/>
      <a href="https://github.com/guohewei">guohewei</a>
    </td>
    <td align="center" width="140">
      <a href="https://github.com/tongwwt"><img src="https://avatars.githubusercontent.com/u/69008673?v=4&amp;s=192" width="96" height="96" alt="tongwwt"/></a><br/>
      <a href="https://github.com/tongwwt">tongwwt</a>
    </td>
  </tr>
</table>


[项目主页](https://lucy-0207.github.io/Code2Omni/) · [更多作品与源码](skills/code2omni/assets/examples/showcase/README.md) · [许可](LICENSE) · [第三方声明](THIRD_PARTY.md)
