# 图像与动画

静态图只写[原生图形](../shared/scene.md#原生图形)，省去动画和声音。按目标画幅设置 `viewBox`。按遮挡顺序放置背景、主体、前景和标注。沿用用户指定的风格、底色与透明度。

插画按[美术参考](../shared/art.md)处理轮廓与遮挡。人物近景先确定脸的朝向、哪只手在做什么，再画可见的五官和手指。

## 从形状到图层

> 想给家里的面包店画个小门牌，今天写“刚出炉”。卖完了我自己换字，别让我重新画一张。

让吊绳搭在门上的钉子上，牌子稍稍偏向一边。钉子留在门上，吊绳、木牌和字一起挂在下面。文字居中，换成“明早见”也不用挪位置。

```xml
<g id="sign" transform="translate(640 210)">
  <g id="board" transform="rotate(-4)">
    <path d="M-146 152L0 0L146 152" fill="none" stroke="#97633f" stroke-width="6"/>
    <rect x="-220" y="142" width="440" height="146" rx="17" fill="#873d29"/>
    <text id="message" y="236" text-anchor="middle" font-size="64" fill="#fff3cd">刚出炉</text>
  </g>
  <circle r="10" fill="#503c28"/>
</g>
```

保留 `message` 方便换字。要挪整块门牌就改 `sign` 的位置。想让牌子歪一点，只改 `board` 的角度。

## 动作

若后来想把开门那一下也画出来，让门牌绕钉子轻轻晃两下。把下面的动画放进 `board`，保留初始角度 `rotate(-4)`。

```xml
<animateTransform id="sway" attributeName="transform" type="rotate"
  begin="400ms" dur="1.2s" values="-4;6;-3;1;0" fill="freeze"/>
```

- 延迟出现的元素先写 `opacity="0"`。动画是目标的直接子元素。`from` 或 `values` 的首项只在动画启动后生效。
- 复杂轮廓先画接触姿态，再安排接近与离开。画鹤低头点水时，先让喙尖恰好落在水面，再围绕颈部转轴设计下探和抬头的角度。
- `animateTransform` 支持 translate、rotate、scale、skewX、skewY。rotate 支持角度和旋转中心。
- `animate` 支持 opacity、fill-opacity、stroke-opacity、stroke-width、stroke-dashoffset、cx、cy、r、rx、ry、x、y、x1、y1、x2、y2、width、height、fill、stroke。路径形变可改用局部关节变换、裁剪或不同姿态的显隐切换。
- 提供 `dur` 和 `values`，或 `dur` 与 `from`、`to`。calcMode 选 linear、discrete 或 spline。keyTimes 从 0 到 1，和 values 项数一致，顺序递增。每个 spline 区间给四个贝塞尔控制值。每次动画只运行一次，暂不支持路径运动、自动重复或动力学模拟。
- begin 引用动作时写原生 SMIL。跟随旁白或声音时用[同步规则](../shared/sync.md)中的 omni:begin，工具会改写为浏览器可用的秒数。
