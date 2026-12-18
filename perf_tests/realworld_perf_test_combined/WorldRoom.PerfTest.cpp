/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realworld:main.WorldRoom_PerfTest_impl;
import :main.WorldRoom;

namespace rw {

/**
 * @brief Moves the view at constant speed to test performance
 */
glm::vec2 WorldRoom::newViewPos() const {
    static glm::vec2 pos{0.0f};
    pos += glm::vec2{15.0f, 0.0f};
    return pos;
}

} // namespace rw
