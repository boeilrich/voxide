#pragma once

#include <cstdint>

#include <glm/glm.hpp>

#include "block.hpp"
#include "chunk_mesh.hpp"
#include "constants.hpp"
#include "coordinates.hpp"

class Chunk
{
  private:
    ChunkPosition position_;
    bool is_dirty_ = true;

    std::unique_ptr<std::array<Block, constants::CHUNK_SIZE>> blocks_ = nullptr;
    std::uint16_t air_block_count_ = constants::CHUNK_SIZE;

    void initializeBlockArray();

  public:
    Chunk(ChunkPosition position) : position_(position) {};
    ~Chunk() = default;

    // disable copying
    Chunk(const Chunk&) = delete;
    auto operator=(const Chunk&) -> Chunk& = delete;

    // enable moving
    Chunk(Chunk&&) noexcept = default;
    auto operator=(Chunk&&) noexcept -> Chunk& = default;

    [[nodiscard]] auto getBlockAt(ChunkLocalPosition position) const noexcept -> Block;
    void setBlockAt(ChunkLocalPosition position, Block block, bool supress_dirty = false);

    [[nodiscard]] auto getPosition() const noexcept -> ChunkPosition;

    static auto calculateHash(const ChunkPosition& position) noexcept -> std::uint64_t;
    [[nodiscard]] auto getHash() const noexcept -> std::uint64_t;

    [[nodiscard]] auto isDirty() const noexcept -> bool;
    void setDirty(bool dirty) noexcept;

    [[nodiscard]] auto isEmpty() const noexcept -> bool;
};
