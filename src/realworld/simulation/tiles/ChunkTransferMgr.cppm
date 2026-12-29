/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <realworld/simulation/vegetation/shaders/BranchAllocRegSB.glsl.gen.hpp>
#include <realworld/simulation/vegetation/shaders/BranchAllocReqUB.glsl.gen.hpp>

export module realworld:simulation.tiles.ChunkTransferMgr;
import realengine;
import realworld.constants;
import :simulation.general.ActionCmdBuf;
import :simulation.tiles.ChunkTransferStage;
import :simulation.vegetation.BranchAllocRegSB;

export namespace rw {

class ChunkActivationMgr;

/**
 * @brief Manages uploads and downloads of tiles and branches to/from the world
 * texture and branch buffer
 */
class ChunkTransferMgr {
public:
    explicit ChunkTransferMgr(const re::PipelineLayout& pipelineLayout);

    /**
     * @brief Resets state to no pending transfers
     */
    void setTarget(ivec2 worldTexCh);

    /**
     * @brief Saves all chunks, keeps them in the memory.
     * @note This operation is slow!
     * @return True if successful, false otherwise.
     */
    bool saveChunks(
        const re::Texture& worldTex, const re::Buffer& branchBuf,
        ivec2 worldTexCh, ChunkActivationMgr& actMgr
    );

    /**
     * @brief Finishes transfers from previous step
     * @return Number of finished uploads (= number of transparent changes)
     */
    i32 beginStep(ivec2 worldTexCh, ChunkActivationMgr& actMgr);

    enum class UploadPlan {
        NoUploadSpace,
        AllocationPlanned,
        UploadPlanned
    };

    /**
     * @brief Plans an upload transfer
     * @note Must be called between beginStep() and endStep()
     * @return Result of the planning
     */
    [[nodiscard]] UploadPlan planUpload(
        ivec2 posCh, ivec2 posAt, const std::vector<u8>& tiles,
        std::span<const u8> branchesSerialized
    );

    enum class DownloadPlan {
        NoDownloadSpace,
        DownloadPlanned
    };

    /**
     * @brief Plans a download transfer
     * @note Must be called between beginStep() and endStep()
     * @return Result of the planning
     */
    [[nodiscard]] DownloadPlan planDownload(ivec2 posCh, ivec2 posAt);

    /**
     * @brief Peforms all previously planned transfers
     */
    void endStep(
        const ActionCmdBuf& acb, const re::Texture& worldTex,
        const re::Buffer& branchBuf, const re::Buffer& branchAllocRegBuf,
        ivec2 worldTexMaskCh, bool externalBranchAllocChanges
    );

    const re::Buffer& allocReqBuf() const { return m_allocReqBuf; }

private:
    i32 branchCount(ivec2 posAc) const;
    i32 allocIndex(ivec2 posAc) const;

    static constexpr auto k_stageSlotCount = k_chunkTransferSlots;
    re::StepDoubleBuffered<ChunkTransferStage<k_stageSlotCount, 2048>> m_stage;

    ivec2 m_worldTexCh{};

    re::Pipeline m_reallocBranchesPl;
    re::BufferMapped<glsl::BranchAllocRegSB> m_regBuf{re::BufferCreateInfo{
        .allocFlags  = vma::AllocationCreateFlagBits::eMapped |
                       vma::AllocationCreateFlagBits::eHostAccessRandom,
        .sizeInBytes = sizeof(glsl::BranchAllocRegSB),
        .usage       = vk::BufferUsageFlagBits::eTransferDst,
        .debugName   = "rw::ChunkTransferMgr::reg"
    }};

    re::Buffer m_allocReqBuf{re::BufferCreateInfo{
        .sizeInBytes = sizeof(glsl::BranchAllocReqUB),
        .usage       = vk::BufferUsageFlagBits::eTransferDst |
                       vk::BufferUsageFlagBits::eUniformBuffer,
        .debugName   = "rw::ChunkTransferMgr::allocReq"
    }};
};

} // namespace rw
