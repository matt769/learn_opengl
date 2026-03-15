#ifndef GLFW_TEST_OBJECT_H
#define GLFW_TEST_OBJECT_H

#include <vector>

#include <eigen3/Eigen/Core>
#include <eigen3/Eigen/Geometry>

#include "shaders.h"

namespace object {

enum class DrawMode {
    TRIANGLES,
    LINES
};

class Object {
protected:
    explicit Object(const std::vector<float>& vertices, bool has_normals = true, DrawMode = DrawMode::TRIANGLES);
public:
    Eigen::Matrix4f GetModelMatrix() const;
    // MUST set view and projection on shader outside this function
    void Draw(const Shader& shader) const;
    void SetPose(const Eigen::Matrix4f& T_world_object);
    void SetPose(const Eigen::Isometry3f& T_world_object);
    void SetPose(const Eigen::Vector3f& t_world_object, const Eigen::Quaternionf& r_world_object);
    void SetPosition(const Eigen::Vector3f& t_world_object);
    void SetOrientation(const Eigen::Matrix3f& r_world_object);
    void SetOrientation(const Eigen::Quaternionf& r_world_object);
    void SetScale(const Eigen::Vector3f& scale);
    // Change the pose of the object relative to its current pose
    void ChangePoseIntrinsic(const Eigen::Matrix4f& T_objectnew_objectold);
    // Change the pose of the object relative to its current pose
    void ChangePositionIntrinsic(const Eigen::Vector3f& t_objectnew_objectold);
    // Change the position of the object relative to its current pose
    void ChangeOrientationIntrinsic(const Eigen::Matrix3f& r_objectnew_objectold);
    // Change the orientation of the object relative to the world
    void ChangePoseExtrinsic(const Eigen::Matrix4f& T_world_change);
    // Change the position of the object relative to the world
    void ChangePositionExtrinsic(const Eigen::Vector3f& t_world_change);
    // Change the orientation of the object relative to the world
    void ChangeOrientationExtrinsic(const Eigen::Matrix3f& r_world_change);
    void ChangeScale(const Eigen::Vector3f& scale_change);
    void RotateOverTime(const Eigen::AngleAxisf& rotation);  // provide angle as angular rate (rads/s)
    void SetTime(float time);

    Eigen::Vector3f GetPosition() const;
    Eigen::Quaternionf GetOrientation() const;
    Eigen::Vector3f GetScale() const;

protected:
    bool has_vertices_;
    size_t num_vertices_;
    bool has_normals_;
    DrawMode draw_mode_;
    unsigned int vbo_id_, vao_id_;
    Eigen::Vector3f position_;
    Eigen::Quaternionf orientation_;
    Eigen::Vector3f scale_;
    Eigen::AngleAxisf rotation_;  // over time
    float time_;
    mutable Eigen::Matrix4f model_matrix_;
    mutable Eigen::Matrix3f normal_matrix_;
};

}

#endif // GLFW_TEST_OBJECT_H
