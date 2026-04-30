cmake_minimum_required(VERSION 3.27)

project(GlitchInReality)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_OBJCXX_STANDARD 17)

include_directories(include)

# Grab all .cpp files in src/
file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(GlitchInReality MACOSX_BUNDLE
        main.mm
        ${SOURCES}
)

target_link_libraries(GlitchInReality
        "-framework Cocoa"
)