# 同步和时间轴

在一个地方确定动作时长，其余事件引用它。保留语义依赖，工具会解析绝对时间。采样索引从 0 开始，采样率 48000 Hz。区间包含起点，不含终点。

| 写法 | 含义 |
|---|---|
| 0.4s 或 400ms | 相对作品开头 |
| swing.begin、swing.end | 动作开始或结束 |
| swing.end+0.2s | 结束后 200 ms |
| ring.end-100ms | 音效结束前 100 ms |
| guide.word(3) | 旁白第 3 个字词标记的起点，序号从 1 开始 |

- 声音节点直接使用 begin="guide.word(3)" 等引用。原生动画若跟随其他动画用 begin="swing.end"。若引用音轨或旁白，写 begin="indefinite" omni:begin="guide.word(3)"。编译后的无声 SVG 和播放器都能运行该动画，未编译原稿中的这一项会等待。
- 可以先引用后声明。每条引用最多带一个偏移，不接受循环、负起点和超时。省略 begin 时从 0s 开始。时间轴、动画、音符和钟声的 `dur` 必须为正。MDCT 轨从帧数计算时长，不写 `dur`。

## 旁白字位

- [MDCT 声音帧](../generate/speech.md)只按显式的 `# 字词` 标记计数。`# 停顿` 划分边界，`_` 占一帧，两者都不占字位。第 i 帧从 1 开始编号，中心在音轨起点后的 i × 512 个 16 kHz 采样点处，即统一时间轴上的 i × 1,536 个采样点。
- `phrasing="natural"` 在已有声音帧内处理连读，`inhale` 只利用已有长停顿。两者都保留字位。若要让一句话推迟，增加前面的停顿帧或修改音轨起点。

修改时长后执行 `verify`，在 `events` 中按 `words[].index` 找到字位，核对依赖它的事件。字词的起止均为镜头内的 48 kHz 采样位置。浏览器以音频时钟刷新画面，实测同步仍受帧率与设备延迟影响。

## 示例字位

假设 MDCT 旁白 `guide` 从 0.418 秒开始。第 1 帧的字位起点在 0.418 + 0.032 = 0.450 秒。钢琴音和圆点动画共用以下三个锚点，持续时间可以不同。

| 字 | 引用 | 帧号 | 绝对时间 | 48 kHz 采样位置 |
|---|---|---|---|---|
| 低 | `guide.word(1)` | 1 | 0.450 秒 | 21,600 |
| 中 | `guide.word(2)` | 14 | 0.866 秒 | 41,568 |
| 高 | `guide.word(3)` | 29 | 1.346 秒 | 64,608 |

## 流式同步

接收器把一个完整的 SVG 根当作一段，一段内可以切换多次机位。原生二维场景可在浏览器连续播放。含三维层的场景请按[视频导出](review.md#导出与检查-mp4)处理。

向接收器或标准输入连续写入 UTF-8 SVG，不夹带解释或 Markdown 围栏。每段最长 60 秒，最多 100 万字符。每段独立声明命名空间、图形、音轨和锚点，ID 不能跨段引用。允许按字节拆包或一次发送多个根。每次根元素闭合后编译该段。需要早些开播时先写一段短而完整的内容。

### 标准输入与输出

```sh
cat a.svg b.svg | node "$OMNI" stream - > shots.ndjson
```

`-` 表示标准输入，不能和文件名混用。输出是逐行 JSON。`index` 从 1 起算，`start` 和 `samples` 均以 48 kHz 的每声道采样数计。

| `type` | 内容 | 验收 |
|---|---|---|
| `scene` | `index`、`title`、`start`、`samples`、`rate`、编译后的无声动画 `svg`、镜头内的 `events` | 首镜起点为 0。事件与字位的全局位置等于 `scene.start` 加局部位置。 |
| `pcm` | `index`、全局 `start`、`samples`、Base64 编码的 `data` | 16 位小端有符号 PCM，左右声道交错。每块最多 4,800 个采样，解码后恰为 `samples × 4` 字节。相邻块首尾相接。 |
| `end` | `scenes`、总 `samples`、`rate` | 正常结束仅有一行汇总。总时长为 `samples / rate`。 |

验证实时性时，写完第一份 SVG 后保持管道打开。应能在第二份到达前读到 `scene` 和首个 `pcm`。输入截断或格式错误时，前面已输出的块仍然可用，命令报错退出，不写 `end`。

### 浏览器接收器

`node "$OMNI" stream --player -o live.html` 生成空接收器。用户可在页面里发送片段或选择文件。接入代码时，在页面的点击事件中调用以下函数。`chunks` 是依次提供 SVG 字符串或 UTF-8 `Uint8Array` 的可迭代对象。

```js
async function play(chunks) {
  const player = window.code2omni
  await player.start()
  for await (const chunk of chunks) await player.write(chunk)
  await player.end()
  return player.stats()
}
```

逐次等待 `write`，让浏览器按缓冲进度取数。`end()` 表示结束输入，已排入的音频仍会继续播放。`stats()` 返回镜头数 `scenes`、已排入采样数 `samples`、播放位置 `played`、续传时的缓冲耗尽次数 `stalls` 和输入状态 `ended`。在无报错且 `ended` 为真、`played === samples` 时播放完成。`reset()` 停止当前会话并清空队列。

画面与当前字位跟随音频时钟。暂停或等待续传时，时间轴停在原处。`stream a.svg b.svg -o demo.html` 会把源码嵌入网页，模拟分包到达，适合离线复验。页面接收 SVG 源码，不能直接导入命令行输出的 NDJSON。
