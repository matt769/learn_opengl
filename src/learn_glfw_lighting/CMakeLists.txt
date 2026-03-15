add_executable(lighting
        main.cpp
)
target_include_directories(lighting PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
        ${PROJECT_SOURCE_DIR}
)
target_link_libraries(lighting
        glm
        glfw
        OpenGL::GL
)
target_compile_definitions(lighting
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_lighting"
)

