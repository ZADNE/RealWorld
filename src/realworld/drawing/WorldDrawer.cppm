/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <realworld/drawing/shaders/WorldDrawingPC.glsl.gen.hpp>

export module realworld:drawing.WorldDrawer;
import realengine;
import :drawing.MinimapDrawer;
import :drawing.ShadowDrawer;
import :drawing.TileDrawer;

export namespace rw {

/**
 * @brief Renders the world (i.e. tiles, shadows, minimap)
 */
class WorldDrawer {
public:
    WorldDrawer(
        re::RenderPassSubpass renderPassSubpass, uvec2 viewSizePx,
        u32 maxNumberOfExternalLights
    );

    void setTarget(const re::Texture& worldTex, ivec2 worldTexSizeTi, f32 seed);
    void resizeView(uvec2 viewSizePx);

    struct ViewEnvelope {
        vec2 botLeftTi;
        vec2 topRightTi;
    };
    ViewEnvelope setPosition(vec2 botLeftPx);

    /**
     * @brief External lights have to be added between beginStep() and endStep()
     */
    void beginStep(const re::CommandBuffer& cb, f32 timeD);

    /**
     * @brief Adds an external light into the world.
     * @details Must be used between beginStep() and endStep()
     */
    void addExternalLight(ivec2 posPx, vec3 light);

    /**
     * @brief External lights have to be added between beginStep() and endStep()
     */
    void endStep(const re::CommandBuffer& cb);

    void drawTiles(const re::CommandBuffer& cb);

    void drawShadows(const re::CommandBuffer& cb);

    void drawMinimap(const re::CommandBuffer& cb);

private:
    vec2 m_botLeftPx{};  ///< Bottom-left corner of the view
    ivec2 m_botLeftTi{}; ///< Bottom-left corner of the view in tiles

    uvec2 m_viewSizeTi{};
    uvec2 viewSizeTi(vec2 viewSizePx) const;

    f32 m_timeD{};

    glsl::WorldDrawingPC m_pc{};

    TileDrawer m_tileDrawer;
    ShadowDrawer m_shadowDrawer;
    MinimapDrawer m_minimapDawer;
};

} // namespace rw
