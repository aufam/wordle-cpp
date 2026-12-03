#include <mup/html.h>
#include "wordle.h"

using namespace mup::html;

std::string Wordle::ToggleHardMode(bool do_toggle) {
    if (do_toggle)
        hard_mode = !hard_mode;

    return button<>{
        type         = "button",
        id           = "toggle-hard-mode",
        class_       = "toggle",
        aria_pressed = hard_mode ? "true" : "false",
        hx_post      = "set",
        hx_target    = "#toggle-hard-mode",
        hx_swap      = "outerHTML",
        name         = "hard_mode",
        value        = hard_mode ? "false" : "true",

        hard_mode ? "Hard Mode: ON" : "Hard Mode: OFF",
    };
}
