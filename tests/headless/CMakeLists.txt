cmake_minimum_required(VERSION 3.16)
project(assignment01_headless C)
enable_testing()

get_filename_component(PROJECT_ROOT "../.." ABSOLUTE)
set(LVGL_DIR "${PROJECT_ROOT}/managed_components/lvgl__lvgl")
if(NOT EXISTS "${LVGL_DIR}/lvgl.h")
    message(FATAL_ERROR "Run idf.py build first to download LVGL 8.4")
endif()

file(GLOB_RECURSE LVGL_SOURCES "${LVGL_DIR}/src/*.c")
add_executable(assignment01_headless
    test_ui.c
    ${LVGL_SOURCES}
    ${PROJECT_ROOT}/components/lvgl_ui/lvgl_ui.c
    ${PROJECT_ROOT}/components/lvgl_ui/screens/screens.c
    ${PROJECT_ROOT}/components/lvgl_ui/screens/screens_timeout.c
    ${PROJECT_ROOT}/components/lvgl_ui/screens/scr_splash.c
    ${PROJECT_ROOT}/components/lvgl_ui/screens/scr_home.c)
target_compile_definitions(assignment01_headless PRIVATE LV_CONF_INCLUDE_SIMPLE)
target_include_directories(assignment01_headless PRIVATE
    stubs . ${LVGL_DIR}
    ${PROJECT_ROOT}/components/lvgl_ui
    ${PROJECT_ROOT}/components/lvgl_ui/screens)
target_link_libraries(assignment01_headless PRIVATE m)
add_test(NAME assignment01_ui COMMAND assignment01_headless)
