# The speech test of the big puck: a program of its own, with the recognizer in components/tinyasr (GPL-3.0). README.md says why it stands apart and how it gets there.
cmake_minimum_required(VERSION 3.16)
set(EXTRA_COMPONENT_DIRS ../components/lvgl)
set(COMPONENTS main)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
get_filename_component(FOLDER ${CMAKE_CURRENT_LIST_DIR}/.. ABSOLUTE)
idf_build_set_property(COMPILE_OPTIONS "-ffile-prefix-map=${FOLDER}=/PUCK" APPEND)   # the same file wherever it is built
idf_build_set_property(COMPILE_OPTIONS "-DLV_ASSERT_HANDLER=if((abort(),0)){}" APPEND)
set(PROJECT_VER "1")
project(jonemo-speech)
