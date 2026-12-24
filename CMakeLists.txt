cmake_minimum_required(VERSION 3.16)
project(OCRDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Core QUIET)
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Core REQUIRED)
    set(QT_CORE_TARGET Qt5::Core)
else()
    set(QT_CORE_TARGET Qt6::Core)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(TESSERACT REQUIRED tesseract)
pkg_check_modules(LEPTONICA REQUIRED lept)

add_executable(OCRDemo
    main.cpp
)

target_include_directories(OCRDemo PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${TESSERACT_INCLUDE_DIRS}
    ${LEPTONICA_INCLUDE_DIRS}
)

target_link_directories(OCRDemo PRIVATE
    ${TESSERACT_LIBRARY_DIRS}
    ${LEPTONICA_LIBRARY_DIRS}
)

target_link_libraries(OCRDemo PRIVATE
    ${QT_CORE_TARGET}
    ${TESSERACT_LIBRARIES}
    ${LEPTONICA_LIBRARIES}
)