# Cora’s World · Kora 圣诞通行证

基于 [FoloToy AI Passport](https://gitee.com/FoloToy/ai-passport) 的个人硬件项目，运行于 ESP32-C3，使用 240 × 320 竖屏和三个按键。

当前版本为音量控制 06，沿用精选 05 音效。水蓝色封面连接圣诞信和 Kora 的小屋。Kora 按北京时间工作、玩游戏和睡觉。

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
