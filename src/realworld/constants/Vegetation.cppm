/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld.constants:Vegetation;
import std;
import glm;
import :BasicTypes;

export namespace rw {

/**
 * @brief Is the maximum number of branches that can be simulated
 * @warning Going above 65536 needs refactoring (it is packed to 16 bits in some
 * places)
 */
constexpr u32 k_maxBranchCount = 65536;

/**
 * @brief Maximum number of individual allocations with the branch buffer
 */
constexpr u32 k_maxBranchAllocCount = 256;

/**
 * @brief Is the number of bytes in raster buffer that each branch has
 */
constexpr u32 k_branchRasterByteCount = 128;

} // namespace rw
