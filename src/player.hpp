#pragma once

#include <optional>

#include "camera.hpp"
#include "entity.hpp"

class Player : Entity
{
  private:
    bool is_local_ = false;
    std::optional<Camera> camera_;

  public:
    explicit Player(bool local = false);

    [[nodiscard]] auto isLocal() const noexcept -> bool;
    [[nodiscard]] auto getCamera() noexcept -> Camera*;

    void tick(double delta_time) override;
};
