add_executable(camera
        main.cpp
        shaders.cpp)
target_include_directories(camera PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
        ${PROJECT_SOURCE_DIR}
)
target_link_libraries(camera
        glm
        glfw
        OpenGL::GL
)
target_compile_definitions(camera
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/learn_glfw_camera"
)

