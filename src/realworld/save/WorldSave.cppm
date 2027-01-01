/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:save.WorldSave;
import :items.InventoryData;

export namespace rw {

struct MetadataSave {
    std::string path; // Includes ending slash
    i32 seed{};
    std::string worldName;
    f32 timeD{};
};

struct PlayerSave {
    ivec2 pos{};
};

struct WorldSave {
    MetadataSave metadata;
    PlayerSave player;
    InventoryData inventory;
};

} // namespace rw
