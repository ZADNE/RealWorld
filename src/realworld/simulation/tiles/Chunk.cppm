/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:simulation.tiles.Chunk;
import std;
import glm;
import realworld.constants;

export namespace rw {

/**
 * @brief Represents a square of tiles and vegetation belonging to it.
 *
 * All chunks have the dimensions of ChunkTi constant. The number of branches
 * per chunk varies.
 *
 * A tile is defined by 4 values: block type, block variant, wall type and wall
 * variant. All 4 values are 16 bits.
 */
class Chunk {
public:
    /**
     * @brief Contructs chunk from raw bytes
     */
    Chunk(ivec2 posCh, const u8* tiles, std::span<const u8> branchesSerialized);

    /**
     * @brief Constructs chunk by moving tiles in
     */
    Chunk(ivec2 posCh, std::vector<u8>&& tiles, std::vector<u8>&& branchesSerialized);

    ivec2 posCh() const { return m_posCh; }

    /**
     * @brief Performs step on the chunk.
     *
     * If the chunk is not active, the timer steps since last operation is
     * incremented. If the chunk is active, timer is not incremented. Chunk is
     * expected to be removed after a certain period of time with no read/write
     * operations.
     *
     * @return The number of steps since the last read/write operation
     */
    i32 step() const;

    /**
     * @brief Gets tiles of the chunk
     */
    [[nodiscard]] const std::vector<u8>& tiles() const { return m_tiles; }

    /**
     * @brief Gets serialized branches of the chunk
     */
    [[nodiscard]] const std::vector<u8>& branchesSerialized() const {
        return m_branchesSerialized;
    }

private:
    std::vector<u8> m_tiles; ///< First block layer, then wall layer
    std::vector<u8> m_branchesSerialized;
    ivec2 m_posCh{0, 0};
    mutable i32 m_stepsSinceLastOperation = 0; ///< Steps since last read/write op
};

} // namespace rw
