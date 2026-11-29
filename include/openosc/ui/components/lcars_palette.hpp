#pragma once
#include <cstdint>

namespace openosc::ui {
// The Lcars shell style's block colours (ShellStyle::Lcars): soft muted pastels that carry dark ink
// (ParameterBar::ink picks it) at >= 7:1, on a black screen. The channel colours stay the theme's.
struct LcarsPalette {
    static constexpr uint32_t Amber = 0xf0a35e, Lilac = 0xb7a3e0, Teal = 0x62b6b0, Slate = 0x7f97c9;
    static constexpr uint32_t Rust = 0xd97352, Sand = 0xead2a4, Light = 0xf6efe2;
    // The four soft keys, F1..F4; the selected key is Light.
    static constexpr uint32_t Keys[4] = {Lilac, Amber, Teal, Slate};
    static constexpr uint32_t Selected = Light;
    static constexpr int KeyEnd = 12;   // The rounded outer ends of the key bar.
    static constexpr int PillRadius = 8; // The state pill: fully round at 17 px.
    // The state pill by StatusTone (Neutral, Good, Warning, Alert).
    static constexpr uint32_t Tones[4] = {Lilac, Teal, Amber, 0xe0524a};
};
} // namespace openosc::ui
