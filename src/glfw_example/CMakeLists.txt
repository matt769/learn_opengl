add_executable(glfw_example glfw_example.cpp)
target_include_directories(glfw_example PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
)
# note glad (that I have generated) is header only
target_link_libraries(glfw_example
        glfw
        OpenGL::GL
)