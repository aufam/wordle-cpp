#include <mup/html.h>
#include "wordle.h"

using namespace mup::html;

std::string Wordle::Toast(std::string msg, std::optional<std::string> swap) {
    return div_<>{
        id          = "toast",
        class_      = "toast",
        hx_swap_oob = swap,
        hidden      = msg.empty(),

        msg,
    };
}
