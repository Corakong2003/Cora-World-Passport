# main.c and demo sources remain the upstream hardware examples for regression tests.
idf_component_register(SRCS "passport.c" "world.c" "sound.c" "cues.c" INCLUDE_DIRS "."
    REQUIRES nvs_flash bsp esp_partition esp_rom esp_timer esp_driver_usb_serial_jtag EMBED_FILES "screens.bin" "volume.bin")
