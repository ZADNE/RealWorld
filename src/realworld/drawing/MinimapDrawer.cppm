/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:drawing.MinimapDrawer;
import realengine;
import :drawing.MinimapLayout;

export namespace rw {

/**
 * @brief Renders guiding lines on top of minimap
 */
class MinimapDrawer {
public:
    MinimapDrawer(
        re::RenderPassSubpass renderPassSubpass, vec2 viewSizePx, vec2 viewSizeTi
    );

    void setTarget(vec2 worldTexSize);

    void resizeView(vec2 viewSizePx, vec2 viewSizeTi);

    void drawMinimapLines(const re::CommandBuffer& cb, vec2 botLeftPx);

private:
    glm::mat4 m_viewMat{};
    vec2 m_viewSizePx{};
    vec2 m_viewSizeTi{};
    vec2 m_worldTexCh{};
    re::GeometryBatch m_geometryBatch;
    MinimapLayout m_layout{};
};

} // namespace rw
