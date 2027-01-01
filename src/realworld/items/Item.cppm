/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:items.Item;
import :items.ItemSample;

export namespace rw {

/**
 * @brief Representes a number of item samples.
 */
struct Item: public ItemSample {
    /**
     * @brief Constructs empty item
     */
    Item() = default;

    /**
     * @brief Constructs item from ItemSample and count
     */
    Item(const ItemSample& sample, i32 count);

    /**
     * @brief Constructs item from its ID count and special value
     */
    Item(ItemID id, i32 count, f32 special = 0.0f);

    // Merge with another item of same ID and special (checks are done inside
    // this function) Both items may be changed Action is done only with partion
    // of item
    void merge(Item& item, f32 portion);
    // Insert another item into this item if this item is empty (checks are done
    // inside this function) Action is done only with partion of item
    void insert(Item& item, f32 portion);

    /**
     * @brief Reduces count by one
     * @return The previous count
     */
    i32 operator--();

    /**
     * @brief Reduces count by one
     * @return The current count
     */
    i32 operator--(i32);

    /**
     * @brief Adds given number to count
     * @return The current count
     */
    i32 operator+=(i32 number);

    /**
     * @brief Removes given number from count
     * @return The current count
     */
    i32 operator-=(i32 number);
    /**
     * @brief Multiplies number by given count
     * @return The current count
     */
    Item operator*(i32 number) const;

    i32 count = 0;
};

} // namespace rw
