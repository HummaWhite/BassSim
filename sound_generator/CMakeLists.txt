cmake_minimum_required(VERSION 3.22)

project(sound_generator VERSION 0.1.0 LANGUAGES C CXX)

include(FetchContent)

# Keep the dependency reproducible instead of following miniaudio's master branch.
FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG        0.11.25
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(miniaudio)

add_executable(sound_generator main.cpp)

target_compile_features(sound_generator PRIVATE cxx_std_20)
target_link_libraries(sound_generator PRIVATE miniaudio)

if(MSVC)
    target_compile_options(sound_generator PRIVATE /W4 /permissive-)
else()
    target_compile_options(sound_generator PRIVATE -Wall -Wextra -Wpedantic)
endif()

