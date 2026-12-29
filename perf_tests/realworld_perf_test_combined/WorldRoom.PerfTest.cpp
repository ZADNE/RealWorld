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
vec2 WorldRoom::newViewPos() const {
    static vec2 pos{0.0f};
    pos += vec2{15.0f, 0.0f};
    return pos;
}

} // namespace rw
