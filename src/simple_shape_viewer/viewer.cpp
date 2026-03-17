#include "viewer.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace viewer {

Viewer::Viewer() : object::Object({}) {}

Eigen::Matrix4f Viewer::GetViewMatrix() const {
  Eigen::Matrix4f view = Eigen::Matrix4f::Identity();
  view.block<3, 1>(0, 3) = position_;
  view.block<3, 3>(0, 0) = orientation_.matrix();
  return view.inverse();
}

Eigen::Matrix4f Viewer::GetProjectionMatrix(float field_of_view_rads, float aspect_ratio, float z_near,
                                            float z_far) const {
  glm::mat4 projection_glm = glm::mat4(1.0f);
  projection_glm = glm::perspective(field_of_view_rads, aspect_ratio, z_near, z_far);
  Eigen::Matrix4f projection = Eigen::Map<Eigen::Matrix4f>(glm::value_ptr(projection_glm));
  return projection.matrix();
}

}  // namespace viewer
