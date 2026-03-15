cmake_minimum_required(VERSION 4.1)
project(glfw_test)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        7b6aead9fb88b3623e3b3725ebb42670cbe4c579 # 3.4
)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm
        GIT_TAG        8d1fd52e5ab5590e2c81768ace50c72bae28f2ed # 1.03
)

FetchContent_Declare(
        eigen
        GIT_REPOSITORY https://github.com/eigen-mirror/eigen
        GIT_TAG        d71c30c47858effcbd39967097a2d99ee48db464 # 3.4.1
)

# will end up in ${CMAKE_BUILD_DIR}/_deps/glm-src
FetchContent_MakeAvailable(glm)
# will end up in ${CMAKE_BUILD_DIR}/_deps/glfw-src
FetchContent_MakeAvailable(glfw)

FetchContent_MakeAvailable(eigen)

find_package(OpenGL 3.3 REQUIRED)

add_subdirectory(src/glfw_example)
add_subdirectory(src/learn_glfw_hello_window)
add_subdirectory(src/learn_glfw_hello_triangle)
add_subdirectory(src/learn_glfw_shaders)
add_subdirectory(src/learn_glfw_textures)
add_subdirectory(src/learn_glfw_transformations)
add_subdirectory(src/learn_glfw_coordinate_systems)
add_subdirectory(src/learn_glfw_camera)
add_subdirectory(src/learn_glfw_lighting)
add_subdirectory(src/simple_shape_viewer)

