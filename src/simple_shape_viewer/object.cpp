#include "object.h"

#include <glad/gl.h>
#include <set>

namespace {
    size_t GLDrawMode(const object::DrawMode dm) {
        switch (dm) {
            case object::DrawMode::TRIANGLES:
                return GL_TRIANGLES;
            case object::DrawMode::LINES:
                return GL_LINES;
            default:
                const std::string msg = "Unrecognised draw mode value: " + std::to_string((int)dm);
                throw std::runtime_error(msg);
        }
    }
}


namespace object {

// An object takes some vertices (which may be empty) which for the moment we interpret as triangles

Object::Object(const std::vector<float>& vertices, const bool has_normals, const DrawMode draw_mode) {
    position_ = Eigen::Vector3f::Zero();
    scale_ = Eigen::Vector3f::Ones();
    orientation_ = Eigen::Quaternionf::Identity();
    draw_mode_ = draw_mode;
    has_normals_ = has_normals;
    num_vertices_ = vertices.size() / 3;
    if (has_normals) {
        num_vertices_ /= 2;
    }
    if (!std::set<DrawMode>({DrawMode::TRIANGLES, DrawMode::LINES}).count(draw_mode)) {
        const std::string msg = "Unrecognised draw mode value: " + std::to_string((int)draw_mode);
        throw std::runtime_error(msg);
    }

    if (num_vertices_ > 0) {
        glGenVertexArrays(1, &vao_id_); // create a single vertex buffer
        glBindVertexArray(vao_id_);
        glGenBuffers(1, &vbo_id_); // create a single buffer
        glBindBuffer(GL_ARRAY_BUFFER, vbo_id_);
        // GL_STATIC_DRAW: the data is set only once and used many times.
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        // first param 'index': index of vertex param from vertex shader that we're referring to i.e.
        //  the one with "layout (location = **0**)"
        const size_t stride = has_normals ? sizeof(float) * 6 : sizeof(float) * 3;
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)(0));
        glEnableVertexAttribArray(0);
        if (has_normals_) {
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
            glEnableVertexAttribArray(1);
        }
        glBindBuffer(GL_ARRAY_BUFFER, 0); // unbind
    }
}

Eigen::Matrix4f Object::GetModelMatrix() const {
    Eigen::AngleAxisf rotation_to_add = Eigen::AngleAxisf(rotation_.angle() * time_, rotation_.axis());
    Eigen::Matrix3f orientation_after_rotation = orientation_.toRotationMatrix() * rotation_to_add.toRotationMatrix();
    Eigen::Matrix4f T_world_object =  Eigen::Isometry3f().fromPositionOrientationScale(position_, orientation_after_rotation, scale_).matrix();
    return T_world_object;
}

void Object::Draw(const Shader& shader) const {
    if (num_vertices_ > 0) {
        model_matrix_ = GetModelMatrix();
        glBindVertexArray(vao_id_);
        shader.use();
        shader.setUniform("model", model_matrix_); // it works 'passing' GetModelMatrix() directly ?? ok or not
        normal_matrix_ = model_matrix_.block<3,3>(0,0).inverse().transpose();
        shader.setUniform("normal_matrix", normal_matrix_);
        glDrawArrays(GLDrawMode(draw_mode_), 0, num_vertices_);
    }
}

void Object::SetPose(const Eigen::Matrix4f &T_world_viewer) {
    SetPosition(T_world_viewer.block<3,1>(0,3));
    SetOrientation(T_world_viewer.block<3,3>(0,0));
}

void Object::SetPose(const Eigen::Isometry3f &T_world_viewer) {
    SetPose(T_world_viewer.matrix());
}

void Object::SetPose(const Eigen::Vector3f &t_world_viewer, const Eigen::Quaternionf &r_world_viewer) {
    SetPosition(t_world_viewer);
    SetOrientation(r_world_viewer);
}

void Object::SetPosition(const Eigen::Vector3f &t_world_viewer) {
    position_ = t_world_viewer;
}

void Object::SetOrientation(const Eigen::Matrix3f &r_world_viewer) {
    orientation_ = r_world_viewer;
    orientation_.normalize();
}

void Object::SetOrientation(const Eigen::Quaternionf &r_world_viewer) {
    orientation_ = r_world_viewer;
    orientation_.normalize();
}

void Object::SetScale(const Eigen::Vector3f &scale) {
    scale_ = scale;
}

void Object::ChangePoseIntrinsic(const Eigen::Matrix4f &T_viewernew_viewerold) {
    // TODO
}

void Object::ChangePositionIntrinsic(const Eigen::Vector3f &t_viewernew_viewerold) {
    // rotate position change into viewer frame and apply
    position_ += orientation_.toRotationMatrix() * t_viewernew_viewerold;
}

void Object::ChangeOrientationIntrinsic(const Eigen::Matrix3f &r_viewernew_viewerold) {
    orientation_ = orientation_.toRotationMatrix() * r_viewernew_viewerold;
    orientation_.normalize();
}

void Object::ChangePoseExtrinsic(const Eigen::Matrix4f &T_world_change) {
    // TODO
}

void Object::ChangePositionExtrinsic(const Eigen::Vector3f &t_world_change) {
    position_ += t_world_change;
}

void Object::ChangeOrientationExtrinsic(const Eigen::Matrix3f &r_world_change) {
    orientation_ = r_world_change * orientation_.toRotationMatrix();
    orientation_.normalize();
}
void Object::ChangeScale(const Eigen::Vector3f &scale_change) {
    scale_ += scale_change;
}

void Object::RotateOverTime(const Eigen::AngleAxisf &rotation) {
    rotation_ = rotation;
    // update must be called before draw
    // to recalculate this rotation for current time period
    // then during draw any rotation from this will be added to the existing pose
}

void Object::SetTime(float time) {
    time_ = time;
    // alternatively calculate the time based compnents now
}

tf::Pose Object::GetPose() {
    return {position_, orientation_};
}

}
