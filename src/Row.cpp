#include <mup/html.h>
#include <fmt/ranges.h>
#include <ranges>
#include "wordle.h"

using namespace mup::html;

std::string Wordle::Row(size_t i, bool flash, bool shake, std::optional<std::string> swap) {
    return div_<>{
        id          = fmt::format("row-{}", i),
        class_      = fmt::format("row{}", shake ? " shake" : ""),
        role        = "row",
        hx_swap_oob = swap,

        mup::each(std::views::iota(0ul, answer.size()), [&](size_t j) -> std::string { return Tile(i, j, flash); }),
    };
}
