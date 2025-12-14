cmake_minimum_required(VERSION 3.14)
project(FFmpeg)


find_package(PkgConfig REQUIRED)
pkg_check_modules(AVCODEC     REQUIRED IMPORTED_TARGET libavcodec)
pkg_check_modules(AVFORMAT    REQUIRED IMPORTED_TARGET libavformat)
pkg_check_modules(AVFILTER    IMPORTED_TARGET libavfilter)  # change
pkg_check_modules(AVDEVICE    IMPORTED_TARGET libavdevice)  # change
pkg_check_modules(AVUTIL      REQUIRED IMPORTED_TARGET libavutil)
pkg_check_modules(SWRESAMPLE  IMPORTED_TARGET libswresample)  # change
pkg_check_modules(SWSCALE     REQUIRED IMPORTED_TARGET libswscale)

add_library(FFmpeg INTERFACE IMPORTED GLOBAL)
target_link_libraries(FFmpeg INTERFACE
    PkgConfig::AVCODEC
    PkgConfig::AVFORMAT
    $<$<TARGET_EXISTS:PkgConfig::AVFILTER>:PkgConfig::AVFILTER>
    $<$<TARGET_EXISTS:PkgConfig::AVDEVICE>:PkgConfig::AVDEVICE>
    PkgConfig::AVUTIL
    $<$<TARGET_EXISTS:PkgConfig::SWRESAMPLE>:PkgConfig::SWRESAMPLE>
    PkgConfig::SWSCALE
)