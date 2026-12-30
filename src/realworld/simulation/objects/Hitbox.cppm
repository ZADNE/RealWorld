/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:simulation.objects.Hitbox;
import glm;
import realworld.constants;

export namespace rw {

/**
 * @brief Represents an axis-aligned rectangle that can detect collisions
 */
class Hitbox {
public:
    Hitbox(vec2 botLeftPx, vec2 dimsPx);

    vec2& botLeftPx() { return m_botLeftPx; }
    vec2 botLeftPx() const { return m_botLeftPx; }

    vec2& dimsPx() { return m_dimsPx; }
    vec2 dimsPx() const { return m_dimsPx; }

    vec2 centerPx() const { return m_botLeftPx + m_dimsPx * 0.5f; }

    bool collidesWith(Hitbox& otherHitbox) const;
    bool overlaps(vec2 pointPx) const;

    bool overlapsBlockwise(vec2 pointPx) const;

private:
    vec2 m_botLeftPx; // Bottom-left corner of the hitbox
    vec2 m_dimsPx;
};

} // namespace rw
