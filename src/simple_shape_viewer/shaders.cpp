#include "shaders.h"

#include <fstream>
#include <iostream>

#include <glad/gl.h>

#include "glm/gtc/type_ptr.hpp"

namespace {
    std::string ReadFile(const std::filesystem::path &file_path) {
        std::ifstream file;
        file.exceptions (std::ifstream::failbit | std::ifstream::badbit);
        std::stringstream ss;
        try {
            file.open(file_path);
            ss << file.rdbuf();
            file.close();
        } catch(const std::ifstream::failure& e) {
            std::cout << "Error reading file " << file_path.string() << std::endl;
        }
        return ss.str();
    }
}

void Shader::use() const { glUseProgram(program_id); }

void Shader::setUniform(const std::string &name, const std::array<float, 4> &value) const {
    glUseProgram(program_id);
    const int uniform_location = glGetUniformLocation(program_id, name.c_str());
    // TODO handle errors
    glUniform4f(uniform_location, value[0], value[1], value[2], value[3]);
}

void Shader::setUniform(const std::string &name, const float value) const {
    glUseProgram(program_id);
    const int uniform_location = glGetUniformLocation(program_id, name.c_str());
    // TODO handle errors
    glUniform1f(uniform_location, value);
}

void Shader::setUniform(const std::string &name, const Eigen::Vector3f& value) const {
    glUseProgram(program_id);
    const int uniform_location = glGetUniformLocation(program_id, name.c_str());
    // TODO handle errors
    // glUniform3fv(uniform_location, 3, value.data()); // this wasn't working...why?
    glUniform3f(uniform_location, value.x(), value.y(), value.z());
}

void Shader::setUniform(const std::string &name, const glm::mat4& value) const {
    const int uniform_location = glGetUniformLocation(program_id, name.c_str());
    glUniformMatrix4fv(uniform_location, 1, GL_FALSE, glm::value_ptr(value));
}
void Shader::setUniform(const std::string &name, const Eigen::Matrix3f &value) const {
    const int uniform_location = glGetUniformLocation(program_id, name.c_str());
    glUniformMatrix3fv(uniform_location, 1, GL_FALSE, value.data());
}

void Shader::setUniform(const std::string &name, const Eigen::Matrix4f& value) const {
    const int uniform_location = glGetUniformLocation(program_id, name.c_str());
    glUniformMatrix4fv(uniform_location, 1, GL_FALSE, value.data());
}

void Shader::setUniformM4f(const std::string &name, const float* value) const {
    const int uniform_location = glGetUniformLocation(program_id, name.c_str());
    glUniformMatrix4fv(uniform_location, 1, GL_FALSE, value);
}


Shader ShaderBuilder(const std::filesystem::path& vertex_shader_source_path, const std::filesystem::path& fragment_shader_source_path) {
    // 1. retrieve the vertex/fragment source code
    const auto vertex_shader_source= ReadFile(vertex_shader_source_path);
    const auto fragment_shader_source= ReadFile(fragment_shader_source_path);
    // 2. compile
    // re-used variables for fetching error statuses into
    int success;
    char info_log[512];

    // vertex shader
    unsigned int vertex_shader_id = glCreateShader(GL_VERTEX_SHADER);
    const char* vertex_shader_source_cstr = vertex_shader_source.c_str();
    // glShaderSource needs ** to the source (as can provide multiple)
    glShaderSource(vertex_shader_id, 1, &vertex_shader_source_cstr, nullptr);
    glCompileShader(vertex_shader_id);
    // print compile errors if any
    glGetShaderiv(vertex_shader_id, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(vertex_shader_id, 512, nullptr, info_log);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << info_log << std::endl;
    };

    // fragment shader
    unsigned int fragment_shader_id = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fragment_shader_source_cstr = fragment_shader_source.c_str();
    glShaderSource(fragment_shader_id, 1, &fragment_shader_source_cstr, nullptr);
    glCompileShader(fragment_shader_id);
    // print compile errors if any
    glGetShaderiv(fragment_shader_id, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(fragment_shader_id, 512, nullptr, info_log);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << info_log << std::endl;
    };

    // shader program
    unsigned int id = glCreateProgram();
    glAttachShader(id, vertex_shader_id);
    glAttachShader(id, fragment_shader_id);
    glLinkProgram(id);
    // print linking errors if any
    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if(!success)
    {
        glGetProgramInfoLog(id, 512, nullptr, info_log);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << info_log << std::endl;
    }

    // delete the shaders as they're linked into our program now and no longer necessary
    glDeleteShader(vertex_shader_id);
    glDeleteShader(fragment_shader_id);

    return Shader(id);
}