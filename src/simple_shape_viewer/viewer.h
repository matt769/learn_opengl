#ifndef GLFW_TEST_VIEWER_H
#define GLFW_TEST_VIEWER_H

/** This class should hold the world frame pose of a viewer
 *   and produce the view matrix
 *   - the viewer is considered to 'see' along its Z axis in the negative direction
 **/

#include <eigen3/Eigen/Core>

#include "object.h"

namespace viewer {

class Viewer : public object::Object {
 public:
  Viewer();
  Eigen::Matrix4f GetViewMatrix() const;
  Eigen::Matrix4f GetProjectionMatrix(float field_of_view, float aspect, float near, float far) const;
};

}  // namespace viewer

#endif  // GLFW_TEST_VIEWER_H
