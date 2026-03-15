add_executable(frames
        main.cpp
        shaders.cpp)
target_include_directories(frames PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
        ${PROJECT_SOURCE_DIR}
)
target_link_libraries(frames
        glm
        glfw
        OpenGL::GL
)
target_compile_definitions(frames
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_coordinate_systems"
)

