// https://learnopengl.com/Getting-started/Hello-Triangle
// Exercises


// 1. Try to draw 2 triangles next to each other using glDrawArrays by adding more vertices to your data.
// 2. Now create the same 2 triangles using two different VAOs and VBOs for their data.
// 3. Create two shader programs where the second program uses a different fragment shader that outputs the color yellow;
//  draw both triangles again where one outputs the color yellow:




#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
// This openGL header is ONLY included so that the IDE can see/provide the function definitions
// It is not required and if any weird stuff happens then it should probably just be removed
#include <GL/gl.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <chrono>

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
int main(const int argc, char *argv[]) {
    std::cout << argc << '\n';
    for (size_t i = 0; i < argc; ++i) {
        std::cout << argv[i] << '\n';
    }
    // enum ShowSolution { ALL, EXERCISE_1, EXERCISE_2, EXERCISE_3 } show_solution = ShowSolution::ALL;
    int show_solution = 0;
    if (argc == 2) {
        try {
            if (const int s = std::stoi(argv[1]); s >= 1 && s <= 3) {
                // show_solution = static_cast<ShowSolution>(s);
                show_solution = s;
            }
        } catch (const std::invalid_argument& ex) {
        }
    }


    // **************** INITIALISATION *****************
    constexpr int width = 800, height = 600;
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow *window = glfwCreateWindow(width, height, "LearnOpenGL", nullptr, nullptr);
    if (window == nullptr) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // initialize GLAD before we call any OpenGL function
    if (!gladLoadGL(glfwGetProcAddress)) {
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

    int vertex_shader_compile_success;
    char vertex_shader_compile_log[512];
    glGetShaderiv(vertex_shader_id, GL_COMPILE_STATUS, &vertex_shader_compile_success);
    if (!vertex_shader_compile_success) {
        glGetShaderInfoLog(vertex_shader_id, 512, nullptr, vertex_shader_compile_log);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << vertex_shader_compile_log << std::endl;
    }


    const unsigned int fragment_shader_id = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader_id, 1, &fragment_shader_source, nullptr);
    glCompileShader(fragment_shader_id);

    int fragment_shader_compile_success;
    char fragment_shader_compile_log[512];
    glGetShaderiv(fragment_shader_id, GL_COMPILE_STATUS, &fragment_shader_compile_success);
    if (!fragment_shader_compile_success) {
        glGetShaderInfoLog(fragment_shader_id, 512, nullptr, fragment_shader_compile_log);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << fragment_shader_compile_log << std::endl;
    }


    const unsigned int shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader_id);
    glAttachShader(shader_program, fragment_shader_id);
    glLinkProgram(shader_program);

    int shader_program_linking_success;
    char shader_program_linking_log[512];
    glGetProgramiv(shader_program, GL_LINK_STATUS, &shader_program_linking_success);
    if (!shader_program_linking_success) {
        glGetProgramInfoLog(shader_program, 512, nullptr, shader_program_linking_log);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << shader_program_linking_log << std::endl;
    }

    // no longer required
    // glDeleteShader(vertex_shader_id); // use it later in the alternative shader program for exercise 3
    glDeleteShader(fragment_shader_id);


    // **************** CREATE SHAPES *****************

    // For exercise 1
    // Try to draw 2 triangles next to each other using glDrawArrays by adding more vertices to your data.
    constexpr float two_triangles[] = {
        -0.8f, -0.5f, 0.0f,
        0.0f, -0.5f, 0.0f,
        -0.4f, 0.5f, 0.0f,
        0.0f, -0.5f, 0.0f,
        0.8f, -0.5f, 0.0f,
        0.4f,  0.5f, 0.0f
    };

    unsigned int vao_id_ex1;
    glGenVertexArrays(1, &vao_id_ex1);
    glBindVertexArray(vao_id_ex1);

    unsigned int vbo_id_ex1;
    glGenBuffers(1, &vbo_id_ex1);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_id_ex1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(two_triangles), two_triangles, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);



    // For exercise 2
    // Now create the same 2 triangles using two different VAOs and VBOs for their data.
    unsigned int vaos_id_ex2[2];
    glGenVertexArrays(2, vaos_id_ex2);
    unsigned int vbos_id_ex2[2];
    glGenBuffers(2, vbos_id_ex2);

    glBindVertexArray(vaos_id_ex2[0]);
    glBindBuffer(GL_ARRAY_BUFFER, vbos_id_ex2[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(two_triangles)/2, two_triangles, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
    glBindVertexArray(vbos_id_ex2[1]);
    glBindBuffer(GL_ARRAY_BUFFER, vbos_id_ex2[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(two_triangles)/2, two_triangles+9, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);


    // For exercise 3
    // Create two shader programs where the second program uses a different fragment shader that outputs the color yellow;
    //  draw both triangles again where one outputs the color yellow:
    const char *alt_fragment_shader_source = "#version 330 core\n"
    "out vec4 FragColor;"
    "void main()"
    "{ FragColor = vec4(1.0f, 1.0f, 0.0f, 1.0f); }\0";


    const unsigned int alt_fragment_shader_id = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(alt_fragment_shader_id, 1, &alt_fragment_shader_source, nullptr);
    glCompileShader(alt_fragment_shader_id);

    int alt_fragment_shader_compile_success;
    char alt_fragment_shader_compile_log[512];
    glGetShaderiv(alt_fragment_shader_id, GL_COMPILE_STATUS, &alt_fragment_shader_compile_success);
    if (!alt_fragment_shader_compile_success) {
        glGetShaderInfoLog(alt_fragment_shader_id, 512, nullptr, alt_fragment_shader_compile_log);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << alt_fragment_shader_compile_log << std::endl;
    }


    const unsigned int alt_shader_program = glCreateProgram();
    glAttachShader(alt_shader_program, vertex_shader_id);
    glAttachShader(alt_shader_program, alt_fragment_shader_id);
    glLinkProgram(alt_shader_program);

    int alt_shader_program_linking_success;
    char alt_shader_program_linking_log[512];
    glGetProgramiv(alt_shader_program, GL_LINK_STATUS, &alt_shader_program_linking_success);
    if (!alt_shader_program_linking_success) {
        glGetProgramInfoLog(alt_shader_program, 512, nullptr, alt_shader_program_linking_log);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << alt_shader_program_linking_log << std::endl;
    }



    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe

    auto last = std::chrono::steady_clock::now();
    bool first = true;
    const bool cycle = show_solution == 0;
    while (!glfwWindowShouldClose(window)) {
        const auto now = std::chrono::steady_clock::now();
        if (cycle && (first || now - last > std::chrono::seconds(2))) {
            ++show_solution;
            if (show_solution > 3) { show_solution = 1; }
            last = now;
            first = false;
            std::cout << show_solution << '\n';
        }


        // input
        processInput(window);

        // rendering commands here
        // ...

        // check and call events and swap the buffers
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        if (show_solution == 1) {
            glBindVertexArray(vao_id_ex1);
            glUseProgram(shader_program);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        } else if (show_solution == 2) {
            glUseProgram(shader_program);
            glBindVertexArray(vaos_id_ex2[0]);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            glBindVertexArray(vaos_id_ex2[1]);
            glDrawArrays(GL_TRIANGLES, 0, 3);
        } else if (show_solution == 3) {
            glUseProgram(alt_shader_program);
            glBindVertexArray(vao_id_ex1);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }


        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
