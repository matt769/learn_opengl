add_executable(shaders
        main.cpp
        shaders.cpp)
target_include_directories(shaders PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
)
target_link_libraries(shaders
        glfw
        OpenGL::GL
)
target_compile_definitions(shaders
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_shaders"
)

add_executable(shader_exercises
        exercises.cpp
        shaders.cpp)
target_include_directories(shader_exercises PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
)
target_link_libraries(shader_exercises
        glfw
        OpenGL::GL
)
target_compile_definitions(shader_exercises
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_shaders"
)
