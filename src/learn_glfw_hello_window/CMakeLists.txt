add_executable(hello_window hello_window.cpp)
target_include_directories(hello_window PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
)
target_link_libraries(hello_window
        glfw
        OpenGL::GL
)