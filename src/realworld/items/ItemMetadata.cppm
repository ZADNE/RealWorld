/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:items.ItemMetadata;
import realengine;
import realworld.constants;

export namespace rw {

ItemIDSection section(ItemID id);

u16 offsetInSection(ItemID id);

/**
 * @brief Returns the maximum number of items of this id that can be stacked in a slot
 */
i32 maxStack(ItemID id);

/**
 * @brief Returns resource ID of the texture that should be used to render the item.
 */
re::ResourceID textureID(ItemID id);

/**
 * @brief Returns sprite index in the texture atlas
 */
f32 spriteIndex(ItemID id);

/**
 * @brief Returns subimage index of the sprite
 */
f32 subimageIndex(ItemID id);

/**
 * @brief Returns draw scale
 */
f32 drawScale(ItemID id);

} // namespace rw
