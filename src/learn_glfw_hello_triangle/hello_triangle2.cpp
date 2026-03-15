// https://learnopengl.com/Getting-started/Hello-Triangle

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
// This openGL header is ONLY included so that the IDE can see/provide the function definitions
// It is not required and if any weird stuff happens then it should probably just be removed
#include <GL/gl.h>
#include <GLFW/glfw3.h>

#include <iostream>

// To set the output of the vertex shader we have to assign the position data
//  to the predefined gl_Position variable which is a vec4 behind the scenes.
// Note that this position data that we'll feed into this shader
//  is pre-defined in normalised device coordinates
const char *vertex_shader_source = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

// The fragment shader needs a single vec4 output (name not important)
const char *fragment_shader_source = "#version 330 core\n"
    "out vec4 FragColor;"
    "void main()"
    "{ FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f); }\0";

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main() {

    // **************** INITIALISATION *****************
    constexpr int width = 800, height = 600;
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(width, height, "LearnOpenGL", nullptr, nullptr);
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

    // Does this delay when calling swap? or does swap not do anything until this time has passed?
    glfwSwapInterval(1);

    glViewport(0, 0, width, height); // need more info on how this works (this program will work without it)

    // register the callback functions after we've created the window and before the render loop is initiated.
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);




    // **************** SHADERS *****************
    const unsigned int vertex_shader_id = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader_id, 1, &vertex_shader_source, nullptr);
    glCompileShader(vertex_shader_id);

    int  vertex_shader_compile_success;
    char vertex_shader_compile_log[512];
    glGetShaderiv(vertex_shader_id, GL_COMPILE_STATUS, &vertex_shader_compile_success);
    if(!vertex_shader_compile_success)
    {
        glGetShaderInfoLog(vertex_shader_id, 512, nullptr, vertex_shader_compile_log);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << vertex_shader_compile_log << std::endl;
    }



    const unsigned int fragment_shader_id = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader_id, 1, &fragment_shader_source, nullptr);
    glCompileShader(fragment_shader_id);

    int fragment_shader_compile_success;
    char fragment_shader_compile_log[512];
    glGetShaderiv(fragment_shader_id, GL_COMPILE_STATUS, &fragment_shader_compile_success);
    if(!fragment_shader_compile_success)
    {
        glGetShaderInfoLog(fragment_shader_id, 512, nullptr, fragment_shader_compile_log);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << fragment_shader_compile_log << std::endl;
    }


    const unsigned int shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader_id);
    glAttachShader(shader_program, fragment_shader_id);
    glLinkProgram(shader_program);

    int shader_program_linking_success;
    char shader_program_linking_log[512];
    glGetProgramiv(shader_program,GL_LINK_STATUS, &shader_program_linking_success);
    if(!shader_program_linking_success) {
        glGetProgramInfoLog(shader_program, 512, nullptr, shader_program_linking_log);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << shader_program_linking_log << std::endl;
    }

    glUseProgram(shader_program);

    // no longer required
    glDeleteShader(vertex_shader_id);
    glDeleteShader(fragment_shader_id);


    // **************** CREATE SHAPES *****************
    constexpr float vertices[] = {
        0.5f,  0.5f, 0.0f,  // top right
        0.5f, -0.5f, 0.0f,  // bottom right
       -0.5f, -0.5f, 0.0f,  // bottom left
       -0.5f,  0.5f, 0.0f   // top left
   };
    constexpr unsigned int indices[] = {
        0, 1, 3,   // first triangle
        1, 2, 3    // second triangle
    };


    unsigned int vao_id;
    glGenVertexArrays(1, &vao_id); // create a single vertex buffer
     // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    //  binding the VAO will capture the subsequent VBO related steps
    glBindVertexArray(vao_id);

    unsigned int vbo_id;
    glGenBuffers(1, &vbo_id); // create a single buffer
    glBindBuffer(GL_ARRAY_BUFFER, vbo_id); // specify its 'type'
    // GL_STATIC_DRAW: the data is set only once and used many times.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    unsigned int ebo_id;
    glGenBuffers(1, &ebo_id); // create a single buffer
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


    // this still relates to the GL_ARRAY_BUFFER / vbo
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    // can unbind vbo now if we want - when we want to 'use' it we can do so by binding vao
    //  the VAO does not care that the VBO has been unbound, they are still associated
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // We can also unbind the VAO
    // Will doing so automatically unbind the VBO?
    glBindVertexArray(0);
    // But we can't unbind the element array buffer e.g. glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0)
    //  while the VAO is still bound, because it WILL remember that (unlike the VBO unbinding)
    // and then we'll get a segfault if/when calling glDrawElements()


    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe
    glUseProgram(shader_program);


    while (!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);

        // rendering commands here
        // ...

        // check and call events and swap the buffers
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(vao_id);
        // glBindBuffer(GL_ARRAY_BUFFER, vbo_id); // this is covered by glBindVertexArray(vao_id);
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        // Instead of drawarrays we use drawelements
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // Is it good practice to unbind everything here? Or leave?

        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}