# Audio2SVG · 转换已有录音

保留用户提供的声音内容。对录音、歌曲和环境声使用同一流程。仅需复核或导出已封装的声音 SVG 时直接用 `decode`。

```sh
node "$OMNI" audio2svg input.wav -o recording.svg
node "$OMNI" decode recording.svg
node "$OMNI" decode recording.svg -o recovered.wav
```

## 输入与限制

- 在本地将原音频混为单声道、重采样、加窗分析、搜索每帧增益并量化。单段最多 90 秒、144 MiB。PCM 8/16/24/32 位与 float32 WAV 直接读。MP3、M4A、FLAC、Ogg 等压缩格式用本机 FFmpeg。
- 转换无需字典或转写。输出是可单独播放的音频 SVG，不含场景字位。需要音画逐字同步时保留带标记的场景源稿。
- 超过上限要和用户明确分段，不能静默截断。仅导入字典的 Audio-CMN 样本时加 `--source real59` 保留其署名。
- 保留原件，说明 Q9 有损，频率上限随 16 kHz 采样率降到 8 kHz。不要把编码误差称作语音生成质量。

## 检查结果

对照原始时长和通道，检查 `samples / rate`、峰值及静音状态，必要时试听解码结果。声音播放器不能直接作为场景中的音轨。检查编码数据或变声时再读[音频格式](../shared/audio-svg.md)。
