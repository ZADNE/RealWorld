/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <realworld/constants/Light.glsl.gen.hpp>

module realworld:drawing.WorldDrawer_impl;
import :drawing.WorldDrawer;
import realengine;
import realworld.constants;

namespace rw {

constexpr f32 k_maxDaylightPower = 0.14f;

WorldDrawer::WorldDrawer(
    re::RenderPassSubpass renderPassSubpass, uvec2 viewSizePx,
    u32 maxNumberOfExternalLights
)
    : m_viewSizeTi(viewSizeTi(viewSizePx))
    , m_tileDrawer(renderPassSubpass, viewSizePx, m_pc)
    , m_shadowDrawer(
          renderPassSubpass, viewSizePx, m_viewSizeTi, maxNumberOfExternalLights, m_pc
      )
    , m_minimapDawer(renderPassSubpass, viewSizePx, m_viewSizeTi) {
}

void WorldDrawer::setTarget(const re::Texture& worldTex, ivec2 worldTexSizeTi, f32 seed) {
    m_tileDrawer.setTarget(worldTex, worldTexSizeTi, seed);
    m_shadowDrawer.setTarget(worldTex, worldTexSizeTi);
    m_minimapDawer.setTarget(worldTexSizeTi);
}

void WorldDrawer::resizeView(uvec2 viewSizePx) {
    m_viewSizeTi = viewSizeTi(viewSizePx);
    m_tileDrawer.resizeView(viewSizePx);
    m_shadowDrawer.resizeView(viewSizePx, m_viewSizeTi);
    m_minimapDawer.resizeView(viewSizePx, m_viewSizeTi);
}

WorldDrawer::ViewEnvelope WorldDrawer::setPosition(vec2 botLeftPx) {
    m_botLeftPx = botLeftPx;
    m_botLeftTi = pxToTi(ivec2{botLeftPx});
    return ViewEnvelope{
        .botLeftTi  = m_botLeftTi - ivec2(glsl::k_lightMaxRangeTi) - iChunkTi,
        .topRightTi = m_botLeftTi + ivec2(m_viewSizeTi) +
                      ivec2(glsl::k_lightMaxRangeTi) + iChunkTi
    };
}

void WorldDrawer::beginStep(const re::CommandBuffer& cb, f32 timeD) {
    m_timeD = timeD;
    m_shadowDrawer.analyze(cb, m_botLeftTi, timeD);
}

void WorldDrawer::addExternalLight(ivec2 posPx, vec3 light) {
    m_shadowDrawer.addExternalLight(posPx, light);
}

void WorldDrawer::endStep(const re::CommandBuffer& cb) {
    m_shadowDrawer.calculate(cb, m_botLeftPx);
}

void WorldDrawer::drawTiles(const re::CommandBuffer& cb) {
    m_tileDrawer.drawTiles(cb, m_botLeftPx, m_timeD);
}

void WorldDrawer::drawShadows(const re::CommandBuffer& cb) {
    m_shadowDrawer.draw(cb, m_botLeftPx);
}

void WorldDrawer::drawMinimap(const re::CommandBuffer& cb) {
    m_tileDrawer.drawMinimap(cb);
    m_minimapDawer.drawMinimapLines(cb, m_botLeftPx);
}

uvec2 WorldDrawer::viewSizeTi(vec2 viewSizePx) const {
    return uvec2(glm::ceil(viewSizePx / TilePx)) + 1u;
}

} // namespace rw
