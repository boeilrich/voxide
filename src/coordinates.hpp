#pragma once

#include <cassert>
#include <cstdint>

#include <glm/vec3.hpp>

#include "constants.hpp"

class ChunkLocalPosition
{
  public:
    [[nodiscard]] static auto from(int x, int y, int z) noexcept -> ChunkLocalPosition;
    [[nodiscard]] static auto from_vec(glm::vec3 pos) noexcept -> ChunkLocalPosition;
    [[nodiscard]] static auto from_index(std::uint16_t index) noexcept -> ChunkLocalPosition;

    [[nodiscard]] auto x() const noexcept -> std::uint8_t
    {
        return x_;
    }
    [[nodiscard]] auto y() const noexcept -> std::uint8_t
    {
        return y_;
    }
    [[nodiscard]] auto z() const noexcept -> std::uint8_t
    {
        return z_;
    }

    [[nodiscard]] auto to_index() const noexcept -> std::uint16_t;

    [[nodiscard]] auto operator==(const ChunkLocalPosition&) const noexcept -> bool = default;

  private:
    ChunkLocalPosition(std::uint8_t x, std::uint8_t y, std::uint8_t z) noexcept : x_{x}, y_{y}, z_{z}
    {
    }
    std::uint8_t x_, y_, z_;
};

class ChunkPosition
{
  public:
    [[nodiscard]] static auto from(int x, int y, int z) noexcept -> ChunkPosition;
    [[nodiscard]] static auto from_vec(glm::vec3 pos) noexcept -> ChunkPosition;
    [[nodiscard]] static auto from_index(std::uint16_t index) noexcept -> ChunkPosition;

    [[nodiscard]] auto x() const noexcept -> std::int64_t
    {
        return x_;
    }
    [[nodiscard]] auto y() const noexcept -> std::int64_t
    {
        return y_;
    }
    [[nodiscard]] auto z() const noexcept -> std::int64_t
    {
        return z_;
    }

    [[nodiscard]] auto operator==(const ChunkPosition&) const noexcept -> bool = default;

  private:
    ChunkPosition(std::int64_t x, std::int64_t y, std::int64_t z) noexcept : x_{x}, y_{y}, z_{z}
    {
    }
    std::int64_t x_, y_, z_;
};

// struct ChunkPosition {
//     int32_t x, y, z;
//
//     [[nodiscard]] auto operator+(const ChunkPosition& other) const noexcept -> ChunkPosition
//     {
//         return ChunkPosition{.x = this->x + other.x, .y = this->y + other.y, .z = this->z + other.z};
//     }
//
//     [[nodiscard]] auto operator-(const ChunkPosition& other) const noexcept -> ChunkPosition
//     {
//         return ChunkPosition{.x = this->x - other.x, .y = this->y - other.y, .z = this->z - other.z};
//     }
//
//     [[nodiscard]] auto operator==(const ChunkPosition& other) const noexcept -> bool
//     {
//         return this->x == other.x && this->y == other.y && this->z == other.z;
//     }
//
//     [[nodiscard]] auto operator!=(const ChunkPosition& other) const noexcept -> bool
//     {
//         return !(*this == other);
//     }
// };

class WorldPosition
{
  public:
    [[nodiscard]] static auto from(int x, int y, int z) noexcept -> WorldPosition;
    [[nodiscard]] static auto from_vec(glm::vec3 pos) noexcept -> WorldPosition;
    [[nodiscard]] static auto from_index(std::uint16_t index) noexcept -> WorldPosition;

    [[nodiscard]] auto x() const noexcept -> std::int64_t
    {
        return x_;
    }
    [[nodiscard]] auto y() const noexcept -> std::int64_t
    {
        return y_;
    }
    [[nodiscard]] auto z() const noexcept -> std::int64_t
    {
        return z_;
    }

    [[nodiscard]] auto operator==(const WorldPosition&) const noexcept -> bool = default;

  private:
    std::int64_t x_, y_, z_;
};

// struct WorldPosition {
//     int32_t x, y, z;
//
//     [[nodiscard]] auto operator==(const WorldPosition& other) const noexcept -> bool
//     {
//         return this->x == other.x && this->y == other.y && this->z == other.z;
//     }
//
//     [[nodiscard]] auto operator!=(const WorldPosition& other) const noexcept -> bool
//     {
//         return !(*this == other);
//     }
//
//     [[nodiscard]] auto operator+(const WorldPosition& other) const noexcept -> WorldPosition
//     {
//         return WorldPosition{.x = this->x + other.x, .y = this->y + other.y, .z = this->z + other.z};
//     }
//
//     [[nodiscard]] auto operator-(const WorldPosition& other) const noexcept -> WorldPosition
//     {
//         return WorldPosition{.x = this->x - other.x, .y = this->y - other.y, .z = this->z - other.z};
//     }
//
//     [[nodiscard]] auto from_vec3(const glm::vec3& vec) noexcept -> WorldPosition
//     {
//         return WorldPosition{.x = static_cast<int32_t>(std::floor(vec.x)),
//                              .y = static_cast<int32_t>(std::floor(vec.y)),
//                              .z = static_cast<int32_t>(std::floor(vec.z))};
//     }
// };

namespace Coords
{
[[nodiscard]] inline auto floor_div(int32_t first, int32_t second) noexcept -> int32_t
{
    return (first / second) - (first % second != 0 && (first ^ second) < 0);
}

[[nodiscard]] inline auto floor_mod(int32_t first, int32_t second) noexcept -> int32_t
{
    return first - (floor_div(first, second) * second);
}

[[nodiscard]] inline auto world_to_chunk(const WorldPosition& position) noexcept -> ChunkPosition
{
    return ChunkPosition{.x = floor_div(position.x, constants::CHUNK_SIZE_X),
                         .y = floor_div(position.y, constants::CHUNK_SIZE_Y),
                         .z = floor_div(position.z, constants::CHUNK_SIZE_Z)};
}

[[nodiscard]] inline auto world_to_local(const WorldPosition& position) noexcept -> ChunkLocalPosition
{
    return ChunkLocalPosition::from(floor_mod(position.x, constants::CHUNK_SIZE_X),
                                    floor_mod(position.y, constants::CHUNK_SIZE_Y),
                                    floor_mod(position.z, constants::CHUNK_SIZE_Z));
}

[[nodiscard]] inline auto to_world(const ChunkPosition& chunk_position,
                                   const ChunkLocalPosition& local_position) noexcept -> WorldPosition
{
    return WorldPosition{.x = (chunk_position.x * constants::CHUNK_SIZE_X) + static_cast<int32_t>(local_position.x),
                         .y = (chunk_position.y * constants::CHUNK_SIZE_Y) + static_cast<int32_t>(local_position.y),
                         .z = (chunk_position.z * constants::CHUNK_SIZE_Z) + static_cast<int32_t>(local_position.z)};
}

[[nodiscard]] inline auto chunk_origin(const ChunkPosition& position) noexcept -> WorldPosition
{
    return WorldPosition{.x = position.x * constants::CHUNK_SIZE_X,
                         .y = position.y * constants::CHUNK_SIZE_Y,
                         .z = position.z * constants::CHUNK_SIZE_Z};
}

}  // namespace Coords
