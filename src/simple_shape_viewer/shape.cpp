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

std::vector<float> frame_vertices = {0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f};

Eigen::Vector3f CalculateTriangleNormal(const std::array<Eigen::Vector3f, 3>& triangle_vertices) {
  return (triangle_vertices[0] - triangle_vertices[1]).cross(triangle_vertices[0] - triangle_vertices[2]);
}

std::vector<float> CreateCylinderVertices() {
  std::vector<float> vertices;
  // triangles between 2 parallel circles
  // we're going to duplicate a lot of vertices
  // overall seems like GL_TRIANGLE_STRIP is a much more appropriate draw mode
  // but keeping it as triangles for now for some flexibility (in certain ways, definitely not all)
  // Take the circles, sample to N sided shapes, make rectangle strips between the circles
  //  and then 2 triangles per strip
  // Alternative - offset the sampling on each circle and use a single triangle
  constexpr size_t kNumVerticesOnCircle = 64;
  constexpr float kRadsPerStrip = 2 * M_PI / kNumVerticesOnCircle;
  std::vector<std::pair<float, float>> xy;
  // repeat the coords at 0 degrees
  for (size_t i = 0; i < kNumVerticesOnCircle + 1; i++) {
    xy.emplace_back(std::cos(i * kRadsPerStrip), std::sin(i * kRadsPerStrip));
  }
  for (size_t i = 0; i < xy.size() - 1; i++) {
    const Eigen::Vector3f a(xy[i].first, xy[i].second, -0.5);
    const Eigen::Vector3f b(xy[i].first, xy[i].second, 0.5);
    const Eigen::Vector3f c(xy[i + 1].first, xy[i + 1].second, -0.5);
    const Eigen::Vector3f d(xy[i + 1].first, xy[i + 1].second, 0.5);
    const std::array<Eigen::Vector3f, 3> t1 = {a, d, b};
    const std::array<Eigen::Vector3f, 3> t2 = {a, c, d};
    const Eigen::Vector3f n1 = CalculateTriangleNormal(t1);
    const Eigen::Vector3f n2 = CalculateTriangleNormal(t2);

    vertices.push_back(t1[0].x());
    vertices.push_back(t1[0].y());
    vertices.push_back(t1[0].z());
    vertices.push_back(n1.x());
    vertices.push_back(n1.y());
    vertices.push_back(n1.z());
    vertices.push_back(t1[1].x());
    vertices.push_back(t1[1].y());
    vertices.push_back(t1[1].z());
    vertices.push_back(n1.x());
    vertices.push_back(n1.y());
    vertices.push_back(n1.z());
    vertices.push_back(t1[2].x());
    vertices.push_back(t1[2].y());
    vertices.push_back(t1[2].z());
    vertices.push_back(n1.x());
    vertices.push_back(n1.y());
    vertices.push_back(n1.z());
    vertices.push_back(t2[0].x());
    vertices.push_back(t2[0].y());
    vertices.push_back(t2[0].z());
    vertices.push_back(n2.x());
    vertices.push_back(n2.y());
    vertices.push_back(n2.z());
    vertices.push_back(t2[1].x());
    vertices.push_back(t2[1].y());
    vertices.push_back(t2[1].z());
    vertices.push_back(n2.x());
    vertices.push_back(n2.y());
    vertices.push_back(n2.z());
    vertices.push_back(t2[2].x());
    vertices.push_back(t2[2].y());
    vertices.push_back(t2[2].z());
    vertices.push_back(n2.x());
    vertices.push_back(n2.y());
    vertices.push_back(n2.z());
  }

  return vertices;
}

}  // namespace

namespace shape {

Cuboid::Cuboid() : Object(cube_vertices, true, object::DrawMode::TRIANGLES) {}
Pyramid::Pyramid() : Object(pyramid_vertices, true, object::DrawMode::TRIANGLES) {}
CoordinateFrame::CoordinateFrame() : Object(frame_vertices, false, object::DrawMode::LINES) {}
Cylinder::Cylinder() : Object(CreateCylinderVertices(), true, object::DrawMode::TRIANGLES) {}

}  // namespace shape
