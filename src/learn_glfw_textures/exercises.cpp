// https://learnopengl.com/Getting-started/Textures

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "shaders.h"

#define STB_IMAGE_IMPLEMENTATION
#include <algorithm>


#include "stb_image.h"

#include <iostream>
#include <algorithm>

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}


float mix_weight = 0.0;

void processInput(GLFWwindow *window)
{
    constexpr float inc = 0.01;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    } else if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        mix_weight += inc;
    } else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        mix_weight -= inc;
    }

    mix_weight = std::clamp(mix_weight, 0.0f, 1.0f);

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


    // SHADERS
    const std::filesystem::path shaders_directory(LEARN_GLFW_SHADERS_DIR);
    // const std::filesystem::path vs_path(shaders_directory / "shader.vs");
    // const std::filesystem::path fs_path(shaders_directory / "shader_ex1.fs");
    const auto shader_ex1 = ShaderBuilder(std::filesystem::path(shaders_directory / "shader.vs"), std::filesystem::path(shaders_directory / "shader_ex1.fs"));
    const auto shader_ex2 = ShaderBuilder(std::filesystem::path(shaders_directory / "shader.vs"), std::filesystem::path(shaders_directory / "shader_ex2.fs"));
    const auto shader_ex3 = ShaderBuilder(std::filesystem::path(shaders_directory / "shader.vs"), std::filesystem::path(shaders_directory / "shader.fs"));
    const auto shader_ex4 = ShaderBuilder(std::filesystem::path(shaders_directory / "shader.vs"), std::filesystem::path(shaders_directory / "shader_ex4.fs"));



    // VERTEX DATA
    float vertices[] = {
        // positions          // colors           // texture coords
        0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f, // top right
        0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f, // bottom right
       -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f, // bottom left
       -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f  // top left
   };

    float vertices_ex3[] = {
        // positions          // colors           // texture coords
        0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   0.51f, 0.51f, // top right
        0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   0.49f, 0.51f, // bottom right
       -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.49f, 0.49f, // bottom left
       -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.51f, 0.49f  // top left
   };

    unsigned int indices[] = {
        0, 1, 3, // first triangle
        1, 2, 3  // second triangle
    };


    unsigned int vao_id;
    glGenVertexArrays(1, &vao_id); // create a single vertex buffer
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    //  binding the VAO will capture the subsequent VBO related steps
    glBindVertexArray(vao_id);

    unsigned int vbo_id, ebo_id;
    glGenBuffers(1, &vbo_id); // create a single buffer
    glGenBuffers(1, &ebo_id);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_id);
    // glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    // glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_ex3), vertices_ex3, GL_STATIC_DRAW); // ex 3

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(0));
    glEnableVertexAttribArray(0);

    // colour
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // texture coords
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);


    // TEXTURES
    unsigned int texture1, texture2;
    glGenTextures(1, &texture1);
    glGenTextures(1, &texture2);

    // glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture1);

    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // ex 3



    // load image, create texture and generate mipmaps
    int width, height, nrChannels;
    unsigned char *img0_data = stbi_load("/media/matt/Data/Documents/Robotics/Projects/2026-02_mvg_visualisation/glfw_test/resources/container.jpg", &width, &height, &nrChannels, 0);
    if (img0_data)
    {
        // Once glTexImage2D is called, the currently bound texture object now has the texture image attached to it.
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, img0_data);
        // However, currently it only has the base-level of the texture image loaded and if we want to use mipmaps
        // we have to specify all the different images manually (by continually incrementing the second argument) or,
        // we could call glGenerateMipmap after generating the texture.
        // This will automatically generate all the required mipmaps for the currently bound texture.
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(img0_data);



    // glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture2);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // ex 3

    // load another image
    stbi_set_flip_vertically_on_load(true);
    unsigned char *img1_data = stbi_load("/media/matt/Data/Documents/Robotics/Projects/2026-02_mvg_visualisation/glfw_test/resources/awesomeface.png", &width, &height, &nrChannels, 0);
    if (img1_data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, img1_data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(img1_data);


    // The value of the Sampler uniform is the index of the texture unit you want it to refer to
    // In our case we've specified 2 texture units via
    //  glActiveTexture(GL_TEXTURE0) and glActiveTexture(GL_TEXTURE1);

    // shader_ex1.use(); // Must activate shader program before setting uniforms
    glUniform1i(glGetUniformLocation(shader_ex1.program_id, "texture1"), 0);
    glUniform1i(glGetUniformLocation(shader_ex1.program_id, "texture2"), 1);
    // shader_ex2.use();
    // glUniform1i(glGetUniformLocation(shader_ex2.program_id, "texture1"), 0);
    // glUniform1i(glGetUniformLocation(shader_ex2.program_id, "texture2"), 1);
    // shader_ex3.use();
    // glUniform1i(glGetUniformLocation(shader_ex3.program_id, "texture1"), 0);
    // glUniform1i(glGetUniformLocation(shader_ex3.program_id, "texture2"), 1);
    shader_ex4.use();
    glUniform1i(glGetUniformLocation(shader_ex4.program_id, "texture1"), 0);
    glUniform1i(glGetUniformLocation(shader_ex4.program_id, "texture2"), 1);


    while(!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);

        // rendering commands here
        // ...

        // check and call events and swap the buffers
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // And here we associate the texture we set up earlier with the texture unit that we specified to use
        //  in the shader via the Sampler2D uniform
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);

        shader_ex4.setUniform("mix_weight", mix_weight);

        glBindVertexArray(vao_id);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &vao_id);
    glDeleteBuffers(1, &vbo_id);
    glDeleteBuffers(1, &ebo_id);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}