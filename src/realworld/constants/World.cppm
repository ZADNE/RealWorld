/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld.constants:World;
import std;
import glm;
import :Chunk;

export namespace rw {

/**
 * @brief Is the minimum size of the world texture, in chunks
 */
constexpr ivec2 k_minWorldTexSizeCh{16, 16};

/**
 * @brief Is the maximum size of the world texture, in chunks
 */
constexpr ivec2 k_maxWorldTexSizeCh{64, 64};

/**
 * @brief Is the maximum number of chunks of the world texture
 */
constexpr u32 k_maxWorldTexChunkCount = k_maxWorldTexSizeCh.x *
                                        k_maxWorldTexSizeCh.y;

/**
 * @brief Is the maximum number of parallel uploads and/or downloads within a step
 */
constexpr u32 k_chunkTransferSlots = 16;

constexpr ivec2 k_chunkNotActive{std::numeric_limits<i32>::max()};
constexpr ivec2 k_chunkBeingDownloaded{k_chunkNotActive - 1};
constexpr ivec2 k_chunkBeingAllocated{k_chunkNotActive - 2};
constexpr ivec2 k_chunkBeingUploaded{k_chunkNotActive - 3};

constexpr bool isSpecialChunk(ivec2 posCh) {
    switch (posCh.x) {
    case k_chunkNotActive.x:
    case k_chunkBeingDownloaded.x:
    case k_chunkBeingAllocated.x:
    case k_chunkBeingUploaded.x:   return true;
    }
    return false;
}

/**
 * @brief Converts a position in chunks to its active form equivalent
 */
constexpr ivec2 chToAc(ivec2 posCh, ivec2 worldTexMaskCh) {
    return posCh & worldTexMaskCh;
}

/**
 * @brief Converts a position in chunks to its active form measured in tiles
 */
constexpr ivec2 chToAt(ivec2 posCh, ivec2 worldTexMaskCh) {
    return chToTi(chToAc(posCh, worldTexMaskCh));
}

constexpr i32 acToIndex(ivec2 posAc, ivec2 worldTexCh) {
    return posAc.y * worldTexCh.x + posAc.x;
}

} // namespace rw
