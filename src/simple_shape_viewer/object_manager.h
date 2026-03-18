#ifndef GLFW_TEST_OBJECT_MANAGER_H
#define GLFW_TEST_OBJECT_MANAGER_H

#include <memory>
#include <optional>

#include "object.h"
#include "shaders.h"

// should an object be associated with a shader?
// via this class?

// TODO just put everything in a single namespace
namespace object_manager {

enum class ObjectName { CUBOID, PYRAMIDAL, COORDINATE_FRAME, CYLINDRICAL };

class ObjectManager {
 public:
  ObjectManager(Shader default_shader, Shader highlight_shader);
  void Draw() const;
  void AddObject(const ObjectName& object_name, const Shader& shader);
  void AddObject(const ObjectName& object_name);
  size_t ObjectCount() const;
  object::Object* GetObject(size_t idx);  // actual manipulation of the shape can be done externally
  object::Object* GetSelectedObject();
  void CycleSelection();
  void SetTime(float time);
  void Update(float time);  // For internal time-based manipulation of the objects
 private:
  // store a default shader for each object
  std::vector<std::pair<std::unique_ptr<object::Object>, Shader>> objects_;
  float last_time_;
  std::optional<size_t> selection_idx_ = std::nullopt;
  Shader default_shader_;
  Shader selection_shader_;
};

}  // namespace object_manager

#endif  // GLFW_TEST_OBJECT_MANAGER_H
