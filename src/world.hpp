#pragma once

#include <cstdint>
#include <optional>
#include <queue>
#include <unordered_map>

#include <noise/FastNoiseLite.h>

#include "chunk.hpp"
#include "coordinates.hpp"
#include "player.hpp"

enum class WorldEventType : std::uint8_t {
    ChunkLoaded,
    ChunkUnloaded,
    ChunkDirty,
};

using WorldEvent = struct WorldEvent {
    WorldEventType type;
    std::uint64_t hash;
    ChunkPosition position;
};

class World
{
  private:
    int seed_ = 0;
    FastNoiseLite noise_generator_;

    std::unordered_map<std::uint64_t, std::unique_ptr<Chunk>> loaded_chunks_;
    std::queue<WorldEvent> events_;

    std::unique_ptr<Player> local_player_;

    [[nodiscard]] auto isChunkLoaded(ChunkPosition position) const noexcept -> bool;
    void initializeNoiseGenerator();

  public:
    explicit World(int seed = 0);
    ~World() = default;

    // disable copying
    World(const World&) = delete;
    auto operator=(const World&) -> World& = delete;

    // enable moving
    World(World&&) noexcept = delete;
    auto operator=(World&&) noexcept -> World& = delete;

    void tick();

    [[nodiscard]] auto tryGetBlock(WorldPosition position) const noexcept -> std::optional<Block>;

    auto trySetBlock(WorldPosition position, Block block) noexcept -> bool;

    [[nodiscard]] auto tryGetChunk(ChunkPosition position) const -> Chunk*;

    [[nodiscard]] auto getSeed() const noexcept -> int;
    void setSeed(int seed) noexcept;

    auto getLocalPlayer() noexcept -> Player*;

    auto getEvents() -> std::queue<WorldEvent>&;

    auto generateChunk(ChunkPosition position) -> Chunk&;
    void generateArea(ChunkPosition center, int x_radius, int y_radius, int z_radius);
};
