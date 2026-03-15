#ifndef GLFW_TEST_TRANSFORMATIONS_H
#define GLFW_TEST_TRANSFORMATIONS_H

#include <eigen3/Eigen/Geometry>

namespace tf {

struct Pose {
    Eigen::Vector3f position;
    Eigen::Quaternionf orientation;
};

}

#endif // GLFW_TEST_TRANSFORMATIONS_H
