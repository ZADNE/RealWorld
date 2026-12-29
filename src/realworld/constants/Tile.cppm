/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld.constants:Tile;
import std;
import glm;
import :BasicTypes;

export namespace rw {

/**
 * @brief The number of physics steps per second
 */
constexpr i32 k_physicsStepsPerSecond = 100;
constexpr i32 k_physicsStepsPerMinute = k_physicsStepsPerSecond * 60;

/**
 * @brief Dimensions of a tile, in pixels
 */
constexpr uvec2 uTilePx = uvec2(4u, 4u);
constexpr ivec2 iTilePx = uTilePx;
constexpr vec2 TilePx   = uTilePx;

static_assert(uTilePx.x == uTilePx.y, "Tile must be square");
static_assert(std::has_single_bit(uTilePx.x) && std::has_single_bit(uTilePx.y));

constexpr ivec2 k_tileLowZeroBits =
    ivec2(std::countr_zero(uTilePx.x), std::countr_zero(uTilePx.y));

/**
 * @brief Converts a position in pixels to position in tiles
 */
constexpr vec2 pxToTi(vec2 posPx) {
    vec2 posTiFrac = posPx / TilePx;
    return {std::floor(posTiFrac.x), std::floor(posTiFrac.y)};
}
constexpr ivec2 pxToTi(ivec2 posPx) {
    return posPx >> k_tileLowZeroBits;
}

/**
 * @brief Converts a position in tiles to position in pixels
 */
constexpr vec2 tiToPx(vec2 posTi) {
    return posTi * TilePx;
}
constexpr f32 tiToPx(f32 posTi) {
    return posTi * TilePx.x;
}
constexpr ivec2 tiToPx(ivec2 posTi) {
    return posTi << k_tileLowZeroBits;
}
constexpr i32 tiToPx(i32 posTi) {
    return posTi << k_tileLowZeroBits.x;
}

constexpr u8 k_nonSolidsMask = 0b0001'1111;

enum class Block : u8 {
    Stone,
    Dirt,
    Grass,
    ColdStone,
    Sand,
    ColdDirt,
    ColdGrass,
    Mud,
    MudGrass,
    DryGrass,
    HallowStone,
    HallowDirt,
    HallowGrass,
    LastUsedSolid = HallowGrass,

    Highlighter   = 223,
    FirstNonsolid = 224,
    Water         = FirstNonsolid,
    Lava,
    Steam,
    Fire,
    Smoke,
    DroppedLeaf,
    DroppedDryLeaf,
    LastUsedNonsolid = DroppedDryLeaf,

    Acid = 253,

    Air = 255
};
static_assert(
    (std::to_underlying(Block::FirstNonsolid) ^ k_nonSolidsMask) ==
        std::underlying_type_t<Block>(~0),
    "Nonsolids outside bitmask"
);

enum class Wall : u8 {
    Stone,
    Dirt,
    Grass,
    ColdStone,
    Sand,
    ColdDirt,
    ColdGrass,
    Mud,
    MudGrass,
    DryGrass,
    HallowStone,
    HallowDirt,
    HallowGrass,
    LastUsedSolid = HallowGrass,

    Highlighter   = 223,
    FirstNonsolid = 224, // 0b1110'0000
    OakWood       = FirstNonsolid,
    AcaciaWood,
    ConiferousWood,
    PalmWood,

    TallGrass = 240,
    ColdTallGrass,
    MudTallGrass,
    DryTallGrass,
    Leaf,
    DryLeaf,
    Needle,
    PalmLeaf,
    Withy,
    Cactus,
    BurningWood,
    BurntWood,
    HallowWood,
    LastUsedNonsolid = HallowWood,

    Air = 255
};
static_assert(
    (std::to_underlying(Wall::FirstNonsolid) ^ k_nonSolidsMask) ==
        std::underlying_type_t<Wall>(~0),
    "Nonsolids outside bitmask"
);

enum class TileLayer : u32 {
    Block = 0,
    Wall  = 1
};
constexpr u32 k_tileLayerCount = 2;

enum class TileAttrib : u32 {
    BlockType = 0,
    BlockVar  = 1,
    WallType  = 0,
    WallVar   = 1
};

// Ranges for variants
constexpr u32 k_solidTileInnerVariantCount = 12;
constexpr u32 k_solidTileOuterVariantCount = 4;
constexpr u32 k_solidTileOuterVariantMask  = k_solidTileOuterVariantCount - 1;

constexpr u32 k_nonsolidTileVariantCount = 16;
constexpr u32 k_nonsolidTileVariantMask  = k_nonsolidTileVariantCount - 1;

} // namespace rw
