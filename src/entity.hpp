#pragma once

#include <atomic>
#include <cstdint>

#include <glm/glm.hpp>

class Entity
{
  protected:
    static inline std::atomic<std::uint64_t> entity_id_counter_{0};

    std::uint64_t entity_id_ = entity_id_counter_.fetch_add(1, std::memory_order_relaxed);

    glm::vec3 position_ = {0.0F, 0.0F, 0.0F};
    float yaw_ = 0.0, pitch_ = 0.0;

  public:
    Entity() = default;
    virtual ~Entity() = default;

    Entity(const Entity&) = default;
    Entity(Entity&&) = delete;
    auto operator=(const Entity&) -> Entity& = default;
    auto operator=(Entity&&) -> Entity& = delete;

    virtual void tick(double delta_time) = 0;

    [[nodiscard]] auto getID() const noexcept -> std::uint64_t;

    [[nodiscard]] auto getPosition() const noexcept -> glm::vec3;
    void setPosition(glm::vec3 position) noexcept;

    [[nodiscard]] auto getYaw() const noexcept -> float;
    void setYaw(float yaw) noexcept;

    [[nodiscard]] auto getPitch() const noexcept -> float;
    void setPitch(float pitch) noexcept;
};
