/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:items.InventoryData;
import :items.Item;

export namespace rw {

/**
 * @brief Is a data structure that holds items.
 */
class InventoryData {
    friend class Inventory;

public:
    InventoryData() {}
    explicit InventoryData(ivec2 dims)
        : m_dims(dims)
        , m_items(slotCount()) {}

    ivec2 dims() const { return m_dims; }

    i32 toIndex(i32 x, i32 y) const { return y * m_dims.x + x; }

    i32 slotCount() const { return m_dims.x * m_dims.y; }

    void resize(ivec2 dims) {
        m_dims = dims;
        m_items.resize(slotCount());
    }

    class Proxy {
    public:
        Proxy(InventoryData& inv, i32 x)
            : m_inv(inv)
            , m_x(x) {}

        Item& operator[](i32 y) { return m_inv.m_items[m_inv.toIndex(m_x, y)]; }

    private:
        InventoryData& m_inv;
        i32 m_x;
    };

    Proxy operator[](i32 x) { return Proxy(*this, x); }

    Item& operator()(i32 i) { return m_items[i]; }

    const Item& operator()(i32 i) const { return m_items[i]; }

protected:
    // NOLINTBEGIN(*-non-private-member-variables-in-classes): Intentional
    ivec2 m_dims{0, 0};
    std::vector<Item> m_items;
    // NOLINTEND(*-non-private-member-variables-in-classes)
};

} // namespace rw
