add_executable(simple_shape_viewer
        main.cpp
        shaders.cpp
        viewer.cpp
        transformations.cpp
        shape.cpp
        object.cpp
        object_manager.cpp
)
target_include_directories(simple_shape_viewer PRIVATE
        ${PROJECT_SOURCE_DIR}/external/glad/include
        ${PROJECT_SOURCE_DIR}
)
target_link_libraries(simple_shape_viewer
        glm
        glfw
        OpenGL::GL
)
target_compile_definitions(simple_shape_viewer
        PRIVATE LEARN_GLFW_SHADERS_DIR="${PROJECT_SOURCE_DIR}/src/simple_shape_viewer"
)

