/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:items.InventoryData;
import std;
import glm;
import :items.Item;

export namespace rw {

/**
 * @brief Is a data structure that holds items.
 */
class InventoryData {
    friend class Inventory;

public:
    InventoryData() {}
    explicit InventoryData(glm::ivec2 dims)
        : m_dims(dims)
        , m_items(slotCount()) {}

    glm::ivec2 dims() const { return m_dims; }

    int toIndex(int x, int y) const { return y * m_dims.x + x; }

    int slotCount() const { return m_dims.x * m_dims.y; }

    void resize(glm::ivec2 dims) {
        m_dims = dims;
        m_items.resize(slotCount());
    }

    class Proxy {
    public:
        Proxy(InventoryData& inv, int x)
            : m_inv(inv)
            , m_x(x) {}

        Item& operator[](int y) { return m_inv.m_items[m_inv.toIndex(m_x, y)]; }

    private:
        InventoryData& m_inv;
        int m_x;
    };

    Proxy operator[](int x) { return Proxy(*this, x); }

    Item& operator()(int i) { return m_items[i]; }

    const Item& operator()(int i) const { return m_items[i]; }

protected:
    // NOLINTBEGIN(*-non-private-member-variables-in-classes): Intentional
    glm::ivec2 m_dims{0, 0};
    std::vector<Item> m_items;
    // NOLINTEND(*-non-private-member-variables-in-classes)
};

} // namespace rw
