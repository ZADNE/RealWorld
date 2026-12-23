/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <realworld/simulation/vegetation/shaders/BodiesSB.glsl.gen.hpp>

export module realworld:simulation.vegetation.BodySimulator;
import realengine;
import :save.WorldSave;

export namespace rw {

/**
 * @brief Is not used, maybe in fufure...
 */
class BodySimulator {
public:
    explicit BodySimulator(const re::PipelineLayout& simulationPL);

    void step(const re::CommandBuffer& cb);

    const re::Buffer& adoptSave(glm::ivec2 worldTexSizeCh);

private:

    /**
     * @brief Size of header is same as 1 body
     */
    static constexpr int k_bodyHeaderSize = sizeof(glsl::BodiesSB) /
                                            sizeof(glsl::Body);
    static_assert(k_bodyHeaderSize * sizeof(glsl::Body) == sizeof(glsl::BodiesSB));

    re::Buffer m_bodiesBuf;
    re::Pipeline m_simulateBodiesPl;
};

} // namespace rw
