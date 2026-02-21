cmake_minimum_required(VERSION 3.30)
project(PotLoungeTweaks LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE source_files "src/*.cpp" "src/*.h")
add_library(PotLoungeTweaks SHARED ${source_files})

include(FetchContent)

FetchContent_Declare(
        minhook
        GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
        GIT_TAG master
)

FetchContent_MakeAvailable(minhook)

FetchContent_Declare(
        libhat
        GIT_REPOSITORY https://github.com/BasedInc/libhat.git
        GIT_TAG master
)

FetchContent_MakeAvailable(libhat)

target_link_libraries(PotLoungeTweaks
        PRIVATE
        minhook
        libhat
)

target_include_directories(PotLoungeTweaks PRIVATE
        src
        include
        include/glm
)

target_compile_definitions(PotLoungeTweaks PRIVATE $<$<CONFIG:Debug>:_DEBUG_>)

set_property(TARGET PotLoungeTweaks PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")