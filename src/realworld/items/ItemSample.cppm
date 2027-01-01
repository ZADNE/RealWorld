/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:items.ItemSample;
import :items.ItemMetadata;

export namespace rw {

/**
 * @brief Is an instance of a type of item.
 */
struct ItemSample {
    ItemSample() {}
    ItemSample(ItemID id, f32 special)
        : id(id)
        , special(special) {}

    friend auto operator<=>(const ItemSample&, const ItemSample&) = default;

    // ItemSample is considered empty if its ItemID == ItemID::Empty
    bool isEmpty() const { return id == ItemID::Empty; }

    ItemID id   = ItemID::Empty;
    f32 special = 0.0f;
};

struct ItemSampleHasher {
    usize operator()(const ItemSample& otherSample) const {
        return ((usize)otherSample.id | (usize)otherSample.special << 16);
    }
};

} // namespace rw
