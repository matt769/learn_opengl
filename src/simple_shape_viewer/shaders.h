#ifndef LEARN_GLFW_SHADERS_H
#define LEARN_GLFW_SHADERS_H

#include <glm/mat4x4.hpp>

#include <string>
#include <filesystem>

#include "glm/fwd.hpp"
#include <eigen3/Eigen/Core>


// The original class in the tutorial (totally fairly) is a bit of a bastard class since the shader lives in openGL,
//  not here, and then there's some building like activity, then maintaining some reference though which we can interact
// Let's change that

struct Shader
{
    explicit Shader(const unsigned int id) : program_id(id) {}
    // use/activate the shader for subsequent commands
    void use() const;
    // utility uniform functions
    // void setUniform(const std::string &name, bool value) const; // TODO
    // void setUniform(const std::string &name, int value) const; // TODO
    void setUniform(const std::string &name, float value) const;
    void setUniform(const std::string &name, const std::array<float, 4>& value) const;
    void setUniform(const std::string &name, const Eigen::Vector3f& value) const;
    void setUniform(const std::string &name, const glm::mat4& value) const;
    void setUniform(const std::string &name, const Eigen::Matrix3f& value) const;
    void setUniform(const std::string &name, const Eigen::Matrix4f& value) const;
    void setUniformM4f(const std::string &name, const float* value) const;
    // the openGL program id
    unsigned int program_id;
};

Shader ShaderBuilder(const std::filesystem::path& vertex_shader_source_path, const std::filesystem::path& fragment_shader_source_path);





#endif // GLFW_TEST_SHADERS_H
