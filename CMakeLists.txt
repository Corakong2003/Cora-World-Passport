cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(FoloToy-AI-Passport)

configure_file(main/sound.bin "${CMAKE_BINARY_DIR}/sound.bin" COPYONLY)
esptool_py_flash_to_partition(flash music "${CMAKE_BINARY_DIR}/sound.bin")
