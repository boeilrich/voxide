#pragma once

#include <glm/glm.hpp>

namespace constants
{

// Camera

inline constexpr glm::vec3 WORLD_UP = {0.0F, 1.0F, 0.0F};
inline constexpr glm::vec3 FRONT = {0.0F, 0.0F, -1.0F};
inline constexpr glm::vec3 RIGHT = {1.0F, 0.0F, 0.0F};

inline constexpr float YAW = -90.0F;
inline constexpr float PITCH = 0.0F;
inline constexpr float FOVY = 90.0F;
inline constexpr float ASPECT_RATIO = 16.0F / 9.0F;
inline constexpr float LOOK_SENSITIVITY = 0.1F;
inline constexpr float NEAR_PLANE = 0.01F;
inline constexpr float FAR_PLANE = 1000.0F;

inline constexpr uint8_t CHUNK_SIZE_X = 32;
inline constexpr uint8_t CHUNK_SIZE_Y = 32;
inline constexpr uint8_t CHUNK_SIZE_Z = 32;

inline constexpr uint32_t CHUNK_SIZE = static_cast<std::uint32_t>(CHUNK_SIZE_X) *
                                       static_cast<std::uint32_t>(CHUNK_SIZE_Y) *
                                       static_cast<std::uint32_t>(CHUNK_SIZE_Z);

}  // namespace constants
