/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:drawing.MinimapLayout;
import glm;
import realworld.constants;

export namespace rw {

struct MinimapLayout {
    vec2 offsetPx;
    vec2 sizePx;
};

/**
 * @brief Calculates where minimap will be placed on the screen
 */
constexpr MinimapLayout minimapLayout(
    vec2 worldTexSize, vec2 viewSizePx, f32 padding = 100.0f
) {
    MinimapLayout layout{};
    f32 worldTexSizeRatio = worldTexSize.x / worldTexSize.y;
    if (worldTexSizeRatio > 1.0f) {
        f32 longerDim = viewSizePx.x - padding;
        layout.sizePx = vec2(longerDim, longerDim / worldTexSizeRatio);
    } else if (worldTexSizeRatio < 1.0f) {
        f32 longerDim = viewSizePx.y - padding;
        layout.sizePx = vec2(longerDim * worldTexSizeRatio, longerDim);
    } else {
        f32 longerDim = glm::min(viewSizePx.x - padding, viewSizePx.y - padding);
        layout.sizePx = vec2(longerDim * worldTexSizeRatio, longerDim);
    }
    layout.offsetPx = viewSizePx * 0.5f - layout.sizePx * 0.5f;
    return layout;
}

} // namespace rw
