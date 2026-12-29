/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld.constants:Chunk;
import :Tile;

export namespace rw {

/**
 * @brief Dimensions of a chunk, in tiles
 *
 * All chunks have the same dimensions.
 * Both dimensions must be powers of 2.
 */
constexpr uvec2 uChunkTi = uvec2(128u, 128u);
constexpr ivec2 iChunkTi = uChunkTi;
constexpr vec2 ChunkTi   = uChunkTi;

static_assert(std::has_single_bit(uChunkTi.x) && std::has_single_bit(uChunkTi.y));

/**
 * @brief Size of a chunk in bytes
 */
constexpr usize k_chunkByteSize = sizeof(u16) * 4 *
                                  static_cast<usize>(iChunkTi.x) * iChunkTi.y;

constexpr ivec2 k_chunkLowZeroBits =
    ivec2(std::countr_zero(uChunkTi.x), std::countr_zero(uChunkTi.y));

/**
 * @brief Converts a position in tiles to position in chunks
 */
constexpr vec2 tiToCh(vec2 posTi) {
    vec2 posChFrac = posTi / ChunkTi;
    return {std::floor(posChFrac.x), std::floor(posChFrac.y)};
}
constexpr ivec2 tiToCh(ivec2 posTi) {
    return posTi >> k_chunkLowZeroBits;
}

/**
 * @brief Converts a position in chunks to position in tiles
 */
constexpr vec2 chToTi(vec2 posCh) {
    return posCh * ChunkTi;
}
constexpr ivec2 chToTi(ivec2 posCh) {
    return posCh << k_chunkLowZeroBits;
}

/**
 * @brief Converts a position in pixels to position in chunks
 */
constexpr vec2 pxToCh(vec2 posTi) {
    vec2 posChFrac = posTi / (ChunkTi * TilePx);
    return {std::floor(posChFrac.x), std::floor(posChFrac.y)};
}
constexpr ivec2 pxToCh(ivec2 posTi) {
    return posTi >> (k_chunkLowZeroBits + k_tileLowZeroBits);
}

/**
 * @brief Converts a position in chunks to position in pixels
 */
constexpr vec2 chToPx(vec2 posCh) {
    return posCh * (ChunkTi * TilePx);
}
constexpr ivec2 chToPx(ivec2 posCh) {
    return posCh << (k_chunkLowZeroBits + k_tileLowZeroBits);
}

} // namespace rw
