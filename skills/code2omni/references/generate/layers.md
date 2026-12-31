# 多层画面与字位同步

内置 Canvas 特效和 Three.js 图元有固定范围。需要自己定义曲面、骨架、投影或逐帧绘制时，使用[作品自绘层](authored.md)。

用一份 SVG 保留原生文字与路径。在 `omni:timeline` 中加入 `omni:canvas` 特效或 `omni:scene3d renderer="three"` 三维层。各层引用同一条时间轴。

- 《星尘的琴弦》用 `dust` 和 `ribbon` 铺底，让 `burst` 和 `ripple` 跟随铃声开始。指定固定的整数 `seed`，方便来回跳转比较。
- 《第一声》让天象仪的相机、粒子和声音共享时间点。Three.js 预览需要 WebGL2。
- 为雨声旁白加一个涟漪时，将下行放进时间轴。它跟随“远”字，无论是否启用句级连读，起点都在 1.728 秒。

```xml
<omni:canvas id="ring" type="ripple" begin="line.word(7)" x="450" y="145" radius="105" dur="1s"/>
```

运行 `node "$OMNI" verify scene.svg` 核对声音与图层的起点，再用 `node "$OMNI" preview scene.svg -o scene.html` 对照播放和跳转。保留可编辑源稿，输出到新文件。

参照[音画验收表](../shared/review.md)核对三个例子的源稿和同步点。
