# 用一份 SVG 拍三维讲解

三维与导演模式独立选择。下面的几何体用于合适的真实形状、部件或构图草稿。对于有机轮廓、关节、表面细节、形变或复杂受力，先读[美术参考](../shared/art.md)和[自绘接口](authored.md)。自己写出曲面、实体、姿态与相机投影，或用别的可复现方法实现。物件 ID 和 cue 只提供标识与时间，不会自动造型或驱动动作。只绕着临时占位物运镜不能交付。

要绕过物体看背面、贴近啮合处、让反光随视角移动或换焦点时使用。默认交付这份源 SVG 和 MP4。文件中的三维层由本工具读取，普通浏览器只懂其中的原生图形。要求纯 SVG、网页直接播放、透明矢量输出或低延时实时播放时走[原生视频](video.md)。三维与 Direct / Directed 可以自由组合。

## 从一次碰撞开始

让一颗球落到琴键上，先算出两者相切时球心的位置。球的半径 0.38，键面高 0.51，触键一刻球心高 0.89。球从 2.55 落下，位移就是 −1.66。先把这个落点摆准，再选能看清间隙的角度。把动作写成以下两段。

~~~xml
<omni:sphere id="ball" radius=".38" position="0 2.55 0" material="marble">
  <omni:move id="fall" begin=".65s" dur=".65s" by="0 -1.66 0" ease="in"/>
  <omni:move begin="fall.end" dur=".9s" by=".35 0 0" arc=".8" ease="linear"/>
</omni:sphere>
~~~

让相机切点、亮灯和琴音都引用 fall.end。若想让琴音听起来抢先，在声音上试 fall.end-200ms，球、灯和相机保持原位。两次分开播放才容易听出区别。换到台球时，先确定两球心相隔两个半径的瞬间，动作分成接近与离开，再把球杆声和球碰球声放到各自的接点。

## 一镜怎样接下一镜

先写[场景](../shared/scene.md)的标准 SVG 根，viewBox 用 0 0 1280 720。在同一个 metadata 内并排放一个 omni:timeline 和一个 omni:scene3d。音符、音效、MDCT 旁白和[同步字幕](../shared/scene.md#字幕)放在 timeline。相机、三维物体、时间锚点放在 scene3d。指示线和矢量特写可用根下原生 SVG/SMIL 覆在三维画面上。id 全文唯一。

- 以 Y 为高度，X 向右，正 Z 朝默认观察者。位置写三个数，角度写度数。先在接触点附近定原点，再定比例。
- 首个 omni:camera 从 0s 开始，其余按 begin 严格递增排列，一直显示到下一台相机接管。position 是起点，to 是终点。target 与 lookAt 分别是起止注视位置，默认看原点。省略终点就固定。指定 track="ball" 时四组坐标都相对球心，球移动时相机和注视点一起走。不要让机位穿过目标或纵向越过极点。环绕时写 orbit="60"，相机会在移动基础上绕注视点的 Y 轴再转 60 度。从正 Z 方向开始时正角转向正 X。换到下一机位时记得继承旋转后的实际落幅。
- lens / endLens 是焦距与画幅宽度之比，默认 0.94，取 0.1 至 4。焦平面穿过注视点。blur 控制离焦强度，0 至 3，默认 0.65。roll / endRoll 为画面倾角。可写 dur 限定移动时间，之后停稳到切点。省略 dur 时移动占满该镜。需要引用运动的 .end 时给相机显式 dur。
- `omni:camera` 的 `label` 是左上角短标题，最多 22 字。`caption` 是随切镜更换的底部字幕，最多 35 字，适合无旁白的一镜一问。跨镜旁白让字幕跟随语音字位，机位上省去重复台词。取帧确认字幕没有盖住触点。
- 要让观众比较两个物体的运动，先交代相对位置，再切到接触点。比如拍一对齿轮，从全景切到啮合处，沿同一接点拉到顶视。给每个轮子各标一个红点，锁住相机，等两点都回到起始位置再拉开。

## 换题时迁移哪一层

拍车窗外的树和灯塔时，让相机的轨迹平行于窗面。焦距不变，树离轨迹 8 个单位，灯塔离轨迹 32 个单位。相机横移 4 个单位时，1280 宽、lens 为 0.8 的投影中，两者分别移动 512 和 128。让车停下后再标出四格和一格。这样连同一棵树经过灯塔前面的遮挡也自然成立。换成走廊里的近柱和远门时仍然可以使用这套办法。比较阶段保持机位方向与焦距不变。

## 让模型搭自己的景

| 元素 | 关键属性与用途 |
|---|---|
| omni:box | size 为长、高、深。bevel 倒角，angle 为俯视顺时针转角。靠明暗不同的倒角交代厚度 |
| omni:sphere | radius 为半径，material="marble" 是带金线的红色弹珠，普通球选 enamel 加颜色 |
| omni:cylinder | radius、height，axis 取 x、y 或 z，默认 y。薄圆柱可作表盘 |
| omni:ring | radius、tube 管半径，axis 指法向。贴着表面时留一条细缝 |
| omni:gear | radius 为节圆半径，teeth 为 8 至 80 的整数，phase 可取 driver 或 follower。左右一对共用半径与齿数之比，中心距等于半径之和，angle 为起始角 |
| omni:table | 配有木框和定位螺丝的可选工作台，中心在原点，size 写宽深两个数，默认 13 8。别的环境可自行搭建 |
| omni:light | 位置、color、power，按时间控制一点局部光。当前同刻以最后一盏为准 |
| omni:cue | id、begin、可选 dur。可以只写一次事件，让不同物件、镜头、音乐或音效引用它 |

普通物件用 position 表示中心，默认在原点。color 写六位十六进制。material 可选 matte、metal、enamel、wood、glow、rubber、brass、marble。固定棚灯提供基础照明。碰撞、反弹与阴影为设计效果，轨迹须由作者给出。需要临时显示时，物件同时给出 begin 与 dur。

- 给可移动物件添加子节点 omni:move，by 是三维位移，arc 在半途叠加给定高度的抛物线。盒子、齿轮和带纹路的弹珠还支持 omni:turn，by 为角度，弹珠绕画面前方的 Z 轴滚动。都要给 dur，多个动作累加并保留终值。物件的显示时间不改变动作的时钟。相机和动作均可用 ease="smooth"、linear、in 或 out。匀速旋转用 linear。
- 时间统一由 48 kHz 的[事件解析器](../shared/sync.md)求解。三维动作在自身 begin 直接写 ring.begin、fall.end、guide.word(3) 或偏移。原生 SMIL 跟随三维动作时用 begin="indefinite" 和 omni:begin="fall.end"。避免自引用。需要固定一段时间再换景，给两组物体各自设置显示窗口并让换景点共用同一个事件。

## 出片与复查

Node 22.13+。数值校验只需随包脚本。画面需要 C++17 编译器、sharp 和完整的 scripts/cinema 目录，MP4 还需 FFmpeg 与 libx264。命令从作品目录运行，使用新输出路径。

~~~sh
node "$OMNI" verify scene.svg -o timing.json
node "$OMNI" frame scene.svg --at 1.3 --width 768 -o contact.png
node "$OMNI" render scene.svg --width 1920 --fps 30 -o film.mp4
~~~

先验收低分辨率的起幅、切点前后、接触和落幅。看遮挡、交接位置、运动方向和字幕可读性，再试听关键声音。录入另一个事件时间后，比较 verify 的 cinema.shots 和 events，抽查导出结果。可将多个独立根顺次导出 MP4，每根用自己的 id，帧号在全片时间轴上计算。三维暂不支持浏览器 preview、导出无声矢量副本或叠加二维 --style。
