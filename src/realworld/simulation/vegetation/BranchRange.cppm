/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:simulation.vegetation.BranchRange;
import realworld.constants;

export namespace rw {

/**
 * @brief Represents a continuous range of branches in the branch buffer
 */
struct BranchRange {
    i32 begin{};
    i32 count{};
};

} // namespace rw
