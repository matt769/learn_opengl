#ifndef GLFW_TEST_SHAPE_H
#define GLFW_TEST_SHAPE_H

#include "object.h"

namespace shape {

// Alternatively I could just have CreateCuboid() -> Object or similar
class Cuboid : public object::Object {
 public:
  Cuboid();
};

class Pyramid : public object::Object {
 public:
  Pyramid();
};

class CoordinateFrame : public object::Object {
 public:
  CoordinateFrame();
};

class Cylinder : public object::Object {
 public:
  Cylinder();
};

}  // namespace shape

#endif  // GLFW_TEST_SHAPE_H
