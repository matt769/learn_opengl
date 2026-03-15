// https://learnopengl.com/Getting-started/Shaders

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <eigen3/Eigen/Core>
#include <eigen3/Eigen/Geometry>

#include "shaders.h"

#include <iostream>
#include <random>


float RandBetween(const float min, const float max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}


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


    // constexpr float vertices[] = {
    //     0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f, // top right
    //     -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f, // top left
    //     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f, // bottom right
    //     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f, // bottom right
    //    -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f, // top left
    //    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f // bottom left
    // };

    float vertices[] = {
        -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
         0.5f,  0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
         0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 0.0f,

         0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
         0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
         0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
         0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 0.0f,

        -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
         0.5f, -0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
         0.5f, -0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,

        -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
         0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 0.0f
    };

    // single colour sides (for easier debugging)
    // float vertices[] = {
    //     -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    //      0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    //      0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    //      0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    //     -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    //     -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    //
    //     -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
    //      0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
    //      0.5f,  0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
    //      0.5f,  0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
    //     -0.5f,  0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
    //     -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
    //
    //     -0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
    //     -0.5f,  0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
    //     -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
    //     -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
    //     -0.5f, -0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
    //     -0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
    //
    //      0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 0.0f,
    //      0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 0.0f,
    //      0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f,
    //      0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f,
    //      0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 0.0f,
    //      0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 0.0f,
    //
    //     -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 1.0f,
    //      0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 1.0f,
    //      0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
    //      0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
    //     -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
    //     -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 1.0f,
    //
    //     -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 1.0f,
    //      0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 1.0f,
    //      0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 1.0f,
    //      0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 1.0f,
    //     -0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 1.0f,
    //     -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 1.0f
    // };

    auto GetStartingPosition = []() -> Eigen::Vector3f {
        return Eigen::Vector3f(RandBetween(-3.0,3.0), RandBetween(-3.0,3.0), RandBetween(-3.0,3.0));
    };
    auto GetStartingOrientation = []() -> Eigen::AngleAxisf {
        return Eigen::AngleAxisf(RandBetween(-M_PI, M_PI), Eigen::Vector3f(RandBetween(-1.0,1), RandBetween(-1.0,1), RandBetween(-1.0,1)).normalized());
    };
    auto GetStartingScale = []() -> Eigen::Vector3f {
        return Eigen::Vector3f::Ones();
    };
    auto GetRotationAxis = []() -> Eigen::Vector3f {
        return Eigen::Vector3f(RandBetween(-1.0,1), RandBetween(-1.0,1), RandBetween(-1.0,1)).normalized();
    };
    auto GetRotationRate = []() -> float {
        return RandBetween(-5.0f, 5.0f);
    };


    struct ObjectData {
        EIGEN_MAKE_ALIGNED_OPERATOR_NEW;
        Eigen::Vector3f position;
        Eigen::AngleAxisf orientation;
        Eigen::Vector3f scale;
        Eigen::Vector3f rotation_axis;
        float rotation_rate;
    };
    auto MakeRandomObject = [&]() -> ObjectData {
      return ObjectData{
          GetStartingPosition(),
          GetStartingOrientation(),
          GetStartingScale(),
          GetRotationAxis(),
          GetRotationRate()
      };
    };


    // random
    // std::vector<ObjectData> object_data;
    // constexpr size_t kNumObjects = 10;
    // for (size_t i = 0; i < kNumObjects; ++i) {
    //     object_data.push_back(MakeRandomObject());
    // }
    // fixed
    std::vector<ObjectData> object_data {
        {{0,0,0}, Eigen::AngleAxisf{0, Eigen::Vector3f{1,0,0}.normalized()}, {1,1,1}, Eigen::Vector3f{1,1,1}.normalized(), 1},
        {{1,1,1}, Eigen::AngleAxisf{2, Eigen::Vector3f{1,1,0}.normalized()}, {1,1,1}, Eigen::Vector3f{1,0,0}.normalized(), 1},
        {{-1,-1,-1}, Eigen::AngleAxisf{2, Eigen::Vector3f{0,1,1}.normalized()}, {1,1,1}, Eigen::Vector3f{0,1,0}.normalized(), 1},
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

    // unsigned int ebo_id;
    // glGenBuffers(1, &ebo_id);
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_id);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);



    // can unbind vbo now if we want - when we want to 'use' it we can do so by binding vao
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    const std::filesystem::path shaders_directory(LEARN_GLFW_SHADERS_DIR);

    const std::filesystem::path vs_path(shaders_directory / "shader.vs");
    const std::filesystem::path fs_path(shaders_directory / "shader.fs");
    const auto shader = ShaderBuilder(vs_path, fs_path);

    glEnable(GL_DEPTH_TEST);
    while(!glfwWindowShouldClose(window))
    {
        // input
        processInput(window);

        // rendering commands here
        // ...

        // check and call events and swap the buffers
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        glm::mat4 projection_glm    = glm::mat4(1.0f);
        projection_glm = glm::perspective(glm::radians(45.0f), (float)800 / (float)600, 0.1f, 100.0f);
        constexpr float rads_per_second = 1;
        const float angle = (float)glfwGetTime() * rads_per_second;

        Eigen::Matrix4f view = Eigen::Matrix4f::Identity();
        view(2,3) = -6.0; // move way from the screen (-Z)
        Eigen::Map<Eigen::Matrix4f> projection(glm::value_ptr(projection_glm));

        const auto t = (float)glfwGetTime();
        glBindVertexArray(vao_id);
        for (const auto& object : object_data) {
            // this will be the same each time
            Eigen::Isometry3f T_world_model = Eigen::Isometry3f().fromPositionOrientationScale(object.position, object.orientation, object.scale);
            // here we add some motion over time
            Eigen::AngleAxisf rotation(object.rotation_rate * t, object.rotation_axis);
            Eigen::Isometry3f T_modelnew_model = Eigen::Isometry3f().fromPositionOrientationScale(Eigen::Vector3f::Zero(), rotation, Eigen::Vector3f::Ones());

            T_world_model = T_world_model * T_modelnew_model;

            shader.setUniform("model", T_world_model.matrix());
            shader.setUniform("view", view.matrix());
            shader.setUniform("projection", projection.matrix());
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}