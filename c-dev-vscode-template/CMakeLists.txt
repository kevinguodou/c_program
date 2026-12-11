cmake_minimum_required(VERSION 3.20)

project(c_dev_template VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(c_app
    src/main.c
    src/greeting.c
)

target_include_directories(c_app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(c_app PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
        -Wstrict-prototypes
    )
endif()

add_executable(audio_tool src/audio_tool.c)
target_include_directories(audio_tool PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(APPLE)
    find_library(COREAUDIO_LIB CoreAudio)
    find_library(COREFOUNDATION_LIB CoreFoundation)
    find_library(AUDIOTOOLBOX_LIB AudioToolbox)
    find_library(AUDIOUNIT_LIB AudioUnit)
    target_link_libraries(audio_tool PRIVATE ${COREAUDIO_LIB} ${COREFOUNDATION_LIB} ${AUDIOTOOLBOX_LIB} ${AUDIOUNIT_LIB})
endif()

add_executable(mac_say src/mac_say.c)
