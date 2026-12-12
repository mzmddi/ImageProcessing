cmake_minimum_required(VERSION 3.15)
project(imgproc CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EXTERNAL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external")
set(STB_IMAGE_H "${EXTERNAL_DIR}/stb_image.h")
set(STB_IMAGE_WRITE_H "${EXTERNAL_DIR}/stb_image_write.h")

if(NOT EXISTS "${EXTERNAL_DIR}")
    file(MAKE_DIRECTORY "${EXTERNAL_DIR}")
endif()

if(NOT EXISTS "${STB_IMAGE_H}")
    message(STATUS "stb_imgage is not found, so CMakeLists.txt will fetch it.")
    file(DOWNLOAD
        "https://raw.githubusercontent.com/nothings/stb/master/stb_image.h"
        "${STB_IMAGE_H}"
        STATUS DOWNLOAD_STATUS
        TLS_VERIFY ON
    )
    list(GET DOWNLOAD_STATUS 0 STATUS_CODE)
    list(GET DOWNLOAD_STATUS 1 STATUS_MSG)
    if(NOT STATUS_CODE EQUAL 0)
        file(REMOVE "${STB_IMAGE_H}")
        message(FATAL_ERROR "Failed to download: ${STATUS_MSG}")
    endif()
endif()

if(NOT EXISTS "${STB_IMAGE_WRITE_H}")
    message(STATUS "stb_imgage_write is not found, so CMakeLists.txt will fetch it.")
    file(DOWNLOAD
        "https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h"
        "${STB_IMAGE_WRITE_H}"
        STATUS DOWNLOAD_STATUS
        TLS_VERIFY ON
    )
    list(GET DOWNLOAD_STATUS 0 STATUS_CODE)
    list(GET DOWNLOAD_STATUS 1 STATUS_MSG)
    if(NOT STATUS_CODE EQUAL 0)
        file(REMOVE "${STB_IMAGE_WRITE_H}")
        message(FATAL_ERROR "Failed to download: ${STATUS_MSG}")
    endif()
endif()

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(imgproc main.cpp ${SOURCES})

target_include_directories(imgproc PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/includes"
    "${EXTERNAL_DIR}"
)