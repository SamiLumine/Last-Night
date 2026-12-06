cmake_minimum_required(VERSION 3.16)
project(LastNight CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE include)

# The red moon as the executable icon
if(WIN32)
    enable_language(RC)
    target_sources(${PROJECT_NAME} PRIVATE res/icon.rc)
endif()

# vcpkg / Linux / Windows (install propre)
find_package(raylib CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Copy assets directory to debug directory after build to ensure assets are available when running the executable
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)