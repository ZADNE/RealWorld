/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realworld:items.Item_impl;
import :items.Item;

namespace rw {

Item::Item(const ItemSample& sample, i32 count)
    : ItemSample(sample)
    , count(count) {
}

Item::Item(ItemID id, i32 count, f32 special /* = 0.0f*/)
    : ItemSample(id, special)
    , count(count) {
}

void Item::merge(Item& item, f32 portion) {
    if (id != item.id) {
        // Items are not of same type, cannot merge
        return;
    }
    if (special != item.special) {
        // Items do not have the same special, cannot merge
        return;
    }
    i32 temp =
        glm::min(maxStack(id) - count, (i32)(glm::ceil((f32)item.count * portion)));
    count += temp;
    item.count -= temp;
    if (item.count <= 0) {
        item.id = ItemID::Empty;
    }
}

void Item::insert(Item& item, f32 portion) {
    if (id != ItemID::Empty) {
        // This is not empty item, cannot insert
        return;
    }
    special = item.special;
    id      = item.id;
    i32 temp = glm::min(maxStack(id), (i32)(glm::ceil((f32)item.count * portion)));
    count += temp;
    item.count -= temp;
    if (item.count <= 0) {
        item.id = ItemID::Empty;
    }
}

i32 Item::operator--() {
    i32 tmp = count;
    if (--count <= 0) {
        id = ItemID::Empty;
    }
    return tmp;
}

i32 Item::operator--(i32) {
    if (--count <= 0) {
        id = ItemID::Empty;
    }
    return count;
}

i32 Item::operator+=(i32 number) {
    count += number;
    if (count <= 0) {
        id = ItemID::Empty;
    }
    return count;
}

i32 Item::operator-=(i32 number) {
    count -= number;
    if (count <= 0) {
        id = ItemID::Empty;
    }
    return count;
}

Item Item::operator*(i32 number) const {
    Item returnItem = *this;
    returnItem.count *= number;
    return returnItem;
}

} // namespace rw
