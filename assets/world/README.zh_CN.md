[English](README.md)

# Cora 的世界

应用入口为 main/passport.c，原示例只保留用于回归测试。使用 ESP-IDF 5.5.3 运行 tools/validate.sh。个人原始设计素材保留在本地，本私有仓库包含运行所需的打包资源。

上下选择，确定进入、翻页或互动，长按确定一秒返回。封面长按上键校准北京时间。断电丢失时间后，首次进入小游戏会提示校时。也可用装有 pyserial 的 Python 运行 tools/sync_world.py 串口名。设备不联网校时。每天 9 点工作，18 点玩游戏，22 点睡觉。

构建直接使用 screens.bin 与 screens.h。更新画面时，用 Playwright 和 Chrome 执行 node tools/render_world.cjs 审核版HTML 帧目录，再用 Pillow 和 NumPy 执行 python tools/pack_world.py 帧目录 main。悠哉文字已渲染到素材中，保持逐行解码以节约内存。tests/test_world_pixels.c 可链接匹配的 16 位主机 LVGL，并传入 main/screens.bin 做像素检查。

本机应用分区为 3 MiB，核对分区表后从 0x10000 更新应用。0x0 合并镜像可能覆盖设置区。不要使用早期大分区模板构建。

## 音量控制

任意页面长按下键一秒打开浮窗。上下键每次调整 10%，确定键切换静音。长按确定或等待三秒关闭。首次音量为 70%。静音和音量保存在 NVS，静音时右上角显示标识。没有双击操作。

## 构建和升级

在项目根目录激活 ESP-IDF 5.5.3 环境后执行 `./tools/validate.sh`。合并镜像为 `build/FoloToy-AI-Passport-full.bin`，适用于 8 MB ESP32-C3，从 0x0 写入。整包会覆盖镜像范围内的设置和数据，请先备份。仅当分区表和音频库均匹配时，才可只更新 0x10000 的应用。音频库位于 0x500000，旧版缺少该分区。

奶油圣诞 07 在精选 05 基础上更换封面和睡觉音乐。音频库采用 24 kHz 单声道 IMA ADPCM。重新制作音频库时，将两首 B 版分别命名为 `A.wav` 和 `night.wav`，再使用 Python 3.12 执行 `python tools/pack_sound.py WAV目录`。音量浮窗使用 Pillow 和悠哉手写中等字重生成，运行 `python tools/volume_art.py Yozai-Medium.ttf`。常规构建直接使用已打包资源，无需原始设计文件。

饼干声剪自 150112 的 [Eating.mp3](https://freesound.org/people/150112/sounds/400925/)（CC0）。字体许可见 [Yozai-OFL.txt](Yozai-OFL.txt)。画面含个人介绍、二维码和 Kora 角色素材，分享镜像前请检查授权。
