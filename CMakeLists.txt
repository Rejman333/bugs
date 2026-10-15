cmake_minimum_required(VERSION 3.31)
project(bugs C)

set(CMAKE_C_STANDARD 11)


include(FetchContent)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_BRANCH master
)

FetchContent_MakeAvailable(raylib)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)


add_executable(bugs ${SOURCES})

target_link_libraries(${PROJECT_NAME} raylib)

target_include_directories(bugs PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

