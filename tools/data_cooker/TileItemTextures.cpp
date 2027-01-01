/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <cassert>

module realworld.tools.data_cooker:TileItemTextures_impl;
import std;
import realengine.utility;
import realworld.constants;
import :TileItemTextures;

namespace rw::datac {

constexpr re::Color k_black{0, 0, 0, 255};
constexpr re::Color k_white{255, 255, 255, 255};
constexpr re::Color k_red{255, 0, 0, 255};
constexpr re::Color k_blue{0, 0, 255, 255};
constexpr re::Color k_magenta{255, 0, 255, 255};
constexpr re::Color k_transparent{0, 0, 0, 0};

consteval u32 uint32(re::Color col) {
    std::array<unsigned char, 4> arr{col.x, col.y, col.z, col.w};
    return std::bit_cast<u32>(arr);
}

void composeTileItemTexture(
    const re::PNGLoader::PNGData& palette, const re::PNGLoader::PNGData& pattern,
    i32 first, i32 last, std::string_view outFilepath
) {
    // Prepare output PNG
    i32 tileCount = last - first + 1;
    re::PNGLoader::PNGData out{};
    out.dims = uvec2{pattern.dims.x, pattern.dims.y * tileCount};
    out.texels.reserve(out.dims.x * out.dims.y * 4);
    out.shape.pivot                 = vec2{pattern.dims} * 0.5f;
    out.shape.subimageDims          = pattern.dims;
    out.shape.subimagesSpritesCount = {1.0f, tileCount};
    usize patternTexelCount         = pattern.dims.x * pattern.dims.y;
    assert(patternTexelCount * 4 == pattern.texels.size());
    const u32* patternTexels = reinterpret_cast<const u32*>(pattern.texels.data());

    // Prepare helper output lambdas
    auto putTile = [&](i32 tile, i32 variant) {
        const unsigned char* first =
            &palette.texels[(tile * palette.dims.x + variant) * 4];
        for (i32 i = 0; i < 4; ++i) { out.texels.push_back(*(first + i)); }
    };
    auto putColor = [&](re::Color col) {
        out.texels.push_back(col.r);
        out.texels.push_back(col.g);
        out.texels.push_back(col.b);
        out.texels.push_back(col.a);
    };

    // Initialize random number generation
    std::default_random_engine rng{
        // Deliberately a constant to have deterministic output independent of time
        1'735'399'038u // NOLINT(*-magic-numbers)
    };
    std::uniform_int_distribution<i32> solidInnerDist{
        0, rw::k_solidTileInnerVariantCount - 1
    };
    std::uniform_int_distribution<i32> solidOuterDist{
        rw::k_solidTileInnerVariantCount,
        rw::k_solidTileInnerVariantCount + k_solidTileOuterVariantCount - 1
    };
    std::uniform_int_distribution<i32> fluidDist{0, k_nonsolidTileVariantCount - 1};

    // For each tile (reversed because of down-pointing Y axis)
    for (i32 tile = last; tile >= first; --tile) {
        // For each texel of pattern
        for (i32 texelIndex = 0; texelIndex < patternTexelCount; ++texelIndex) {
            switch (patternTexels[texelIndex]) {
            case uint32(k_black):       putTile(tile, solidOuterDist(rng)); break;
            case uint32(k_white):       putTile(tile, solidInnerDist(rng)); break;
            case uint32(k_blue):        putTile(tile, fluidDist(rng)); break;
            case uint32(k_transparent): putColor(k_transparent); break;
            default:                    putColor(k_magenta); break;
            }
        }
    }

    // Write PNG
    re::PNGLoader::save(std::string{outFilepath}, out);
}

void composeTileItemTextures(std::string_view inputDir, std::string_view outputDir) {
    std::string inDir{inputDir};
    std::string outDir{outputDir};

    // Blocks
    const re::PNGLoader::PNGData blocksPNG =
        re::PNGLoader::load(inDir + "/game_ready/textures/blockAtlas.png");
    composeTileItemTexture(
        blocksPNG,
        re::PNGLoader::load(inDir + "/cooker_input/textures/itemPatternB.png"),
        0, static_cast<i32>(Block::LastUsedSolid),
        outDir + "/textures/itemAtlasB.png"
    );

    // Fluids
    composeTileItemTexture(
        blocksPNG,
        re::PNGLoader::load(inDir + "/cooker_input/textures/itemPatternF.png"),
        static_cast<i32>(Block::FirstNonsolid),
        static_cast<i32>(Block::LastUsedNonsolid),
        outDir + "/textures/itemAtlasF.png"
    );

    // Walls
    composeTileItemTexture(
        re::PNGLoader::load(inDir + "/game_ready/textures/wallAtlas.png"),
        re::PNGLoader::load(inDir + "/cooker_input/textures/itemPatternW.png"),
        0, static_cast<i32>(Wall::LastUsedSolid),
        outDir + "/textures/itemAtlasW.png"
    );
}

} // namespace rw::datac
