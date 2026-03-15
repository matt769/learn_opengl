// https://learnopengl.com/Getting-started/Shaders


// 1. Adjust the vertex shader so that the triangle is upside down: solution.
// 2. Specify a horizontal offset via a uniform and move the triangle to the right side of the screen in the vertex shader using this offset value: solution.
// 3. Output the vertex position to the fragment shader using the out keyword and set the fragment's color equal to this vertex position (see how even the vertex position values are interpolated across the triangle). Once you managed to do this; try to answer the following question: why is the bottom-left side of our triangle black?: solution.



#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "shaders.h"

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // initialize GLAD before we call any OpenGL function
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }


    glfwSwapInterval(1);

    glViewport(0, 0, 800, 600);
    // register the callback functions after we've created the window and before the render loop is initiated.
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


    // constexpr float vertices[] = {
    //     -0.2f, -0.5f, 0.0f,
    //      0.5f, -0.5f, 0.0f,
    //      0.0f,  0.5f, 0.0f
    // };

    // With colour
    constexpr float vertices[] = {
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
         0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f
    };


    unsigned int vao_id;
    glGenVertexArrays(1, &vao_id); // create a single vertex buffer
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    //  binding the VAO will capture the subsequent VBO related steps
    glBindVertexArray(vao_id);

    unsigned int vbo_id;
    glGenBuffers(1, &vbo_id); // create a single buffer

    glBindBuffer(GL_ARRAY_BUFFER, vbo_id);
    // GL_STATIC_DRAW: the data is set only once and used many times.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // first param 'index': index of vertex param from vertex shader that we're referring to i.e.
    //  the one with "layout (location = **0**)"
    // vbo_id still bound to GL_ARRAY_BUFFER, so that's the data the next line will refer to
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(0));
    // And we have to enable it
    glEnableVertexAttribArray(0);

    // and for the colour data
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);


    // can unbind vbo now if we want - when we want to 'use' it we can do so by binding vao
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    const std::filesystem::path shaders_directory(LEARN_GLFW_SHADERS_DIR);

    // const std::filesystem::path vs_path(shaders_directory / "shader_upside_down.vs");
    // const std::filesystem::path fs_path(shaders_directory / "shader.fs");
    const auto shader_upside_down = ShaderBuilder(std::filesystem::path(shaders_directory / "shader_upside_down.vs"), std::filesystem::path(shaders_directory / "shader.fs"))   ;

    const auto shader_h_offset = ShaderBuilder(std::filesystem::path(shaders_directory / "shader_h_offset.vs"), std::filesystem::path(shaders_directory / "shader.fs"))   ;

    const auto shader_ex3 = ShaderBuilder(std::filesystem::path(shaders_directory / "shader_ex3.vs"), std::filesystem::path(shaders_directory / "shader_ex3.fs"))   ;




    while(!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);

        // rendering commands here
        // ...

        // check and call events and swap the buffers
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);


        // Ex. 1
        // shader_upside_down.use();

        // Ex. 2
        shader_h_offset.use();
        shader_h_offset.setUniform("h_offset", 0.5);

        // Ex. 3
        shader_ex3.use();

        glBindVertexArray(vao_id);
        // glBindBuffer(GL_ARRAY_BUFFER, vbo_id); // this is covered by glBindVertexArray(vao_id);
        glDrawArrays(GL_TRIANGLES, 0, 3);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}