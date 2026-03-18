//
// Created by matt on 04/03/2026.
//

#include "object_manager.h"

#include "shape.h"

namespace object_manager {

ObjectManager::ObjectManager(Shader default_shader, Shader selection_shader)
    : default_shader_(default_shader), selection_shader_(selection_shader) {}

void ObjectManager::Draw() const {
  for (size_t i = 0; i < objects_.size(); ++i) {
    const auto& [obj, shader] = objects_[i];
    if (selection_idx_.has_value() && i == selection_idx_.value()) {
      obj->Draw(selection_shader_);
    } else {
      obj->Draw(shader);
    }
  }
}

void ObjectManager::AddObject(const ObjectName& object_name, const Shader& shader) {
  if (object_name == ObjectName::CUBOID) {
    objects_.emplace_back(std::make_unique<shape::Cuboid>(), shader);
  } else if (object_name == ObjectName::PYRAMIDAL) {
    objects_.emplace_back(std::make_unique<shape::Pyramid>(), shader);
  } else if (object_name == ObjectName::COORDINATE_FRAME) {
    objects_.emplace_back(std::make_unique<shape::CoordinateFrame>(), shader);
  } else if (object_name == ObjectName::CYLINDRICAL) {
    objects_.emplace_back(std::make_unique<shape::Cylinder>(), shader);
  }
}

void ObjectManager::AddObject(const ObjectName& object_name) { AddObject(object_name, default_shader_); }

size_t ObjectManager::ObjectCount() const { return objects_.size(); }

object::Object* ObjectManager::GetObject(const size_t idx) {
  if (idx < objects_.size()) {
    return objects_[idx].first.get();
  }
  return nullptr;
}
object::Object* ObjectManager::GetSelectedObject() {
  if (selection_idx_.has_value()) {
    return GetObject(selection_idx_.value());
  }
  return nullptr;
}

// void ObjectManager::SelectObject(const size_t idx) {
//     if (idx < objects_.size()) {
//         selection_idx_ = idx;
//         // selection_shader_ = shader;
//     } else {
//         selection_idx_ = std::nullopt;
//         // selection_shader_ = std::nullopt;
//     }
// }

void ObjectManager::CycleSelection() {
  if (objects_.empty()) {
    selection_idx_ = std::nullopt;
  } else {
    selection_idx_ = selection_idx_.has_value() ? selection_idx_.value() + 1 : 0;
    // selection_idx_ == objects_.size() is no selection
    if (selection_idx_.value() > objects_.size()) {
      selection_idx_ = 0;
    }
  }
}

void ObjectManager::SetTime(const float time) {
  last_time_ = time;  // not required?
  for (auto& [obj, s] : objects_) {
    obj->SetTime(time);
  }
}

// not required?
void ObjectManager::Update(const float time) {
  const float dt = time - last_time_;
  // TODO any updates
  last_time_ = time;
}

}  // namespace object_manager
