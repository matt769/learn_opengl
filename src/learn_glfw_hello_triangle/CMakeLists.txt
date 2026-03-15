add_executable(hello_triangle hello_triangle.cpp)
target_include_directories(hello_triangle PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
)
target_link_libraries(hello_triangle
        glfw
        OpenGL::GL
)

add_executable(hello_triangle2 hello_triangle2.cpp)
target_include_directories(hello_triangle2 PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
)
target_link_libraries(hello_triangle2
        glfw
        OpenGL::GL
)


add_executable(hello_triangle_exs hello_triangle_exs.cpp)
target_include_directories(hello_triangle_exs PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
)

target_link_libraries(hello_triangle_exs
        glfw
        OpenGL::GL
)
