# 音频 SVG · MDCT-59 Real V2

[MDCT 声音帧](../generate/speech.md)直接写频率系数。用 `pack` 封装为音频播放器。保留源 SVG 以便继续编辑字位、字幕和同步事件。

录音转换和逐帧直写共享 `mdct-r16000-h512-q9`。16 kHz 单声道，正弦窗长 1,024 点，步长 512 点，即 32 ms。编码用带符号的平方量化级 −9 到 9。59 指普通话字典的 21 个声母和 38 个韵母。音频格式本身可表达语言、音乐和环境声。

## 逐帧声音

在[场景源码](scene.md)的 `omni:timeline` 内用 `omni:mdct` 写 Q9 帧。音轨必须有 `id`，可设置 `begin`、`gain`、`variant`、`source` 和 `caption`。新写普通话旁白时显式写 `phrasing="natural"`，按需用 `inhale` 控制[长停顿内的吸气声](../generate/speech.md#句级连读和换气)。`gain` 取 0 到 2，默认 1。`variant` 默认 A，有双列参数时可选 B。使用字典时填 `source="real59"`，原创系数填 `source="original"`。时长按数据行数确定，多句可用 `begin="previous.end+200ms"` 连排。

下例只演示 3 帧的语法，不能代表完整发音。

```xml
<svg xmlns="http://www.w3.org/2000/svg" xmlns:omni="urn:code2omni:1" viewBox="0 0 640 240">
  <title>帧格式示例</title>
  <metadata><omni:timeline dur="0.16s">
    <omni:mdct id="line" source="real59" phrasing="natural">
# 马 ma3
-39 7:b23562hig364ccba 25:bb221aa 41:b12 77:1aa
-23 5:aba121dgie75ee353cc 24:babbbaabb122aa
_
    </omni:mdct>
  </omni:timeline></metadata>
</svg>
```

- 第一行数据是第 1 帧。`# 马 ma3` 把下一帧的中心标为字词起点。第一个字段是标签，第二个字段为可选的数字拼音，供连读处理使用。`# 停顿` 只划分边界。`_` 占一帧，无主成分。标记和空行不占帧。共 N 行数据时，长度为 (N+2) × 0.032 秒。单独封装时作品时长设为这个值，起点 0，gain 为 1。例中 5 × 0.032 = 0.16 秒。每条直写轨最多 1,873 行数据，整份场景仍受 60 秒上限约束。联合场景可以延后或混合，见 [同步](sync.md)。
- 每一行由整数总增益（−100 至 0 dB）和若干 `频率起点:系数串` 组成。`0…9` 分别代表 0…9，`a…i` 分别代表 −1…−9。例如 `7:b23` 展开为 `7:-2,2,3`，占用 7、8、9 三个位置。每帧频率位置为 0 至 511，各段不能重叠。第 k 个中心频率为 (k+0.5) × 15.625 Hz。
- 双音色可一次写两列增益和成对的频率段，如 `-28 -30 8:b23/b13 33:2d 70:1/-`。斜杠左为 A，右为 B，无斜杠则共用，`-` 表示该段缺省。B 的区别由模型写出的第二组参数决定。使用字典时写 `source="real59"` 并在可编辑源文件内保留字典的 sources 署名。原创系数写 `source="original"`。

## 封装与解码

```sh
node "$OMNI" check scene.svg
node "$OMNI" verify scene.svg -o timing.json
node "$OMNI" pack scene.svg -o voice.svg
node "$OMNI" decode voice.svg -o listen.wav
```

只有一条 MDCT 轨，从 0 秒起覆盖整条时间轴且 `gain` 为 1 时，`pack` 默认直接展开系数，并列出字位起点。启用 `phrasing="natural"` 后，将处理过的 16 kHz 波形重新量化为 Q9，保留原字位。其他情况先在 48 kHz 时间轴上混音，再下采样编码。多轨混音标为“时间轴混音 · MDCT 编码”。

保留源稿，用 `verify` 核对字词位置和音轨时间。帧号换算见[示例字位](sync.md#示例字位)。`pack` 只导出声音。单份原生场景用 `preview` 导出音画 HTML。`render scene.svg -o silent.svg` 只保留无声画面。

## 音色和原格式

```sh
node "$OMNI" pack scene.svg --variant B -o warm.svg
node "$OMNI" pack voice.svg --voice male -o low.svg
node "$OMNI" decode low.svg
```

`--variant B` 需原稿内有 B 列。`--voice male` 是自动降调实验。解码后检测浊音，用基音同步重叠相加独立调整脉冲间距和共振峰，再做 Q9 编码。保持采样长度和停顿，效果依赖音源，可能有电音或音高误判。它使用自动估计的音高曲线，和逐音节手调的结果会有差异。交付时注明经过自动变声。严格纯直写时，由模型直接预测目标音色的系数。

也能在原生 SVG 的 metadata 下直接写 `<audio xmlns="urn:audio-mdct" profile="mdct-r16000-h512-q9" rate="16000" …>`。以已封装的音轨为模板，保留 samples、duration、noiseGain、peak。`mdct-main` 每 16 帧一组，组的 gainDb 通常为 −18。`cosine` 的 at 为绝对帧时间，gainOffsetDb = 总增益 + 18，bins 使用有符号十进制逗号串。实际幅度为 `10^(总增益/20) × q × |q| / 81`。`stochastic-background` 按 0、10、19、32、51、77、115、160、224、301、397、512 划 11 带，knots 从 0 秒递增到向上取整后的末帧。录音和短记默认设为 −100 dB，防止重复添加擦音。完整 V2 文件可直接 `decode` 或 `pack`，只读取数据，不复制第三方脚本。

交付前按 [验收表](review.md) 检查。用浏览器单独打开生成的播放器 SVG，必要时点播放。聊天缩略图和 img 标签通常不会运行脚本。听感、可懂度和音色需要人耳判断。
