#include "openosc/ui/components/lcars_frame.hpp"
#include "openosc/ui/components/lcars_palette.hpp"
#include "openosc/ui/screens/screen_layout.hpp"

namespace openosc::ui {
void LcarsFrame::create(lv_obj_t *parent) {
    root_ = lv_obj_create(parent);
    lv_obj_remove_style_all(root_);
    lv_obj_set_scrollable(root_, false);
    lv_obj_add_event_cb(root_, draw, LV_EVENT_DRAW_MAIN, this);
    lv_obj_set_hidden(root_, true);
    shown_ = false;
}
void LcarsFrame::place(bool shown, int top, int keys, bool bottom) {
    if (!root_) return;
    // The elbow's inner corner reaches Outer px right of the rail, over the F1 key's rounded corner.
    const int width = Width + Outer, height = ScreenLayout::Bottom - top;
    shown = shown && keys - top > 3 * (Block + Gap);
    if (shown == shown_ && top == top_ && keys == keys_ && bottom == bottom_) return;
    shown_ = shown; top_ = top; keys_ = keys; bottom_ = bottom;
    lv_obj_set_hidden(root_, !shown);
    if (!shown) return;
    lv_obj_set_pos(root_, 0, top);
    lv_obj_set_size(root_, width, height);
    lv_obj_invalidate(root_);
}
void LcarsFrame::elbow(uint32_t fill) {
    if (fill == elbow_) return;
    elbow_ = fill;
    if (root_ && shown_) lv_obj_invalidate(root_);
}
void LcarsFrame::background(uint32_t color) {
    if (color == background_) return;
    background_ = color;
    if (root_ && shown_) lv_obj_invalidate(root_);
}
void LcarsFrame::draw(lv_event_t *event) {
    auto &self = *static_cast<LcarsFrame *>(lv_event_get_user_data(event));
    auto *layer = lv_event_get_layer(event);
    lv_area_t area;
    lv_obj_get_coords(self.root_, &area);
    const int x = area.x1, top = area.y1, keys = self.keys_;
    auto block = [layer](int x1, int y1, int x2, int y2, uint32_t color, int radius) {
        lv_draw_rect_dsc_t box;
        lv_draw_rect_dsc_init(&box);
        box.bg_color = lv_color_hex(color); box.bg_opa = LV_OPA_COVER; box.radius = radius;
        const lv_area_t a = {lv_coord_t(x1), lv_coord_t(y1), lv_coord_t(x2), lv_coord_t(y2)};
        lv_draw_rect(layer, &box, &a);
    };
    // Upper rail (round cap), a short block, then the lower rail to the keys.
    const int lower = top + (keys - top) / 2 + Block / 2; // The lower rail's first row: about the middle.
    const int middle = lower - Gap - Block;
    block(x, top, x + Width - 1, middle - Gap - 1, LcarsPalette::Amber, Width / 2);
    block(x, middle, x + Width - 1, middle + Block - 1, LcarsPalette::Slate, 0);
    if (!self.bottom_) { // Keys elsewhere: a plain rail with round ends.
        block(x, lower, x + Width - 1, keys - Gap - 1, self.elbow_, Width / 2);
        return;
    }
    // The elbow: the rail down to the screen's edge, its outer corner round, joined to the F1 key by
    // a block under the key's own round corner; the inner corner cut round in the background.
    const int bottom = ScreenLayout::Bottom - 1;
    block(x, lower, x + Width - 1, keys + Outer, self.elbow_, Width / 2);       // The rail, round on top.
    block(x, keys, x + Width + Outer - 1, bottom, self.elbow_, Outer);           // Round outer corner.
    block(x + Width, keys, x + Width + Outer - 1, keys + Outer, self.elbow_, 0); // Square under the key.
    block(x + Width, keys - Inner, x + Width + Inner - 1, keys - 1, self.elbow_, 0);
    block(x + Width, keys - 2 * Inner, x + Width + 2 * Inner - 1, keys - 1, self.background_, Inner); // Inner corner.
}
} // namespace openosc::ui
