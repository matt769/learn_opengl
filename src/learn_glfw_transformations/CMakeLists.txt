add_executable(transformations
        main.cpp
        shaders.cpp)
target_include_directories(transformations PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
        ${PROJECT_SOURCE_DIR}
)
target_link_libraries(transformations
        glm
        glfw
        OpenGL::GL
)
target_compile_definitions(transformations
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_transformations"
)

