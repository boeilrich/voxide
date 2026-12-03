#pragma once

#include <glm/glm.hpp>

#include "constants.hpp"

class Camera
{
  private:
    glm::vec3 position_;
    float yaw_ = constants::YAW;
    float pitch_ = constants::PITCH;

    float fovy_ = constants::FOVY;
    float aspect_ratio_ = constants::ASPECT_RATIO;

    float look_sensitivity_ = constants::LOOK_SENSITIVITY;

    glm::vec3 up_ = constants::WORLD_UP;
    glm::vec3 front_ = constants::FRONT;
    glm::vec3 right_ = constants::RIGHT;

    void updateDirectionVectors() noexcept;

  public:
    explicit Camera(glm::vec3 position, glm::vec2 angles = {constants::YAW, constants::PITCH},
                    float fovy = constants::FOVY, float aspect_ratio = constants::ASPECT_RATIO) noexcept;

    explicit Camera(glm::vec3 position, float yaw = constants::YAW, float pitch = constants::PITCH,
                    float fovy = constants::FOVY, float aspect_ratio = constants::ASPECT_RATIO) noexcept;

    Camera() = delete;
    ~Camera();

    // disable copying
    Camera(const Camera&) = delete;
    auto operator=(const Camera&) -> Camera& = delete;

    // enable cheap moving
    Camera(Camera&&) noexcept = default;
    auto operator=(Camera&&) noexcept -> Camera& = default;

    void handleLookInput(float xoffset, float yoffset, bool constrain_pitch) noexcept;

    void setPosition(glm::vec3 position) noexcept;
    void setYaw(float yaw) noexcept;
    void setPitch(float pitch) noexcept;
    void setAspectRatio(float aspect_ratio) noexcept;
    void setLookSensitivity(float look_sensitivity) noexcept;

    [[nodiscard]] auto getPosition() const noexcept -> glm::vec3;
    [[nodiscard]] auto getYaw() const noexcept -> float;
    [[nodiscard]] auto getPitch() const noexcept -> float;
    [[nodiscard]] auto getFrontVector() const noexcept -> glm::vec3;
    [[nodiscard]] auto getUpVector() const noexcept -> glm::vec3;
    [[nodiscard]] auto getRightVector() const noexcept -> glm::vec3;
    [[nodiscard]] auto getAspectRatio() const noexcept -> float;
    [[nodiscard]] auto getLookSensitivity() const noexcept -> float;
    [[nodiscard]] auto getViewMatrix() const noexcept -> glm::mat4;
    [[nodiscard]] auto getProjectionMatrix() const noexcept -> glm::mat4;
};
