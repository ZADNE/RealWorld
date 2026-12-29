/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:save.ChunkLoader;
import :simulation.tiles.Chunk;

export namespace rw {

/**
 * @brief Saves and loads chunks (tiles and branches)
 * @see WorldDataLoader saves and loads other world data.
 */
class ChunkLoader {
public:
    /**
     * @brief Loads chunk from file in standard location.
     *
     * @param folderPath Path to the world folder, including the file separator
     * @param posCh Position of the chunk, measured in chunks
     * @return The chunk if successfuly, empty optional otherwise
     */
    static std::optional<Chunk> loadChunk(const std::string& folderPath, ivec2 posCh);

    /**
     * @brief Saves chunk to file in standard location.
     *
     * @throws std::runtime_error unable to encode bytes or save file
     */
    static void saveChunk(
        const std::string& folderPath, ivec2 posCh, const u8* tiles,
        std::span<const u8> branchesSerialized
    );

private:
    static std::string chunkToChunkFilename(ivec2 chunkPos);
};

} // namespace rw
