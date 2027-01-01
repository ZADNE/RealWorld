/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realworld:items.Inventory_impl;
import realengine;
import :items.Inventory;
import :items.InventoryUI;

namespace rw {

Inventory::~Inventory() {
    // Disconnect connected objects (to avoid dangling pointers)
    if (m_ui) {
        m_ui->connectToInventory(nullptr, m_uiConnection);
    }
}

void Inventory::resize(ivec2 newSize) {
    InventoryData::resize(newSize);
    // Notify connected objects about the change
    if (m_ui) { // If connected to any
        m_ui->reload();
    }
}

bool Inventory::insert(
    Item& item, f32 portion /* = 1.0f*/, ivec2 startSlot /* = ivec2(0, 0)*/,
    bool reload /* = true*/
) {
    if (item.count <= 0) {
        return true;
    }
    i32 target = item.count - (i32)(std::ceil((f32)item.count * portion));
    for (i32 y = startSlot.y; y < m_dims.y; y++) {
        for (i32 x = startSlot.x; x < m_dims.x; x++) {
            (*this)[x][y].insert(item, portion);
            if (item.count == target) {
                if (reload) {
                    wasChanged();
                }
                return true;
            }
            (*this)[x][y].merge(item, portion);
            if (item.count == target) {
                if (reload) {
                    wasChanged();
                }
                return true;
            }
        }
    }
    if (reload) {
        wasChanged();
    } // Did not input all the items but might have input some
    return false;
}

bool Inventory::fill(
    Item& item, f32 portion /* = 1.0f*/, ivec2 startSlot /* = ivec2(0, 0)*/,
    bool reload /* = true*/
) {
    if (item.count <= 0) {
        return true;
    }
    i32 target = item.count - (i32)((f32)item.count * portion);
    // Filling already existing stacks
    for (i32 y = startSlot.y; y < m_dims.y; y++) {
        for (i32 x = startSlot.x; x < m_dims.x; x++) {
            (*this)[x][y].merge(item, portion);
            if (item.count == target) {
                if (reload) {
                    wasChanged();
                }
                return true;
            }
        }
    }
    // Creating new stacks
    for (i32 y = startSlot.y; y < m_dims.y; y++) {
        for (i32 x = startSlot.x; x < m_dims.x; x++) {
            (*this)[x][y].insert(item, portion);
            if (item.count == target) {
                if (reload) {
                    wasChanged();
                }
                return true;
            }
        }
    }
    if (reload) {
        wasChanged();
    } // Did not input all the items but might have input some
    return false;
}

i32 Inventory::remove(
    const Item& item, ivec2 startSlot /* = ivec2(0, 0)*/, bool reload /* = true*/
) {
    if (item.count <= 0) {
        return 0;
    }
    i32 leftToRemove = item.count;
    for (i32 y = startSlot.y; y < m_dims.y; y++) {
        for (i32 x = startSlot.x; x < m_dims.x; x++) {
            Item& slotItem = (*this)[x][y];
            if (slotItem == item) { // If this is the desired item
                i32 removed = std::min(slotItem.count, item.count);
                slotItem -= removed;
                leftToRemove -= removed;
                if (leftToRemove == 0) { // If already have all items removed
                    if (reload) {
                        wasChanged();
                    }
                    return leftToRemove;
                }
            }
        }
    }
    if (reload) {
        wasChanged();
    }
    return leftToRemove;
}

void Inventory::adoptInventoryData(const InventoryData& id) {
    m_dims  = id.m_dims;
    m_items = id.m_items;
    wasChanged();
}

void Inventory::gatherInventoryData(InventoryData& id) const {
    id.m_dims  = m_dims;
    id.m_items = m_items;
}

void Inventory::operator+=(Item& item) {
    fill(item, 1.0f);
}

i32 Inventory::operator-=(const Item& item) {
    return remove(item);
}

void Inventory::wasChanged() const {
    if (m_ui) { // If connected to any
        m_ui->reload();
    }
}

void Inventory::connectToUI(InventoryUI* ui, InventoryUI::Connection connection) {
    m_ui           = ui;
    m_uiConnection = connection;
}

} // namespace rw
