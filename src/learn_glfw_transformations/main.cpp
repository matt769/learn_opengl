// https://learnopengl.com/Getting-started/Shaders

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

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



// TODO maybe some class to manage the vertex data?
//  would need to know the vertex data format



int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "LearnOpenGL", nullptr, nullptr);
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


    // Shape 1
    constexpr float vertices[] = {
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
         0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f
    };
    unsigned int indices[] = {
        0, 1, 2,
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

    unsigned int ebo_id;
    glGenBuffers(1, &ebo_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


    // Shape 1
    constexpr float vertices2[] = {
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
         0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f
    };
    unsigned int indices2[] = {
        0, 1, 2,
    };


    // NOTE instead of having separate vertex information for this second object
    //  we could instead set shader values for the first object and draw it (glDraw...),
    //  and then change shader values and draw again for the second instance

    unsigned int vao_id2;
    glGenVertexArrays(1, &vao_id2); // create a single vertex buffer
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    //  binding the VAO will capture the subsequent VBO related steps
    glBindVertexArray(vao_id2);

    unsigned int vbo_id2;
    glGenBuffers(1, &vbo_id2); // create a single buffer

    glBindBuffer(GL_ARRAY_BUFFER, vbo_id2);
    // GL_STATIC_DRAW: the data is set only once and used many times.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);

    // first param 'index': index of vertex param from vertex shader that we're referring to i.e.
    //  the one with "layout (location = **0**)"
    // vbo_id still bound to GL_ARRAY_BUFFER, so that's the data the next line will refer to
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(0));
    // And we have to enable it
    glEnableVertexAttribArray(0);

    // and for the colour data
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    unsigned int ebo_id2;
    glGenBuffers(1, &ebo_id2);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_id2);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices2), indices2, GL_STATIC_DRAW);


    // can unbind vbo now if we want - when we want to 'use' it we can do so by binding vao
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    const std::filesystem::path shaders_directory(LEARN_GLFW_SHADERS_DIR);

    const std::filesystem::path vs_path(shaders_directory / "shader.vs");
    const std::filesystem::path fs_path(shaders_directory / "shader.fs");
    const auto shader = ShaderBuilder(vs_path, fs_path);
    const auto shader2 = ShaderBuilder(vs_path, fs_path);

    while(!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);

        // rendering commands here
        // ...

        // check and call events and swap the buffers
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        const auto t = glfwGetTime();
        shader.use();
        auto tf = glm::mat4(1.0f);

        // These GLM operations are right apply e.g. C = glm:op(A, B) = A * B
        tf = glm::translate(tf, glm::vec3(0.4f, -0.4f, 0.0f));
        // it is just coincidence that the rotation happens at a suitable speed by feeding the time directly in as radians
        tf = glm::rotate(tf, (float)t, glm::vec3(0.0f, 0.0f, 1.0f));
        shader.setUniform("tf", tf);
        glBindVertexArray(vao_id);
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        shader2.use();
        auto tf2 = glm::mat4(1.0f);
        tf2 = glm::translate(tf2, glm::vec3(-0.4f, 0.4f, 0.0f));
        // it is just coincidence that the rotation happens at a suitable speed by feeding the time directly in as radians
        // tf2 = glm::rotate(tf2, (float)-t, glm::vec3(0.0f, 0.0f, 1.0f));
        tf2 = glm::scale(tf2, glm::vec3(std::sin(t), std::sin(t+0.3), std::sin(t+0.6)));
        shader.setUniform("tf", tf2);
        glBindVertexArray(vao_id2);
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);



        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}