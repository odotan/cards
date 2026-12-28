# The updater of the small Jonemo: a second, smaller program beside the main one, the only one of the two with Wi-Fi in it. It is built from the same files (main/, core/, components/);
# what differs is asked with UPDATER. README.md says how the two work together.
cmake_minimum_required(VERSION 3.16)
set(EXTRA_COMPONENT_DIRS ../core ../components)
file(STRINGS ../main/version.h _v REGEX "PUCK_VERSION")
string(REGEX MATCH "[0-9]+\\.[0-9]+\\.[0-9]+(-[0-9]+)?" PROJECT_VER "${_v}")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/../main/version.h)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
idf_build_set_property(COMPILE_OPTIONS "-DLV_ASSERT_HANDLER=if((abort(),0)){}" APPEND)
idf_build_set_property(COMPILE_OPTIONS "-DUPDATER=1" APPEND)
project(jonemo-updater)
