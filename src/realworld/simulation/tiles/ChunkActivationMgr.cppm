/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>

#include <realworld/simulation/tiles/shaders/ActiveChunksSB.glsl.gen.hpp>

export module realworld:simulation.tiles.ChunkActivationMgr;
import realengine;
import :generation.ChunkGenerator;
import :simulation.tiles.Chunk;
import :simulation.tiles.ChunkTransferMgr;

export namespace rw {

/**
 * @brief Ensures correct (de)activation of chunks (tiles and branches)
 */
class ChunkActivationMgr {
public:
    /**
     * @brief Contructs activation manager
     * @note Activation manager needs to have set its target to work properly.
     */
    explicit ChunkActivationMgr(const re::PipelineLayout& pipelineLayout);

    struct TargetInfo {
        i32 seed;                      ///< Seed of the new world
        const std::string& folderPath; ///< Path to the folder that contains the new world
        const re::Texture& worldTex; ///< The world texture that will be managed
        ivec2 worldTexCh; ///< Must be a multiple of k_minWorldTexSizeCh
        re::DescriptorSet& descriptorSet;
        const re::Buffer& bodiesBuf;
        const re::Buffer& branchBuf;
        const re::Buffer& branchAllocRegBuf;
    };

    struct ActivationBuffers {
        const re::Buffer& activeChunksBuf;
        const re::Buffer& allocReqBuf;
    };

    /**
     * @brief   Retargets the chunk manager to a new world.
     * @details Frees all chunks of the previous world without saving them.
     * @param targetInfo    Info about the new world
     * @return              Active chunks storage buffer
     */
    ActivationBuffers setTarget(const TargetInfo& targetInfo);

    /**
     * @brief Saves all chunks, keeps them in the memory.
     * @note This operation is slow!
     * @return True if successful, false otherwise.
     */
    bool saveChunks();

    /**
     * @brief Gets the number of inactive chunks held in memory.
     * @return The number of chunks held in CPU memory.
     */
    usize numberOfInactiveChunks();

    /**
     * @brief Activates chunks that overlap given rectangular area
     * @param acb Command buffer that will record the commands
     * @param botLeftTi Bottom left corner of the rectangular area
     * @param topRightTi Top right corner of the rectangular area
     */
    void activateArea(const ActionCmdBuf& acb, ivec2 botLeftTi, ivec2 topRightTi);

    ivec2& activeChunkAtIndex(i32 acIndex);

    void addInactiveChunk(ivec2 posCh, Chunk&& chunk);

    void saveChunk(
        ivec2 posCh, const u8* tiles, std::span<const u8> branchesSerialized
    ) const;

private:
    void planTransition(ivec2 posCh);
    void planActivation(ivec2& activeCh, ivec2 posCh, ivec2 posAc);
    void planDeactivation(ivec2& activeCh, ivec2 posAc);
    void analyzeAfterChanges(const ActionCmdBuf& acb);

    i32 m_transparentChunkChanges = 0; ///< Number of changes in this step

    /**
     * @brief Key: posCh, Val: inactive chunk
     */
    std::unordered_map<ivec2, Chunk> m_inactiveChunks;

    re::Pipeline m_analyzeContinuityPl;
    uvec2 m_analyzeContinuityGroupCount{};

    std::string m_folderPath;
    const re::Texture* m_worldTex         = nullptr;
    const re::Buffer* m_branchBuf         = nullptr;
    const re::Buffer* m_branchAllocRegBuf = nullptr;

    ivec2 m_worldTexMaskCh{};

    re::Buffer m_activeChunksBuf;
    re::BufferMapped<glsl::ActiveChunksSB> m_activeChunksStageBuf;

    ChunkGenerator m_chunkGen;
    ChunkTransferMgr m_chunkTransferMgr;
};

} // namespace rw
