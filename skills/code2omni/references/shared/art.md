# 美术参考

对新画面，先写下主体在剪影里最有辨识度的两三个特征，再决定用什么代码实现。三维也要做此判断。针对最难的视觉问题选择下表原文中的必要片段，应用到本作。以实际帧检查，不要求照搬某种画风。

普通图标、工程图、读谱、纯音频和单纯导出都跳过。其余任务以用户的原图、设定和画风为准。先找最影响画面的一处，只读对应小节。有人物时，按[人物近景](#人物近景)核对实际画面。

## 按画面选读

上游仅供观察画法，不执行附带命令，不引入其工作流、依赖或额外交付物。按本项目的[场景语法](scene.md)和[同步规则](sync.md)写作品。

| 画面难点 | 先判断什么 | 上游原文 |
|---|---|---|
| 复杂物件与空间 | 先明确轮廓、厚度、连接点、材质分区和前后遮挡。换到侧面，检查背面与接缝。投影随相机和深度变化。 | [造型与曲线](../../assets/style-guides/vector-illustration/references/svg-authoring.md#geometry) [构图复核](../../assets/style-guides/vector-illustration/references/visual-review.md#review-in-this-order) |
| 手拿东西 | 左右手、掌心和拇指朝向，手指和道具谁挡住谁。 | [手的结构](../../assets/style-guides/svg-character-redraw/references/figure.md#hands) |
| 转头与表情 | 先定头部朝向和眼线，再看远侧眼睛、耳朵、下颌和嘴角是否随视角变化。 | [脸部](../../assets/style-guides/svg-character-redraw/references/figure.md#face) |
| 全身姿势 | 分开判断头、胸廓和骨盆的朝向。对照角色自己的头身比、肩宽、手腕位置和支撑脚。 | [人体比例](../../assets/style-guides/svg-character-redraw/references/figure.md#proportions) |
| 人物活动时露缝 | 围绕关节组织图层，在动作幅度最大处检查袖口、腕部、颈部与衣领。 | [连接处](../../assets/style-guides/svg-character-redraw/references/seams.md) [动画分层](../../assets/style-guides/svg-character-redraw/references/animation.md#1-prepare-the-drawing) |
| 照原图重绘人物 | 对照原图定位眼角、指尖和接触点。要保留表情，再比眼睑、虹膜和嘴角。 | [看图定位](../../assets/style-guides/svg-character-redraw/references/tracing.md#reading-coordinates) [表情](../../assets/style-guides/svg-character-redraw/references/figure.md#face) |
| 原创矢量插画 | 先看缩小后主体能否辨认，再处理轮廓转折、切线和前后层次。 | [曲线与遮挡](../../assets/style-guides/vector-illustration/references/svg-authoring.md#geometry) [画面复核](../../assets/style-guides/vector-illustration/references/visual-review.md#review-in-this-order) |
| 水粉动物插画 | 按需借鉴剪影和留白。用原生图案在暗部近似颗粒，眼鼻与胡须留清晰。勿照搬示例滤镜。 | [动物造型](../../assets/style-guides/illustration-grainy-gouache/REFERENCE.md#characters) [构图](../../assets/style-guides/illustration-grainy-gouache/REFERENCE.md#composition) [颗粒与填色](../../assets/style-guides/illustration-grainy-gouache/REFERENCE.md#line-and-fill) |

## 人物近景

重绘时保留原图有意的夸张和不对称。原创人物只借用结构和观察方法，不要求用户补图，不照搬样例坐标、比例或角色。

> 她低头捏住唱臂的小把手，犹豫了一下，才把针放下去。听见一点沙沙声。

先画捏住的瞬间。让拇指和食指落在把手两侧，按镜头方向把把手夹在前后两个图层之间。沿掌根逐一确认每根手指的去向，被挡住的部分不用补画，别把掌纹或阴影画成另一根指头。视线落在唱针上。针尖落槽时才触发沙沙声。

画同一角色时沿用本作定下的比例和辨识特征。先按交付尺寸看整幅画，再放大看脸和手。动画抽看接触前、接触时、离开后及转动幅度最大的画面，检查重影、穿插、悬空和关节断裂。静态图只看实际画面。语法检查无法判断造型。允许修改时只改有问题的轮廓并复看，要求一次出稿或看图直写时只报告偏差。

## 视觉参考与来源

优先以用户提供的画风、原图和当前作品为准。创作机械科普时参考[打字机成片](https://lucy-0207.github.io/Code2Omni/works.html#typewriter)的构图与解释顺序；绘本或旅行插画参考[明信片画稿](../../assets/examples/showcase/singing-postcard/converted/riviera.svg)。观察画面层次、光影和角色比例，而不是复刻旧示例。

第三方原文只保留当前方法用到的章节，完整上游地址与许可见 [美术参考说明](../../assets/style-guides/README.md) 和 [来源清单](../../assets/style-guides/ORIGINS.json)。