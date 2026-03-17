#include "shape.h"

#include <glad/gl.h>

namespace {
std::vector<float> cube_vertices = {-0.5f, -0.5f, -0.5f, 0.0f,  0.0f,  -1.0f, 0.5f,  -0.5f, -0.5f, 0.0f,  0.0f,  -1.0f,
                                    0.5f,  0.5f,  -0.5f, 0.0f,  0.0f,  -1.0f, 0.5f,  0.5f,  -0.5f, 0.0f,  0.0f,  -1.0f,
                                    -0.5f, 0.5f,  -0.5f, 0.0f,  0.0f,  -1.0f, -0.5f, -0.5f, -0.5f, 0.0f,  0.0f,  -1.0f,

                                    -0.5f, -0.5f, 0.5f,  0.0f,  0.0f,  1.0f,  0.5f,  -0.5f, 0.5f,  0.0f,  0.0f,  1.0f,
                                    0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
                                    -0.5f, 0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  -0.5f, -0.5f, 0.5f,  0.0f,  0.0f,  1.0f,

                                    -0.5f, 0.5f,  0.5f,  -1.0f, 0.0f,  0.0f,  -0.5f, 0.5f,  -0.5f, -1.0f, 0.0f,  0.0f,
                                    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f,  0.0f,  -0.5f, -0.5f, -0.5f, -1.0f, 0.0f,  0.0f,
                                    -0.5f, -0.5f, 0.5f,  -1.0f, 0.0f,  0.0f,  -0.5f, 0.5f,  0.5f,  -1.0f, 0.0f,  0.0f,

                                    0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.5f,  0.5f,  -0.5f, 1.0f,  0.0f,  0.0f,
                                    0.5f,  -0.5f, -0.5f, 1.0f,  0.0f,  0.0f,  0.5f,  -0.5f, -0.5f, 1.0f,  0.0f,  0.0f,
                                    0.5f,  -0.5f, 0.5f,  1.0f,  0.0f,  0.0f,  0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

                                    -0.5f, -0.5f, -0.5f, 0.0f,  -1.0f, 0.0f,  0.5f,  -0.5f, -0.5f, 0.0f,  -1.0f, 0.0f,
                                    0.5f,  -0.5f, 0.5f,  0.0f,  -1.0f, 0.0f,  0.5f,  -0.5f, 0.5f,  0.0f,  -1.0f, 0.0f,
                                    -0.5f, -0.5f, 0.5f,  0.0f,  -1.0f, 0.0f,  -0.5f, -0.5f, -0.5f, 0.0f,  -1.0f, 0.0f,

                                    -0.5f, 0.5f,  -0.5f, 0.0f,  1.0f,  0.0f,  0.5f,  0.5f,  -0.5f, 0.0f,  1.0f,  0.0f,
                                    0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
                                    -0.5f, 0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  -0.5f, 0.5f,  -0.5f, 0.0f,  1.0f,  0.0f};

std::vector<float> pyramid_vertices = {-0.5f, -0.5f, 0.5f,  0.0f,          0.0f,         -1.0f,
                                       0.5f,  -0.5f, 0.5f,  0.0f,          0.0f,         -1.0f,
                                       -0.5f, -0.5f, -0.5f, 0.0f,          0.0f,         -1.0f,
                                       -0.5f, -0.5f, -0.5f, 0.0f,          0.0f,         -1.0f,
                                       0.5f,  -0.5f, 0.5f,  0.0f,          0.0f,         -1.0f,
                                       0.5f,  -0.5f, -0.5f, 0.0f,          0.0f,         -1.0f,

                                       -0.5f, -0.5f, 0.5f,  0.0f,          0.707106781f, 0.707106781f,
                                       0.5f,  -0.5f, 0.5f,  0.0f,          0.707106781f, 0.707106781f,
                                       0.0f,  0.5f,  0.0f,  0.0f,          0.707106781f, 0.707106781f,

                                       0.5f,  -0.5f, 0.5f,  0.707106781f,  0.707106781f, 0.0f,
                                       0.5f,  -0.5f, -0.5f, 0.707106781f,  0.707106781f, 0.0f,
                                       0.0f,  0.5f,  0.0f,  0.707106781f,  0.707106781f, 0.0f,

                                       0.5f,  -0.5f, -0.5f, 0.0f,          0.707106781f, -0.707106781f,
                                       -0.5f, -0.5f, -0.5f, 0.0f,          0.707106781f, -0.707106781f,
                                       0.0f,  0.5f,  0.0f,  0.0f,          0.707106781f, -0.707106781f,

                                       -0.5f, -0.5f, -0.5f, -0.707106781f, 0.707106781f, 0.0f,
                                       -0.5f, -0.5f, 0.5f,  -0.707106781f, 0.707106781f, 0.0f,
                                       0.0f,  0.5f,  0.0f,  -0.707106781f, 0.707106781f, 0.0f};

// this needs to be done using GL_LINES
// what changes are required to support this
// (also option for vertex data to not contain normals)
std::vector<float> frame_vertices = {0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f};

}  // namespace

namespace shape {

Cuboid::Cuboid() : Object(cube_vertices, true, object::DrawMode::TRIANGLES) {}
Pyramid::Pyramid() : Object(pyramid_vertices, true, object::DrawMode::TRIANGLES) {}
CoordinateFrame::CoordinateFrame() : Object(frame_vertices, false, object::DrawMode::LINES) {}

}  // namespace shape
