#pragma once
#include <lvgl.h>
#include <cstdint>

namespace openosc::ui {
// The Lcars style's left rail (ShellStyle::Lcars): an 8 px bar down the screen's left edge from the
// body's top to the soft keys, in three blocks. The last one turns into the F1 key through a rounded
// elbow when the keys stand on the screen's bottom edge, in that key's fill (it lights with it).
// Drawn behind every element; nothing else moves for it (the theme gives the plot its room).
class LcarsFrame {
public:
    static constexpr int Width = 8, Gap = 3, Block = 22, Inner = 6, Outer = 12;
    void create(lv_obj_t *parent);
    // The rail from `top` down to the keys at `keys` (their 32 px bar); hidden when `shown` is false.
    void place(bool shown, int top, int keys, bool bottom);
    void elbow(uint32_t fill); // The F1 key's fill as painted: the elbow takes it.
    void background(uint32_t color);
    lv_obj_t *root() const { return root_; }

private:
    static void draw(lv_event_t *event);
    lv_obj_t *root_ = nullptr;
    int top_ = 0, keys_ = 0;
    bool bottom_ = false, shown_ = false;
    uint32_t elbow_ = 0, background_ = 0;
};
} // namespace openosc::ui
