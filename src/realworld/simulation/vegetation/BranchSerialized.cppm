/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <realworld/simulation/vegetation/shaders/BranchSB.glsl.gen.hpp>

export module realworld:simulation.vegetation.BranchSerialized;
import std;
import glm;
import realworld.constants;

export namespace rw {

// NOLINTBEGIN: Poor man's reflection

struct BranchSerialized {
    static_assert(
        sizeof(glsl::BranchSB) == 11796480,
        "Layout of branch members probably changed - fix me"
    );
    template<typename T>
    using NoRef = std::remove_reference_t<T>;
    using B     = glsl::BranchSB;

    NoRef<decltype(*B::absPosTi[0])> absPosTi;
    NoRef<decltype(*B::absAngNorm[0])> absAngNorm;

    NoRef<decltype(*B::parentOffset15wallType31)> parentOffset15wallType31;
    NoRef<decltype(*B::relRestAngNorm)> relRestAngNorm;
    NoRef<decltype(*B::angVel)> angVel;
    NoRef<decltype(*B::radiusTi)> radiusTi;
    NoRef<decltype(*B::lengthTi)> lengthTi;
    NoRef<decltype(*B::densityStiffness)> densityStiffness;
    NoRef<decltype(*B::raster)> raster;

    static constexpr std::size_t memberCount() {
        static_assert(
            sizeof(glsl::BranchSB) == 11796480,
            "Also fix the count of members here"
        );
        return 9;
    }
};

// NOLINTEND

} // namespace rw
