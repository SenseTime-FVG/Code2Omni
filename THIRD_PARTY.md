# 依赖与来源

本工程沿用了作者 Code2Omni 开发快照中的乐器和混音器。钟声沿用原撞钟示例中的七组频率、振幅和衰减参数，改写为固定的 JS 合成器。图形与时间语法已改为 SVG 和命名空间扩展。

- 汉字转拼音使用 pinyin-pro 3.27.0（zh-lx，MIT）。版本说明和原始许可见 `skills/code2omni/licenses/mdct/`。仅在 `refs` 查询汉字时用它提取带调拼音。
- XML 解析使用 saxes 6.0.0（ISC）及 xmlchars 2.2.0（MIT）。构建时连同 xmlchars 的 LICENSE 和拼音库声明一起写入可执行文件末尾。esbuild 用于生成随包脚本和浏览器播放器。播放器内嵌本文件与 xmlchars 许可。
- 原项目的许可选择仍由作者决定。公开分发前需复核本文件、词典、所有内嵌数据的来源及须保留的声明。

## MDCT-59 Real V2

`src/render/mdct/MDCT-59-Real.json` 和随包脚本内嵌的字典使用 Audio-CMN 的 `64k/syllabs` 子集，录音者为 Chen Wang。共选取 324 条独立音节录音，生成 5,631 帧，索引涵盖 21 个声母和 38 个韵母。字典和示例中由此改编的声学系数沿用原实验声明，与工程代码分开标注。

[Audio-CMN](https://github.com/hugolpz/audio-cmn/) (CC BY-SA 4.0, 2015), Chen Wang, Hugo Pierre Lopez. 字典的 `sources` 字段还保留了原录音信息。zh_syllabs，© 2013 Wang Chen, Lopez Hugo, Vion Nicolas。原 MP3 内标 [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/)。改编的音频数据和字典按 [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) 共享。制库时对 324 条录音做单声道 16 kHz 重采样、边缘修剪、淡化、峰值衰减、声韵分界和基频估计、MDCT Q9 量化。示例还改写了时长、增益、过渡与频率系数。字典的 `sourceUrlPattern` 给出源文件地址模板，`samples[id].sourceSha256` 标识对应的源录音。来自字典的场景音轨需标注 `source="real59"`，在源码中保留 `sources` 署名。`pack` 据此为独立音频 SVG 写入来源和改编说明。若任一镜头含此标记，MP4 导出器也会在容器的 `comment` 字段写入署名与改编说明。

## 可选本机组件

可选画风按需加载 @napi-rs/canvas。运行所需的引擎、许可及来源清单位于技能目录的 `assets/upstream/`。创作工具和参考示例另存于源码仓库的 `experiments/art/`。

- [Huashu Art Motion v1.3.2](https://github.com/alchaincyf/huashu-art-motion/tree/v1.3.2) 的 Painted Room 引擎，MIT。像素与厚涂画法加载原版 `engine.js` 和 `film.js`，随包保留 `huashu/LICENSE` 和 `huashu/ORIGINS.json`。其余场景、画法卡和说明归入实验目录。
- [Anidoodle v0.10.2](https://github.com/alexgreensh/anidoodle/tree/v0.10.2) 的网点和纸张实现，Apache-2.0。随包的 `anidoodle/halftone.js` 包含上游代码和本项目编写的分色与宿主适配，保留同目录的 LICENSE、NOTICE 和 ORIGINS.json。构建输入与上游示例归入实验目录。
- [Anatomy v1.1.0](https://github.com/wheresryan22/anatomy/tree/v1.1.0) 的几何工具、示例和说明仅用于实验，MIT。原文件及其 LICENSE 和 README.local.txt 位于 `experiments/art/assets/upstream/anatomy/`。唱机示例由本项目编写。

实验目录下的 `assets/upstream/huashu/` 和 `assets/upstream/anidoodle/` 分别用 ORIGINS.json 记录原文件出处。单独分发这些文件时需一并保留对应的许可和署名。

读取非 WAV 音频时使用本机 FFmpeg。导出 MP4 时用 sharp 将 SVG 光栅化，再调用 FFmpeg 的 libx264 和 AAC 编码器。测试和验收可使用 ffprobe。工程不捆绑这些本机组件，独立 Skill 只在相关命令中加载所需依赖。流式播放使用浏览器的 Web Audio 和原生 SVG 动画。

## 插画与人物参考

`assets/style-guides/` 保留下列来源的精选参考原文，仅供按需查阅。上游脚本不参与 Code2Omni 的构建或渲染。固定提交、原路径、完整上游 Git 目录和许可文件的对象 ID 见同目录 `ORIGINS.json`。原始 MIT 许可与署名保存在 `licenses/`，随精选参考一同分发。

- [Vector Illustration](https://github.com/syi0808/svg-skills/tree/61265b82d7800728a0c6521eb4cd89bc2b9451c2/vector-illustration) 提供 SVG 造型和画面复核方法。
- [SVG Character Redraw](https://github.com/OtohaTouka/svg-character-redraw/tree/777716edd47c80e282f6a57a678615ad73453e6c/svg-character-redraw) 提供人物观察和原图重绘方法。
- [Grainy Gouache](https://github.com/MengTo/Skills/tree/e822e1e038c94172ed35ecf986c81249795bb7a8/agent-skills/illustration/illustration-grainy-gouache) 提供水粉插画说明与示例。

## 图片对照示例

正式发布仓库仅使用本项目的明信片输入与矢量重绘作为图像转换示例；旧版来自外部 Benchmark 的花体字原图与重绘未纳入，避免将未确认授权的素材随包分发。

## saxes 6.0.0

Copyright Louis-Dominique Dubeau and contributors to saxes

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
