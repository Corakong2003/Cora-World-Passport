# Cora’s World · Kora 圣诞通行证

基于 [FoloToy AI Passport](https://gitee.com/FoloToy/ai-passport) 的个人硬件项目，运行于 ESP32-C3，使用 240 × 320 竖屏和三个按键。

本分支保存已烧录的**奶油圣诞 07**。原来的[音量控制 06](https://github.com/Corakong2003/Cora-World-Passport/tree/60daba4c9934b1c9b253b5d78fee836fceea1f91)仍可独立使用。

- 界面采用奶油冰蓝方案 05，包括礼盒封面、圣诞信、工作小屋、沙发游戏和正面睡姿。
- 封面使用《云朵跳跳》圣诞版 B，睡觉使用《晚安小星星》冬夜版 B。其余音效和音量控制沿用上一版。
- 喂食保留设备当前的小饼干画面。后续放大饼干的预览未纳入本分支。

从 06 分段升级时，核对分区表后同时更新应用（`0x10000`）和音频库（`0x500000`），保留音量及静音设置。回到 06 时也要恢复匹配的音频库。

| 操作 | 功能 |
| --- | --- |
| 上下键、确定 | 选择、翻页或互动 |
| 长按确定一秒 | 返回或关闭音量浮窗 |
| 长按下键一秒 | 打开音量浮窗，上下调节，确定静音或恢复 |
| 封面长按上键一秒 | 校准北京时间 |

## 构建

使用 ESP-IDF 5.5.3，在仓库根目录运行 `./tools/validate.sh`。构建所需的画面、音效和音量浮窗资源已包含在项目中。完整镜像输出到 `build/FoloToy-AI-Passport-full.bin`。

整包从 `0x0` 写入，会覆盖镜像范围内的设置和用户数据。升级前请阅读[使用与分区说明](assets/world/README.zh_CN.md)。

- [English guide](assets/world/README.md)
- [原项目文档](docs/README.zh_CN.md)
- [悠哉手写字体许可](assets/world/Yozai-OFL.txt)

本仓库包含个人介绍、二维码和 Kora 角色画面。请勿未经许可公开分发个人素材或包含这些素材的固件。
