# Puck firmware: the offline signer for the Phrase to seed wallet, on a round ESP32-S3 board.
cmake_minimum_required(VERSION 3.16)
set(EXTRA_COMPONENT_DIRS core)
# The version shown in the image's app description comes from main/version.h
file(STRINGS main/version.h _v REGEX "PUCK_VERSION")
string(REGEX MATCH "[0-9]+\\.[0-9]+\\.[0-9]+(-[0-9]+)?" PROJECT_VER "${_v}")
# re-read it whenever version.h changes, or a quick rebuild keeps the old number (it stuck at 0.0.7 before v0.0.12)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/main/version.h)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# LVGL stops for ever when one of its checks fails, unless told otherwise: start again instead, and say so in About (crash.c)
idf_build_set_property(COMPILE_OPTIONS "-DLV_ASSERT_HANDLER=if((abort(),0)){}" APPEND)
project(puck)
