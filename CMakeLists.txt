set(CMAKE_VERBOSE_MAKEFILE ON)
cmake_minimum_required(VERSION 3.6)

# the project name is MyGame, rename as needed
project(MyGame C CXX)

set(CMAKE_CXX_STANDARD 11)

if(WIN32)
    list(APPEND CMAKE_PREFIX_PATH
            "${CMAKE_SOURCE_DIR}/libs/SDL3"
            "${CMAKE_SOURCE_DIR}/libs/SDL3_image"
            "${CMAKE_SOURCE_DIR}/libs/SDL3_mixer"
            "${CMAKE_SOURCE_DIR}/libs/SDL3_ttf")

    find_package(SDL3 REQUIRED CONFIG)
    find_package(SDL3_image REQUIRED CONFIG)
    find_package(SDL3_mixer REQUIRED CONFIG)
    find_package(SDL3_ttf REQUIRED CONFIG)
else()
    find_package(SDL3 REQUIRED CONFIG)
    find_package(SDL3_image REQUIRED CONFIG)
    find_package(SDL3_mixer REQUIRED CONFIG)
    # find_package(SDL3_ttf REQUIRED CONFIG)
endif()

# load user source and header files
file(GLOB_RECURSE SOURCE_FILES "src/*.h" "src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME}
        $<TARGET_NAME_IF_EXISTS:SDL3::SDL3main>
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_mixer::SDL3_mixer
        SDL3_ttf::SDL3_ttf)

# Copy /res next to the built .exe (works for Debug, Release, and VS Debugger)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/res"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/res"
)

# Copy SDL3 DLLs next to the built .exe on Windows
if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/libs/SDL3/lib/x64/SDL3.dll"
            "${CMAKE_SOURCE_DIR}/libs/SDL3_image/lib/x64/SDL3_image.dll"
            "${CMAKE_SOURCE_DIR}/libs/SDL3_mixer/lib/x64/SDL3_mixer.dll"
            "${CMAKE_SOURCE_DIR}/libs/SDL3_ttf/lib/x64/SDL3_ttf.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )
endif()

# Change VS startup project to MyGame
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT MyGame)
