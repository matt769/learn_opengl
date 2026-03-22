#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <eigen3/Eigen/Core>
#include <eigen3/Eigen/Geometry>
#include <glm/glm.hpp>
#include <iostream>
#include <random>

#include "object_manager.h"
#include "shaders.h"
#include "shape.h"
#include "viewer.h"

// Provide a single point from which to call all input handling
struct Input {
  GLFWwindow* window;
  std::vector<std::function<void(double)>> scroll_callbacks;
  std::vector<std::function<void(double, double)>> mouse_callbacks;
  std::vector<std::function<void(int, int, int, int)>> key_callbacks;
  std::vector<std::function<void(int, int, int)>> mouse_button_callbacks;
  std::vector<std::function<void()>> remaining_input_processing_callbacks;
  bool wireframe_mode = false;
  Input(GLFWwindow* window) : window(window) {
    glfwSetWindowUserPointer(window, this);

    auto MouseCallback = [](GLFWwindow* window, double xpos, double ypos) -> void {
      static_cast<Input*>(glfwGetWindowUserPointer(window))->MouseCallback(xpos, ypos);
    };
    glfwSetCursorPosCallback(window, MouseCallback);

    auto ScrollCallback = [](GLFWwindow* window, double xoffset, double yoffset) -> void {
      static_cast<Input*>(glfwGetWindowUserPointer(window))->ScrollCallback(xoffset, yoffset);
    };
    glfwSetScrollCallback(window, ScrollCallback);

    auto KeyCallback = [](GLFWwindow* window, int key, int scancode, int action, int mods) {
      static_cast<Input*>(glfwGetWindowUserPointer(window))->KeyCallback(key, scancode, action, mods);
    };
    glfwSetKeyCallback(window, KeyCallback);

    auto MouseButtonCallback = [](GLFWwindow* window, int key, int action, int mods) {
      static_cast<Input*>(glfwGetWindowUserPointer(window))->MouseButtonCallback(key, action, mods);
    };
    glfwSetMouseButtonCallback(window, MouseButtonCallback);
  }
  void AddScrollCallback(const std::function<void(double)>& callback) { scroll_callbacks.push_back(callback); }
  void AddMouseCallback(const std::function<void(double, double)>& callback) { mouse_callbacks.push_back(callback); }
  void AddKeyCallback(const std::function<void(int, int, int, int)>& callback) { key_callbacks.push_back(callback); }
  void AddMouseButtonCallback(const std::function<void(int, int, int)>& callback) {
    mouse_button_callbacks.push_back(callback);
  }
  void AddRemainingInputProcessingCallback(const std::function<void()>& callback) {
    remaining_input_processing_callbacks.push_back(callback);
  }
  void ScrollCallback(double /* xoffset */, double yoffset) const {
    for (auto& callback : scroll_callbacks) {
      callback(yoffset);
    }
  }
  void MouseCallback(double xpos, double ypos) const {
    for (auto& callback : mouse_callbacks) {
      callback(xpos, ypos);
    }
  }
  void MouseButtonCallback(int button, int action, int mods) const {
    for (auto& callback : mouse_button_callbacks) {
      callback(button, action, mods);
    }
  }
  void KeyCallback(int key, int scancode, int action, int mods) {
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
      wireframe_mode = !wireframe_mode;
      if (wireframe_mode) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
      } else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
      }
    }
    for (auto& callback : key_callbacks) {
      callback(key, scancode, action, mods);
    }
  }
  void ProcessInput() const {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(window, true);
    }
    for (auto& callback : remaining_input_processing_callbacks) {
      callback();
    }
  }
};

class ViewerController {
 public:
  ViewerController(Input& input, viewer::Viewer& viewer) : input_(input), viewer_(viewer) {
    t_last_frame = glfwGetTime();
    input_.AddScrollCallback([this](double yoffset) { this->ScrollCallback(yoffset); });
    input_.AddMouseButtonCallback(
        [this](int button, int action, int mods) { this->MouseButtonCallback(button, action, mods); });
    input_.AddRemainingInputProcessingCallback([this]() { this->ProcessInput(); });
  }
  void ScrollCallback(double yoffset) { scroll_accumulated_change_ += yoffset; }
  void MouseButtonCallback(int button, int action, int mods) {
    // when button first pressed, record current position
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
      glfwGetCursorPos(input_.window, &ref_mouse_x_, &ref_mouse_y_);
    }
  }
  void ProcessInput() {
    const float t_frame = glfwGetTime();
    const auto delta_time = t_frame - t_last_frame;
    t_last_frame = t_frame;

    if (glfwGetMouseButton(input_.window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
      double mouse_x, mouse_y;
      glfwGetCursorPos(input_.window, &mouse_x, &mouse_y);
      const double mouse_dx = ref_mouse_x_ - mouse_x;
      const double mouse_dy = ref_mouse_y_ - mouse_y;
      if (mouse_dx != 0.0 || mouse_dy != 0.0) {
        constexpr float sensitivity = 0.001f;
        const float yaw = mouse_dx * sensitivity;
        const float pitch = std::clamp(mouse_dy * sensitivity, -M_PI / 3, M_PI / 3);

        // and apply the new orientation in world frame
        Eigen::AngleAxisf ry(-yaw,
                             Eigen::Vector3f::UnitY());  // for openGL frame yaw (from viewer perspective) is around Y
        Eigen::AngleAxisf rp(-pitch, Eigen::Vector3f::UnitX());  // and pitch is around X
        // Use world frame Y axis for yaw (but we only change orientation so position is not affected)
        viewer_.ChangeOrientationExtrinsic(ry.toRotationMatrix());
        // And camera's X axis for pitch, so should behave like a 'normal' camera (or how a camera is normally use)
        viewer_.ChangeOrientationIntrinsic(rp.toRotationMatrix());
        ref_mouse_x_ = mouse_x;
        ref_mouse_y_ = mouse_y;
      }
    }

    // we interpret the scroll quantity as if it's degrees
    fov += scroll_accumulated_change_ * M_PI / 180.0f;
    scroll_accumulated_change_ = 0;

    if (fov < min_fov) {
      fov = min_fov;
    }
    if (fov > max_fov) {
      fov = max_fov;
    }

    // Then handle current state
    Eigen::Vector3f camera_position_change = Eigen::Vector3f::Zero();
    const float camera_speed = 2.5f * delta_time;

    if (glfwGetKey(input_.window, GLFW_KEY_W) == GLFW_PRESS) {
      camera_position_change.y() += camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_S) == GLFW_PRESS) {
      camera_position_change.y() -= camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_A) == GLFW_PRESS) {
      camera_position_change.x() -= camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_D) == GLFW_PRESS) {
      camera_position_change.x() += camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_Q) == GLFW_PRESS) {
      camera_position_change.z() -= camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_E) == GLFW_PRESS) {
      camera_position_change.z() += camera_speed;
    }
    // apply the translation in the camera frame
    viewer_.ChangePositionIntrinsic(camera_position_change);
  }
  Input& input_;
  viewer::Viewer& viewer_;
  float min_fov = 1.0 * M_PI / 180.0f;
  float max_fov = 45.0 * M_PI / 180.0f;
  float fov = max_fov;
  float t_last_frame;
  float GetFieldOfView() const { return fov; }
  double scroll_accumulated_change_ = 0;
  double ref_mouse_x_, ref_mouse_y_;
};

// Veeeeeery similar to ViewerController!
class ObjectController {
 public:
  ObjectController(Input& input) : input_(input), shape_(nullptr) {
    t_last_frame_ = glfwGetTime();
    input_.AddMouseButtonCallback(
        [this](int button, int action, int mods) { this->MouseButtonCallback(button, action, mods); });
    input_.AddRemainingInputProcessingCallback([this]() { this->ProcessInput(); });
  }
  void SetObject(object::Object* shape) { shape_ = shape; }
  void MouseButtonCallback(int button, int action, int mods) {
    // when button first pressed, record current position
    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
      glfwGetCursorPos(input_.window, &ref_mouse_x_, &ref_mouse_y_);
    }
  }
  void ProcessInput() {
    const float t_frame = glfwGetTime();
    const auto delta_time = t_frame - t_last_frame_;
    t_last_frame_ = t_frame;

    if (!shape_) {
      return;
    }

    // First handle input that we've saved/accumulated in Input from callbacks
    if (glfwGetMouseButton(input_.window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
      double mouse_x, mouse_y;
      glfwGetCursorPos(input_.window, &mouse_x, &mouse_y);
      double mouse_dx = ref_mouse_x_ - mouse_x;
      double mouse_dy = ref_mouse_y_ - mouse_y;
      if (mouse_dx != 0.0 || mouse_dy != 0.0) {
        constexpr float sensitivity = 0.001f;
        const float yaw = mouse_dx * sensitivity;
        const float pitch = mouse_dy * sensitivity;

        // and apply the new orientation in world frame
        Eigen::AngleAxisf ry(-yaw,
                             Eigen::Vector3f::UnitY());  // for openGL frame yaw (from viewer perspective) is around Y
        Eigen::AngleAxisf rp(-pitch, Eigen::Vector3f::UnitX());  // and pitch is around X
        // Perhaps this should really be applied in the camera frame since that's the reference viewpoint
        //  in which the mouse movements can be interpreted as yaw and pitch
        // But that's something for another day
        // TODO move the mouse around a bit, suddenly seem to get some scaling change - investigate
        shape_->ChangeOrientationExtrinsic((rp * ry).toRotationMatrix());
        ref_mouse_x_ = mouse_x;
        ref_mouse_y_ = mouse_y;
      }
    }

    // Then handle current state
    Eigen::Vector3f shape_position_change = Eigen::Vector3f::Zero();
    const float camera_speed = 2.5f * delta_time;
    if (glfwGetKey(input_.window, GLFW_KEY_I) == GLFW_PRESS) {
      shape_position_change.y() += camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_K) == GLFW_PRESS) {
      shape_position_change.y() -= camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_J) == GLFW_PRESS) {
      shape_position_change.x() -= camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_L) == GLFW_PRESS) {
      shape_position_change.x() += camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_U) == GLFW_PRESS) {
      shape_position_change.z() -= camera_speed;
    }
    if (glfwGetKey(input_.window, GLFW_KEY_O) == GLFW_PRESS) {
      shape_position_change.z() += camera_speed;
    }
    // apply the translation in the world frame
    shape_->ChangePositionExtrinsic(shape_position_change);

    Eigen::Vector3f scale_change = Eigen::Vector3f::Zero();
    bool left_shift_on = glfwGetKey(input_.window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;
    bool left_ctrl_on = glfwGetKey(input_.window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS;
    if (!left_shift_on && !left_ctrl_on && glfwGetKey(input_.window, GLFW_KEY_N) == GLFW_PRESS) {
      scale_change.y() += camera_speed;
    }
    if (!left_shift_on && !left_ctrl_on && glfwGetKey(input_.window, GLFW_KEY_M) == GLFW_PRESS) {
      scale_change.y() -= camera_speed;
    }
    if (left_shift_on && !left_ctrl_on && glfwGetKey(input_.window, GLFW_KEY_N) == GLFW_PRESS) {
      scale_change.x() += camera_speed;
    }
    if (left_shift_on && !left_ctrl_on && glfwGetKey(input_.window, GLFW_KEY_M) == GLFW_PRESS) {
      scale_change.x() -= camera_speed;
    }
    if (!left_shift_on && left_ctrl_on && glfwGetKey(input_.window, GLFW_KEY_N) == GLFW_PRESS) {
      scale_change.z() += camera_speed;
    }
    if (!left_shift_on && left_ctrl_on && glfwGetKey(input_.window, GLFW_KEY_M) == GLFW_PRESS) {
      scale_change.z() -= camera_speed;
    }
    shape_->ChangeScale(scale_change);
  }
  Input& input_;
  float t_last_frame_;
  object::Object* shape_;
  double ref_mouse_x_, ref_mouse_y_;
};

// really need to be able to label everything and then select it later
class ObjectManagerController {
 public:
  ObjectManagerController(Input& input, object_manager::ObjectManager& object_manager,
                          ObjectController& object_controller)
      : input_(input), object_manager_(object_manager), object_controller_(object_controller) {
    input_.AddKeyCallback(
        [this](int key, int scancode, int action, int mods) { this->KeyCallback(key, scancode, action, mods); });
  }
  void KeyCallback(int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_C && action == GLFW_PRESS) {
      object_manager_.AddObject(object_manager::ObjectName::CUBOID);
    }
    if (key == GLFW_KEY_P && action == GLFW_PRESS) {
      object_manager_.AddObject(object_manager::ObjectName::PYRAMIDAL);
    }
    if (key == GLFW_KEY_F && action == GLFW_PRESS) {
      object_manager_.AddObject(object_manager::ObjectName::COORDINATE_FRAME);
    }
    if (key == GLFW_KEY_Y && action == GLFW_PRESS) {
      object_manager_.AddObject(object_manager::ObjectName::CYLINDRICAL);
    }
    if (key == GLFW_KEY_H && action == GLFW_PRESS) {
      object_manager_.CycleSelection();
      object_controller_.SetObject(object_manager_.GetSelectedObject());
    }
  }
  Input& input_;
  object_manager::ObjectManager& object_manager_;
  ObjectController& object_controller_;
};

class ObjectTrajectory {
 public:
  ObjectTrajectory(object::Object* obj, const Eigen::Vector3f& reference_position,
                   const Eigen::Quaternionf& reference_orientation, const float start_time,
                   const Eigen::Vector3f& orbit_axis, const float orbit_rate, const float orbit_radius)
      : obj_(obj),
        reference_position_(reference_position),
        reference_orientation_(reference_orientation),
        start_time_(start_time),
        orbit_axis_(orbit_axis.normalized()),
        orbit_radius_(orbit_radius),
        orbit_rate_(orbit_rate) {
    // find rotation to go from Z axis to orbit axis
    //  (this isn't entirely complete axis alone doesn't fully define an orientation, but good enough)
    const float angle_between = std::acos(Eigen::Vector3f::UnitZ().dot(orbit_axis_));
    const Eigen::Vector3f common_perp_vector = Eigen::Vector3f::UnitZ().cross(orbit_axis_);
    to_world_frame_ = Eigen::AngleAxisf(angle_between, common_perp_vector);
    // the orientation wrt world frame does not change
    //  i.e. we don't keep a constant orientation wrt to the orbit centre (as might be expected)
    obj_->SetOrientation(reference_orientation);
  }
  void UpdateObject(const float time) {
    // calculate the orbit point in some local frame where orbital plane is XY and rotation axis is +Z
    const float dt = time - start_time_;
    const float orbit_angle = dt * orbit_rate_;
    const Eigen::Vector3f orbit_position(orbit_radius_ * std::cos(orbit_angle), orbit_radius_ * std::sin(orbit_angle),
                                         0.0f);
    const Eigen::Vector3f world_frame_orientation_orbit_position = to_world_frame_.toRotationMatrix() * orbit_position;
    const Eigen::Vector3f world_frame_position = reference_position_ + world_frame_orientation_orbit_position;

    obj_->SetPosition(world_frame_position);
  }

 private:
  object::Object* obj_;
  Eigen::Vector3f reference_position_;
  Eigen::Quaternionf reference_orientation_;
  const float start_time_;
  Eigen::Vector3f orbit_axis_;
  float orbit_rate_;
  float orbit_radius_;
  float last_time_;
  Eigen::AngleAxisf to_world_frame_;
};

float RandBetween(const float min, const float max) {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_real_distribution<float> dist(min, max);
  return dist(gen);
}

void FramebufferSizeCallback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }

int main() {
  // ***** GFLW SETUP *****
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", nullptr, nullptr);
  if (window == nullptr) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  // initialize GLAD before we call any OpenGL function
  if (!gladLoadGL(glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  glfwSwapInterval(1);
  glViewport(0, 0, 800, 600);
  // register the callback functions after we've created the window and before the render loop is initiated.
  glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);
  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  glEnable(GL_DEPTH_TEST);

  // ***** SHADER LOADING *****
  const Eigen::Vector3f green{0.0, 1.0, 0.0};
  const Eigen::Vector3f red{1.0, 0.0, 0.0};
  const Eigen::Vector3f white{1.0, 1.0, 1.0};
  const std::filesystem::path shaders_directory(LEARN_GLFW_SHADERS_DIR);
  const std::filesystem::path vs_path(shaders_directory / "shader.vs");
  const std::filesystem::path fs_path(shaders_directory / "shader.fs");
  const auto shader_highlight = ShaderBuilder(vs_path, fs_path);
  shader_highlight.use();
  shader_highlight.setUniform("ObjectColour", red);

  // const auto shader_highlight = ShaderBuilder(vs_path, fs_path);
  // shader_highlight.use();
  // shader_highlight.setUniform("ObjectColour", green);

  const auto shader = ShaderBuilder(shaders_directory / "basic_lighting.vs", shaders_directory / "basic_lighting.fs");
  shader.use();
  shader.setUniform("ObjectColour", green);
  Eigen::Vector3f light_position{1.2f, 1.0f, 2.0f};
  shader.setUniform("LightPosition", light_position);
  shader.setUniform("LightColour", white);

  const auto shader_light = ShaderBuilder(vs_path, fs_path);
  shader_light.use();
  shader_light.setUniform("ObjectColour", white);

  const auto shader_coords =
      ShaderBuilder(shaders_directory / "shader_coord.vs", shaders_directory / "shader_coord.fs");

  // **** CREATE INPUT HANDLING, OBJECTS, CONTROLLERS ****
  // Now the user has to create any shapes (e.g.press 'c' for cube)

  Input input(window);
  object_manager::ObjectManager object_manager(shader, shader_highlight);
  viewer::Viewer viewer;
  viewer.SetPosition(Eigen::Vector3f::UnitZ() * 6.0f);

  ViewerController viewer_controller(input, viewer);
  ObjectController object_controller(input);
  ObjectManagerController object_manager_controller(input, object_manager, object_controller);

  shape::Cuboid light;
  light.SetPosition(light_position);
  light.SetScale({0.2, 0.2, 0.2});

  const shape::CoordinateFrame world_frame;  // keep fixed as global reference
  // Demo
  object_manager.AddObject(object_manager::ObjectName::CUBOID);
  object_manager.AddObject(object_manager::ObjectName::PYRAMIDAL);
  object_manager.AddObject(object_manager::ObjectName::CYLINDRICAL);
  object_manager.AddObject(object_manager::ObjectName::CUBOID);
  object_manager.AddObject(object_manager::ObjectName::PYRAMIDAL);

  object_manager.GetObject(0)->SetPosition(Eigen::Vector3f(2.0, 2.0, 2.0));
  object_manager.GetObject(0)->RotateOverTime(Eigen::AngleAxisf(1.0f, Eigen::Vector3f(1.0, 1.0, 0.0).normalized()));

  object_manager.GetObject(1)->SetPosition(Eigen::Vector3f(-2.0, -2.0, -2.0));
  object_manager.GetObject(1)->RotateOverTime(Eigen::AngleAxisf(1.0f, Eigen::Vector3f(0.0, 1.0, 1.0).normalized()));

  object_manager.GetObject(2)->SetPosition(Eigen::Vector3f(-4.0, 4.0, -1.0));
  object_manager.GetObject(2)->RotateOverTime(Eigen::AngleAxisf(1.0f, Eigen::Vector3f(1.0, 0.0, 1.0).normalized()));

  object_manager.GetObject(3)->RotateOverTime(Eigen::AngleAxisf(1.0f, Eigen::Vector3f(-1.0, -1.0, -1.0).normalized()));

  const float start_time = glfwGetTime();
  ObjectTrajectory ot1(object_manager.GetObject(3), Eigen::Vector3f(1, 1, 0), Eigen::Quaternionf::Identity(),
                       start_time, Eigen::Vector3f(1.0f, 1.0f, 1.0f).normalized(), M_PI / 2.0f, 3.0f);
  ObjectTrajectory ot2(object_manager.GetObject(4), Eigen::Vector3f(-1, -2, -2), Eigen::Quaternionf::Identity(),
                       start_time, Eigen::Vector3f(0.2f, 0.2f, 1.0f).normalized(), -M_PI / 4.0f, 5.0f);

  // **** MAIN LOOP ****

  while (!glfwWindowShouldClose(window)) {
    const float time = glfwGetTime();

    // HANDLE INPUT AND UPDATE OBJECTS
    input.ProcessInput();

    ot1.UpdateObject(time);
    ot2.UpdateObject(time);

    // UPDATE VIEW / PROJECTION MATRICES
    Eigen::Matrix4f view = viewer.GetViewMatrix();  // T_camera_world
    Eigen::Matrix4f projection =
        viewer.GetProjectionMatrix(viewer_controller.GetFieldOfView(), (float)800 / (float)600, 0.1f, 100.0f);

    shader.use();
    shader.setUniform("view", view);
    shader.setUniform("projection", projection);
    // should highlight be a property of an object?
    shader_highlight.use();
    shader_highlight.setUniform("view", view);
    shader_highlight.setUniform("projection", projection);
    shader_highlight.setUniform("ViewPosition", viewer.GetPosition());

    shader_light.use();
    shader_light.setUniform("view", view);
    shader_light.setUniform("projection", projection);

    shader_coords.use();
    shader_coords.setUniform("view", view);
    shader_coords.setUniform("projection", projection);
    // DRAW EVERYTHING

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    object_manager.SetTime(time);
    object_manager.Draw();
    light.Draw(shader_light);
    world_frame.Draw(shader_coords);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}