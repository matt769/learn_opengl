add_executable(textures
        main.cpp
        shaders.cpp)
target_include_directories(textures PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
        ${PROJECT_SOURCE_DIR}
)
target_link_libraries(textures
        glfw
        OpenGL::GL
)
target_compile_definitions(textures
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_textures"
)

add_executable(texture_exercises
        exercises.cpp
        shaders.cpp)
target_include_directories(texture_exercises PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
        ${PROJECT_SOURCE_DIR}
)
target_link_libraries(texture_exercises
        glfw
        OpenGL::GL
)
target_compile_definitions(texture_exercises
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_textures"
)
