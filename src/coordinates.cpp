
#include "coordinates.hpp"

auto ChunkLocalPosition::from(int x, int y, int z) noexcept -> ChunkLocalPosition
{
    assert(x >= 0 && x < constants::CHUNK_SIZE_X && "ChunkLocalPosition x out of range");
    assert(y >= 0 && y < constants::CHUNK_SIZE_Y && "ChunkLocalPosition y out of range");
    assert(z >= 0 && z < constants::CHUNK_SIZE_Z && "ChunkLocalPosition z out of range");
    return ChunkLocalPosition{static_cast<std::uint8_t>(x), static_cast<std::uint8_t>(y), static_cast<std::uint8_t>(z)};
}

auto ChunkLocalPosition::from_vec(glm::vec3 pos) noexcept -> ChunkLocalPosition
{
    assert(pos.x >= 0 && pos.x < constants::CHUNK_SIZE_X && "ChunkLocalPosition x out of range");
    assert(pos.y >= 0 && pos.y < constants::CHUNK_SIZE_Y && "ChunkLocalPosition y out of range");
    assert(pos.z >= 0 && pos.z < constants::CHUNK_SIZE_Z && "ChunkLocalPosition z out of range");
    return ChunkLocalPosition{static_cast<std::uint8_t>(pos.x), static_cast<std::uint8_t>(pos.y),
                              static_cast<std::uint8_t>(pos.z)};
}

auto ChunkLocalPosition::from_index(std::uint16_t index) noexcept -> ChunkLocalPosition
{
    assert(index < constants::CHUNK_SIZE_X * constants::CHUNK_SIZE_Y * constants::CHUNK_SIZE_Z &&
           "ChunkLocalPosition index out of range");

    constexpr std::uint16_t stride = constants::CHUNK_SIZE_Y * constants::CHUNK_SIZE_Z;
    const std::uint16_t remainder = index % stride;

    return ChunkLocalPosition{static_cast<std::uint8_t>(index / stride),
                              static_cast<std::uint8_t>(remainder / constants::CHUNK_SIZE_Z),
                              static_cast<std::uint8_t>(remainder % constants::CHUNK_SIZE_Z)};
}

auto ChunkLocalPosition::to_index() const noexcept -> std::uint16_t
{
    constexpr std::uint16_t stride = constants::CHUNK_SIZE_Y * constants::CHUNK_SIZE_Z;
    return static_cast<std::uint16_t>(x_ * stride + y_ * constants::CHUNK_SIZE_Z + z_);
}

auto ChunkPosition::from(int x, int y, int z) noexcept -> ChunkPosition
{
    return ChunkPosition{static_cast<std::int64_t>(x), static_cast<std::int64_t>(y), static_cast<std::int64_t>(z)};
}
