/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <imgui/imgui.h>

export module realworld:main.settings.Combos;
import realengine;
import realworld.constants;

export namespace rw {

constexpr std::array k_resolutions = {
    ivec2{1280, 1024}, ivec2{1360, 768},  ivec2{1366, 768},  ivec2{1440, 900},
    ivec2{1600, 900},  ivec2{1680, 1050}, ivec2{1920, 1080}, ivec2{2560, 1080},
    ivec2{2560, 1440}, ivec2{3440, 1440}, ivec2{3840, 2160}
};

constexpr std::array k_worldTexSizes = {
    k_minWorldTexSizeCh, ivec2{32, 16}, ivec2{32, 32}, ivec2{64, 32}, k_maxWorldTexSizeCh
};

inline std::string ivec2ToString(ivec2 vec) {
    return std::to_string(vec.x) + "x" + std::to_string(vec.y);
}

template<typename Container, typename ToStringConvertor = std::identity>
bool comboSelect(
    const Container& combos, const char* label, f32 width,
    typename Container::const_iterator& selected,
    ToStringConvertor toString = std::identity{}
) {
    ImGui::TextUnformatted(label);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(width);
    bool changedSelection   = false;
    std::string hiddenlabel = std::string("##") + label;
    if (ImGui::BeginCombo(
            hiddenlabel.c_str(),
            selected != combos.end() ? toString(*selected).c_str() : ""
        )) {
        for (auto it = combos.begin(); it != combos.end(); ++it) {
            if (ImGui::Selectable(toString(*it).c_str(), it == selected)) {
                selected         = it;
                changedSelection = true;
            }
        }
        ImGui::EndCombo();
    }
    return changedSelection;
}

} // namespace rw
