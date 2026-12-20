cmake_minimum_required(VERSION 3.25)
project(arcinf CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

add_library(arcinf SHARED
    src/main.cpp
    src/settings.cpp
    src/skill.cpp
    src/video.cpp
    src/autoplay.cpp
    src/security.cpp
    src/audio.cpp
    src/nextstage.cpp
    src/online/core.cpp
    src/online/ui.cpp
    src/online/profile.cpp
    src/online/result.cpp
    src/online/course.cpp
    src/online/world.cpp
    src/online/potential.cpp
    src/online/skill.cpp
)

target_include_directories(arcinf PRIVATE src)

target_link_libraries(arcinf PRIVATE ${CMAKE_DL_LIBS} z)

set(ARCINF_CXX_FLAGS
    -O2
    -fno-ident
    -fno-exceptions
    -fno-rtti
    -fno-unwind-tables
    -fno-asynchronous-unwind-tables
    -ffunction-sections
    -fdata-sections
    -fno-threadsafe-statics
)
set(ARCINF_LINKER_FLAGS
    -Wl,-s
    -Wl,--gc-sections
    -Wl,--exclude-libs,ALL
    -Wl,--build-id=sha1
    -Wl,-z,relro
    -Wl,-z,now
    # 适配 Android 15+ 的 16KB 页设备
    -Wl,-z,max-page-size=16384
    -Wl,-z,common-page-size=16384
)

target_compile_options(arcinf PRIVATE "$<$<CONFIG:Release>:${ARCINF_CXX_FLAGS}>")
target_link_options(arcinf PRIVATE "$<$<CONFIG:Release>:${ARCINF_LINKER_FLAGS}>")

set_target_properties(arcinf PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# cmake --workflow --preset android
