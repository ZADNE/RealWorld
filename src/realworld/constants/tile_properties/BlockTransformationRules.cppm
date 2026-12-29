/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld.constants:tile_properties.BlockTransformationRules;
import :Tile;
import :tile_properties.BlockTransformationProperties;

export namespace rw {

using BlockTransformationRules = std::array<uvec4, 16>;

// clang-format off: Custom alignment of columns

constexpr u32 PROBb      = 1023; // Bits used to denote the probability of the transformation to happen
constexpr u32 EDGEb      = 1024; // The time must be on edge
constexpr u32 MIX_PROPSb = 2048; // Mix properties with the other layer
constexpr u32 TO_OTHERb  = 4096; // Output of the rule should be placed in the other layer if there is air


// x = The properties that neighbors MUST have to transform
// y = The properties that neighbors MUST NOT have to transform
// z = Properties of the transformation
// w = The block that it will be transformed into
constexpr BlockTransformationRules k_blockTransformationRules = {
//         REQUIRED properties of neighbors        FORBIDDEN properties of neighbors       RULE's properties                   TARGET tile
    uvec4{ GRASSb,                                 BURNINGb,                               1023 | EDGEb | MIX_PROPSb,          Block::Grass},      // Dirt to grass
    uvec4{ HALLOWb,                                0,                                      1023 | MIX_PROPSb,                  Block::HallowDirt},
    uvec4{ GRASSb,                                 BURNINGb,                               1023 | EDGEb | MIX_PROPSb,          Block::ColdGrass},  // Cold dirt to grass
    uvec4{ HALLOWb,                                0,                                      1023 | MIX_PROPSb,                  Block::HallowDirt},
    uvec4{ GRASSb,                                 BURNINGb,                               1023 | EDGEb | MIX_PROPSb,          Block::MudGrass},   // Mud to grass
    uvec4{ HALLOWb,                                0,                                      1023 | MIX_PROPSb,                  Block::HallowDirt},
    uvec4{ HALLOWb,                                0,                                      1023 | MIX_PROPSb,                  Block::HallowStone},// Hallow stones
    uvec4{ BURNINGb,                               0,                                      1023 | MIX_PROPSb,                  Block::Dirt},       // Burning of grass
    uvec4{ HALLOWb,                                0,                                      1023 | EDGEb | MIX_PROPSb,          Block::HallowGrass},// Hallow grass
    uvec4{ HALLOWb,                                0,                                      1023 | MIX_PROPSb,                  Block::HallowDirt}, // Hallow dirt
    uvec4{ BURNINGb,                               0,                                      1023 | MIX_PROPSb,                  Block::ColdDirt},   // Burning of cold grass
    uvec4{ HALLOWb,                                0,                                      1023 | EDGEb | MIX_PROPSb,          Block::HallowGrass},// Hallow cold grass
    uvec4{ HALLOWb,                                0,                                      1023 | MIX_PROPSb,                  Block::HallowDirt}, // Hallow dirt
    uvec4{ BURNINGb,                               0,                                      1023 | MIX_PROPSb,                  Block::Mud},        // Burning of mud grass
    uvec4{ HALLOWb,                                0,                                      1023 | EDGEb | MIX_PROPSb,          Block::HallowGrass},// Hallow mud grass
    uvec4{ HALLOWb,                                0,                                      1023 | MIX_PROPSb,                  Block::HallowDirt}, // Hallow dirt
};

// clang-format on

} // namespace rw
