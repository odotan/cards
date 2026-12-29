# The way to the speech test and back, on an emulated chip with Jonemo's own bootloader settings: one small program that lies in both slots and does what each of the two does there
cmake_minimum_required(VERSION 3.16)
set(COMPONENTS main)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(way)
