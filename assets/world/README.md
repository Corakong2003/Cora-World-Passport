[简体中文](README.zh_CN.md)

# Cora’s World

The application entry is main/passport.c. The upstream demo remains available for regression tests but is excluded from the app. Use ESP-IDF 5.5.3 and tools/validate.sh. Keep the original artwork local. Packed runtime assets are included in this private repository.

Up/down selects. OK opens, advances or acts. Hold OK for one second to return. Hold Up on the cover to adjust Beijing time. After power loss, entering the pet without a clock opens the time editor. Alternatively run python tools/sync_world.py PORT with pyserial. There is no network sync. Work starts at 09:00, play at 18:00 and rest at 22:00.

The checked-in screens.bin and screens.h are build inputs. To refresh them, run node tools/render_world.cjs HTML FRAMES with Playwright and Chrome against the approved offline preview, then python tools/pack_world.py FRAMES main with Pillow and NumPy. Yozai text is rendered into the images. Keep line decoding enabled to limit RAM. tests/test_world_pixels.c can be linked with a matching 16-bit host LVGL and run with main/screens.bin.

This board uses a 3 MiB factory slot. Verify its partition table before updating the application at 0x10000. The merged 0x0 image can overwrite settings in the gaps. Do not flash an earlier large template build.

## Volume controls

Hold Down for one second on any page. Up and Down change volume in 10% steps. OK toggles mute. Hold OK or wait three seconds to dismiss. The initial level is 70%. NVS retains the level and mute state. A corner icon indicates mute.

## Build and upgrade

Activate ESP-IDF 5.5.3 and run `./tools/validate.sh` from the repository root. The merged image at `build/FoloToy-AI-Passport-full.bin` targets the 8 MB ESP32-C3 at offset 0x0. Back up settings and data before writing the full image. Only update the app alone at 0x10000 when both the partition table and the sound bank at 0x500000 already match.

Normal builds use packed assets. Winter 07 replaces the cover and sleep music. When upgrading from or restoring version 06, update both the application and its matching sound bank. Use the two B recordings as `A.wav` and `night.wav` for Winter 07. To regenerate the mono 24 kHz IMA ADPCM bank, run `python tools/pack_sound.py WAV_DIRECTORY` with Python 3.12. Regenerate volume overlays with Pillow and `python tools/volume_art.py Yozai-Medium.ttf`.

Cookie audio adapted from [Eating.mp3 by 150112](https://freesound.org/people/150112/sounds/400925/) under CC0. See [Yozai-OFL.txt](Yozai-OFL.txt) for the font license. Check permissions before sharing images containing the personal profile, QR code or Kora artwork.
