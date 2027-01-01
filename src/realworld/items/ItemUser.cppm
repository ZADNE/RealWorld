/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld:items.ItemUser;
import realengine;
import :items.Inventory;
import :simulation.general.ActionCmdBuf;
import :simulation.tiles.World;

export namespace rw {

/**
 * @brief Uses items from an inventory.
 * @details Adds or removes tile of the world.
 */
class ItemUser {
public:
    static constexpr i32 k_primaryUse   = 0;
    static constexpr i32 k_secondaryUse = 1;

    ItemUser(World& world, Inventory& inventory);

    void switchShape();
    void resizeShape(f32 change);

    /**
     * @brief Finishes speculative removal
     * @note  Must be called before step(...)
     */
    void finishSpecRemoval(i32 count);

    void step(
        const ActionCmdBuf& acb, i32 selSlot, bool usePrimary,
        bool useSecondary, ivec2 relCursorPosPx
    );

    void render(vec2 relCursorPosPx, re::GeometryBatch& gb);

private:
    Item& selItem() { return m_inv[m_selSlot->slotIndex][0]; }
    const Item& selItem() const { return m_inv[m_selSlot->slotIndex][0]; }
    i32 selItemSpecCount() const {
        i32 count = selItem().count;
        if (m_selSlot.write().slotIndex == m_selSlot.read().slotIndex) {
            count -= m_selSlot.read().specRemoved; // Speculatively removed last step
        }
        return count;
    }

    World& m_world;
    Inventory& m_inv;

    struct SelSlotState {
        i32 slotIndex{};
        i32 specRemoved{};
    };
    re::StepDoubleBuffered<SelSlotState> m_selSlot{};

    World::ModificationShape m_shape = World::ModificationShape::Disk;
    f32 m_radiusTi                   = 1.5f;

    i32 specModifyCount() const;

    /// <  -1: steps not using
    /// == -1: just stopped using
    /// == +0: invalid state
    /// >  +1: steps using
    /// == +1: just started using
    std::array<i32, 2> m_using{-1, -1};
};

} // namespace rw
