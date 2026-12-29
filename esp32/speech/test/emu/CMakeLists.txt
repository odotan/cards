# The recognizer of the speech test on an emulated chip (Espressif's QEMU): hear.c as it is, with recordings from the flash in place of the microphone. run.sh builds and runs it
cmake_minimum_required(VERSION 3.16)
set(EXTRA_COMPONENT_DIRS ../../components/tinyasr)
set(COMPONENTS main)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
if(DEFINED ENV{PLAIN})                                      # the same without the chip's vector instructions
    idf_build_set_property(COMPILE_OPTIONS "-DTASR_NO_SIMD" APPEND)
endif()
project(jonemo-speech-emu)
