cmake_minimum_required(VERSION 3.23.0)
project(cae VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 23)

if (APPLE)
    add_compile_options(-gdwarf-4)
endif ()

set(PROFILE FALSE)
if (PROFILE)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O0")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0")
    if (APPLE)
        if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
            set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mno-omit-leaf-frame-pointer")
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mno-omit-leaf-frame-pointer")
        else ()
            set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fno-omit-frame-pointer")
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-omit-frame-pointer")
        endif ()
    endif ()
endif ()

find_package(OpenGL REQUIRED)
find_package(OpenCL REQUIRED)

find_package(SDL2 REQUIRED)
if (SDL2_FOUND)
    include_directories(${SDL2_INCLUDE_DIR})
endif ()

set(LIBS_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/libs)
set(GLAD
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/glad/glad.c
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/glad/glad.h)
set(STB_IMAGE
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/image/stb_image.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/image/stb_image.h)

file(GLOB_RECURSE IMGUI "libs/imgui/*")
file(GLOB_RECURSE SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*)

set(COMPILATION_UNIT
        src/main.cpp
        ${SOURCES}
        ${GLAD}
        ${STB_IMAGE}
        ${IMGUI}
        )

add_executable(${PROJECT_NAME} ${COMPILATION_UNIT})

target_include_directories(${PROJECT_NAME} PUBLIC
        ${LIBS_INCLUDE_DIRS}
        ${GLM_INCLUDE_DIRS}
        )

target_link_libraries(${PROJECT_NAME} OpenGL::GL OpenCL::OpenCL ${SDL2_LIBRARIES})
