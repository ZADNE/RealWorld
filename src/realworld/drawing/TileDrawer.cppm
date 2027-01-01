/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <realworld/drawing/shaders/WorldDrawingPC.glsl.gen.hpp>

export module realworld:drawing.TileDrawer;
import realengine;
import realworld.constants;
import :resources.ResourceIndex;

export namespace rw {

/**
 * @brief Renders tiles and minimap of the world
 */
class TileDrawer {
public:
    TileDrawer(
        re::RenderPassSubpass renderPassSubpass, vec2 viewSizePx,
        glsl::WorldDrawingPC& pc
    );

    void setTarget(const re::Texture& worldTexture, ivec2 worldTexSize, f32 seed);

    void resizeView(vec2 viewSizePx);

    void drawTiles(const re::CommandBuffer& cb, vec2 botLeftPx, f32 timeD);

    void drawMinimap(const re::CommandBuffer& cb);

private:
    re::TextureShaped m_blockAtlasTex =
        re::RM::textureUnmanaged(textureID<"blockAtlas">());
    re::TextureShaped m_wallAtlasTex =
        re::RM::textureUnmanaged(textureID<"wallAtlas">());

    vec2 m_viewSizePx{};

    glsl::WorldDrawingPC& m_pc;

    re::PipelineLayout m_pipelineLayout;
    re::DescriptorSet m_descriptorSet{re::DescriptorSetCreateInfo{
        .layout    = m_pipelineLayout.descriptorSetLayout(0),
        .debugName = "rw::TileDrawer::descriptorSet"
    }};
    re::Pipeline m_drawTilesPl;

    // Minimap
    re::Pipeline m_drawMinimapPl;
};

} // namespace rw
