/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <cassert>

module realworld:simulation.tiles.Chunk_impl;
import :simulation.tiles.Chunk;
import :simulation.vegetation.BranchSerialized;

namespace rw {

Chunk::Chunk(ivec2 posCh, const u8* tiles, std::span<const u8> branchesSerialized)
    : Chunk(
          posCh, std::vector<u8>{tiles, tiles + k_chunkByteSize},
          std::vector<u8>{branchesSerialized.begin(), branchesSerialized.end()}
      ) {
}

Chunk::Chunk(ivec2 posCh, std::vector<u8>&& tiles, std::vector<u8>&& branchesSerialized)
    : m_posCh(posCh)
    , m_tiles(std::move(tiles))
    , m_branchesSerialized(std::move(branchesSerialized)) {
    assert(m_tiles.size() == k_chunkByteSize);
    assert((m_branchesSerialized.size() % sizeof(BranchSerialized)) == 0);
}

i32 Chunk::step() const {
    return ++m_stepsSinceLastOperation;
}

} // namespace rw
