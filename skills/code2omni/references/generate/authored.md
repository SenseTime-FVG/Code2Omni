# 为当前作品编写绘制程序

优先把能直接表达的内容写成原生 SVG 路径、分层运动和场景数据，必要时编写生成器。需要逐帧变形、复杂几何、真实关节或自定义光照时，在作品内写一个独立的 draw.mjs。它可以使用程序化三维投影、软件光栅、离屏 Canvas 或本地渲染器。按需求和可用依赖选择。不要改安装目录。创作 SVG 始终保存时间轴、声音、字幕、关键参数和可编辑形状。要求单文件且不允许附加代码时，将最终矢量形状与关键帧直接写回原生 SVG。

## 从形体到动作

先列出该主体不可缺的形状、连接和运动自由度。写可重复调用的造型函数，用局部坐标安排部件与动作轴，关节和末端使用同一组变换。先做动作幅度最大或遮挡最多的镜头，再组装其它场景。把实例差异做成参数。真实三维要有随视角变化的投影、厚度、光照和遮挡。相机坐标系可用目标方向与向上向量构造正交基，顶视时换参考轴。按深度裁剪和排序，交叉曲面可用深度缓冲。远景按投影大小简化，近景保留结构、接缝和材质。不要用一个贴图推拉代替物体运动。

将因果事件放在 `omni:timeline` 下，例如 `<omni:cue id="touch" begin="1s" dur=".25s"/>`。同一触发点可被音轨、相机、图形和自绘模块共同引用。字位、动作和声音均可作为锚点。用 `event("touch").start` 读取采样位置，按时间函数求接近、接触、形变、回弹；需要精确的取帧或跳转时不依赖前一帧状态。程序生成材质、颗粒时固定随机种子。

## 逐帧接口

给现有 `omni:timeline` 添加 `visual="draw.mjs"`。这个属性只记录普通文件名。主 SVG 可在 defs 中保存可编辑轮廓或尺寸，根下可见图形和字幕始终叠在自绘画面上，不要用不透明底图遮住它。保留 `omni:scene3d` 时使用已求解的相机和物件姿态，自绘层负责实际绘制这些物体。无需内置物体时只写时间轴。不要同时声明 omni:canvas。

```js
// draw.mjs。补全每个作品自己的 buildScene 和 paint，不复用示例成片。
export function draw({t, sample, rate, width, height, viewBox, pose, event, attributes}) {
  const mark = event('touch')
  const elapsed = (sample - mark.start) / rate
  const state = buildScene(t, elapsed, pose, attributes)
  const body = paint(state, viewBox)
  return '<svg xmlns="http://www.w3.org/2000/svg" viewBox="' + viewBox.join(' ') + '">' + body + '</svg>'
}
```

- 可用同步或异步 `draw`。返回完整静态 SVG 字符串，或恰好 `width * height * 3` 字节的 RGB Buffer 或 Uint8Array。不要返回文件名或压缩图片。可用参数 sharp 转换像素。无需从作品目录另装 sharp。耗时的曲线离散、静态背景和材质在模块内按分辨率缓存。
- `t`、`duration` 为秒，`sample` 为当前采样点，`rate` 为每秒采样数。事件数组 `events` 与 `event(id)` 含 start、end 以及可用的 words，均为绝对采样点。不存在的 ID 会报错。读取 `attributes(id).d`、`attributes(id).points` 可获得 SVG 内自定义的路径或剖面。
- `viewBox` 为四个数。三维时 `pose` 含 eye、target、lens、roll（弧度）、blur、items。每个可见物体有 id、position、angle（度）及形状参数。无三维层时 pose 为 null。自绘模块接管场景底层，时间轴上的字幕、声音和原生矢量叠层仍由引擎合成。

## 检查与交付

自绘模块是可执行的本地代码。只显式运行自己生成并检查过的模块。不能按外来 SVG 的声明自动搜索、安装或执行脚本。下面在作品目录执行，把时刻、文件名和输出尺寸换成实际值。主 SVG 与所需的全部源码一起交付，附复现命令。自绘用 PNG 和 MP4 预览，网页 preview 不加载本地模块。

```sh
node "$OMNI" verify scene.svg -o timing.json
node "$OMNI" frame scene.svg --visual ./draw.mjs --at 1 --width 768 -o test.png
node "$OMNI" render scene.svg --visual ./draw.mjs --width 1920 --fps 30 -o film.mp4
```

先看实际输出，再决定是否渲染全片。遮住文字检查辨识度，检查角度改变时动作、连接、接触和空间关系，发现缺失要回到造型或运动函数修正。用相同命令换新路径抽帧确认。检查 [交付要求](../shared/review.md)。
